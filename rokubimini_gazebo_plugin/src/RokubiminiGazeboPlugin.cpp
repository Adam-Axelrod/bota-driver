#include "rokubimini_gazebo_plugin/RokubiminiGazeboPlugin.h"

namespace gazebo {

RokubiminiGazeboPlugin::RokubiminiGazeboPlugin() {}

RokubiminiGazeboPlugin::~RokubiminiGazeboPlugin() {
  nodeHandle_->shutdown();
  delete nodeHandle_;
}

void RokubiminiGazeboPlugin::Load(physics::ModelPtr model, sdf::ElementPtr sdf) {
  model_ = model;
  robotNameSpace_ = sdf->GetElement("robotNamespace")->Get<std::string>();
  pluginTopicName_ = robotNameSpace_ + "/joint_states";
  updateConnection_ = event::Events::ConnectWorldUpdateBegin(boost::bind(&RokubiminiGazeboPlugin::update, this));
  nodeHandle_ = new ros::NodeHandle("~");

  if (sdf->HasElement("bodyName"))
  {
    joint_name_ = sdf->GetElement("bodyName")->GetValue()->GetAsString();
    sensorJoint_ = model_->GetJoint(joint_name_);
    if(!sensorJoint_)
      MELO_ERROR_STREAM("[RokubiminiGazeboPlugin] Cannot load joint " << joint_name_)
  }
  else
  {
    MELO_ERROR_STREAM("[RokubiminiGazeboPlugin] Cannot find F/T sensor joint")
  }

  if (sdf->HasElement("topicName")) {
    topic_name_ = sdf->GetElement("topicName")->GetValue()->GetAsString();
  }
  else
      MELO_ERROR_STREAM("[RokubiminiGazeboPlugin] Cannot find topic name")

  if(sdf->HasElement("statePublisherRate"))
      loopUpdateRate_ = 1.0/sdf->GetElement("statePublisherRate")->Get<double>();
  else
      MELO_ERROR_STREAM("[RokubiminiGazeboPlugin] Cannot find update rate")

  if (sdf->HasElement("toolJoint")) {
    tool_name_ = sdf->GetElement("toolJoint")->GetValue()->GetAsString();
    if (tool_name_ != "NONE")
      tool_topic_name_ = robotNameSpace_ + "/" + tool_name_;
  }
  else
    MELO_ERROR_STREAM("[RokubiminiGazeboPlugin] Cannot find tool joint name")

  initFilters();
  initPublishers();

  jointStateRos_.name.resize(1);
  jointStateRos_.position.resize(1);
  jointStateRos_.velocity.resize(1);
  jointStateRos_.effort.resize(1);
  jointStateRos_.name[0] = joint_name_;

  jointStateRos_.position[0] = 0.0;
  jointStateRos_.velocity[0] = 0.0;
  jointStateRos_.effort[0] = 0.0;

  toolStateRos_.name.resize(1);
  toolStateRos_.position.resize(1);
  toolStateRos_.velocity.resize(1);
  toolStateRos_.effort.resize(1);
  toolStateRos_.name[0] = tool_name_;

  toolStateRos_.position[0] = 0.0;
  toolStateRos_.velocity[0] = 0.0;
  toolStateRos_.effort[0] = 0.0;

}

void RokubiminiGazeboPlugin::update() {
#if GAZEBO_MAJOR_VERSION > 7
  double step = model_->GetWorld()->Physics()->GetMaxStepSize();
  double fraction = fmod(model_->GetWorld()->SimTime().Double() + (step /2.0), loopUpdateRate_);
#else
  double step = model_->GetWorld()->GetPhysicsEngine()->GetMaxStepSize();
  double fraction = fmod(model_->GetWorld()->GetSimTime().Double() + (step /2.0), loopUpdateRate_);
#endif
  if ( !(fraction >= 0.0 && fraction < step) )
    return;

  ros::Time currentTime = ros::Time::now();
  jointStateRos_.header.stamp = currentTime;
  jointStatePublisher_.publish(jointStateRos_);

  if (tool_name_ != "NONE"){
    toolStateRos_.header.stamp = currentTime;
    jointStatePublisher_.publish(toolStateRos_);
  }

  auto ft = sensorJoint_->GetForceTorque(0);
  geometry_msgs::WrenchStamped wrench;
  wrench.header.stamp = currentTime;
#if GAZEBO_MAJOR_VERSION > 8
  wrench.wrench.force.x = wrenchFilterFx_.advance(ft.body2Force.X());
  wrench.wrench.force.y = wrenchFilterFy_.advance(ft.body2Force.Y());
  wrench.wrench.force.z = wrenchFilterFz_.advance(ft.body2Force.Z());
  wrench.wrench.torque.x = wrenchFilterMx_.advance(ft.body2Torque.X());
  wrench.wrench.torque.y = wrenchFilterMy_.advance(ft.body2Torque.Y());
  wrench.wrench.torque.z = wrenchFilterMz_.advance(ft.body2Torque.Z());
#else
  wrench.wrench.force.x = wrenchFilterFx_.advance(ft.body2Force.x);
  wrench.wrench.force.y = wrenchFilterFy_.advance(ft.body2Force.y);
  wrench.wrench.force.z = wrenchFilterFz_.advance(ft.body2Force.z);
  wrench.wrench.torque.x = wrenchFilterMx_.advance(ft.body2Torque.x);
  wrench.wrench.torque.y = wrenchFilterMy_.advance(ft.body2Torque.y);
  wrench.wrench.torque.z = wrenchFilterMz_.advance(ft.body2Torque.z);
#endif

  forceTorqueSensorReadingShm wrenchShm = any_measurements_ros::fromRos(wrench);
  ftSensorPublisher_->publishAndSend(wrenchShm, std::chrono::microseconds(200));
}

// Initialise Filters //
void RokubiminiGazeboPlugin::initFilters() {
  MELO_INFO("[RokubiminiGazeboPlugin::initFilters] Initializing force/torque filters")
  wrenchFilterFx_ = robot_utils::FirstOrderFilterD(loopUpdateRate_, 0.005, 1.0);
  wrenchFilterFy_ = robot_utils::FirstOrderFilterD(loopUpdateRate_, 0.005, 1.0);
  wrenchFilterFz_ = robot_utils::FirstOrderFilterD(loopUpdateRate_, 0.005, 1.0);
  wrenchFilterMx_ = robot_utils::FirstOrderFilterD(loopUpdateRate_, 0.005, 1.0);
  wrenchFilterMy_ = robot_utils::FirstOrderFilterD(loopUpdateRate_, 0.005, 1.0);
  wrenchFilterMz_ = robot_utils::FirstOrderFilterD(loopUpdateRate_, 0.005, 1.0);
}

// Inits the ROS publishers //
void RokubiminiGazeboPlugin::initPublishers() {
  // Advertise
  jointStatePublisher_ = nodeHandle_->advertise<sensor_msgs::JointState>(pluginTopicName_, 1);
//  if (tool_name_ != "NONE")
//    toolJointPublisher_ = nodeHandle_->advertise<sensor_msgs::JointState>(tool_topic_name_, 1);

  // Advertise sensor wrench rostopic with name according to sensor joint name
  std::string ftReatingsTopicName;
/*  for (int j = 0; j < joint_name_.length(); ++j) {
    ftReatingsTopicName += (char)tolower(joint_name_[j]);
  }
*/
  ftReatingsTopicName = topic_name_;
  auto ftOptions = std::make_shared<cosmo_ros::PublisherRosOptions>(ftReatingsTopicName, *nodeHandle_);
  ftOptions->rosQueueSize_ = 10u;
  ftOptions->rosLatch_ = false;
  ftOptions->autoPublishRos_ = false;
  ftSensorPublisher_ = cosmo_ros::advertiseShmRos<forceTorqueSensorReadingShm, forceTorqueSensorReadingRos, any_measurements_ros::ConversionTraits>
      (ftReatingsTopicName, ftOptions);
}

GZ_REGISTER_MODEL_PLUGIN(RokubiminiGazeboPlugin)

}  // namespace gazebo
