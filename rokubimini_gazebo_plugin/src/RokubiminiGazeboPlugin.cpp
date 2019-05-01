#include "rokubimini_gazebo_plugin/RokubiminiGazeboPlugin.h"


namespace gazebo{

  RokubiminiGazeboPlugin::RokubiminiGazeboPlugin()
//   : ModelPlugin ()
//  : AnybotGazeboPlugin<mabi_model::RD>("MabiSpeedy12")//,
//    highLevelCtrlRuning_(false),
//    receiveMaxLockTime_{std::chrono::microseconds{200}}
{}
RokubiminiGazeboPlugin::~RokubiminiGazeboPlugin(){
  nodeHandle_->shutdown();
  delete nodeHandle_;

}
  void RokubiminiGazeboPlugin::Load(physics::ModelPtr model, sdf::ElementPtr sdf)
  {

    model_ = model;

    robotNameSpace_ = sdf->GetElement("robotNamespace")->Get<std::string>();

    pluginTopicName_ = robotNameSpace_ + "/joint_states";
    MELO_WARN("topic name: %s",pluginTopicName_.c_str())
    MELO_WARN("namespace: %s", robotNameSpace_.c_str())

    updateConnection_ = event::Events::ConnectWorldUpdateBegin(
    boost::bind(&RokubiminiGazeboPlugin::update, this));

    nodeHandle_ = new ros::NodeHandle("~");

    initJointStructures();
    initPublishers();

    jointStateRos_.name.resize(1);
    jointStateRos_.position.resize(1);
    jointStateRos_.velocity.resize(1);
    jointStateRos_.effort.resize(1);
    jointStateRos_.name[0] = "SENSOR_JOINT";

    jointStateRos_.position[0] = 0.0;
    jointStateRos_.velocity[0] = 0.0;
    jointStateRos_.effort[0] = 0.0;

  }
  void RokubiminiGazeboPlugin::update()
  {
    //common::Time currentTime = model_->GetSensor()->GetSimTime();
    jointStateRos_.header.stamp = ros::Time::now();//ros::Time(currentTime.sec, currentTime.nsec);
    jointStatePublisher_.publish(jointStateRos_);

    auto ft = sensorJoint_->GetForceTorque(0);
    geometry_msgs::WrenchStamped wrench;
    wrench.header.stamp = ros::Time::now();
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
    ftSensorPublisherRos_.publish(wrench);

    forceTorqueSensorReadingShm wrenchShm = any_measurements_ros::fromRos(wrench);
    ftSensorPublisher_->publish(wrenchShm, std::chrono::microseconds(200));
  }

  /// Reads parameters from the parameter server
  void RokubiminiGazeboPlugin::readParameters()
  {
  }
  /// Init joint structures
  void RokubiminiGazeboPlugin::initJointStructures()
  {
    wrenchFilterFx_ = robot_utils::FirstOrderFilterD(0.0025, 0.005, 1.0);
    wrenchFilterFy_ = robot_utils::FirstOrderFilterD(0.0025, 0.005, 1.0);
    wrenchFilterFz_ = robot_utils::FirstOrderFilterD(0.0025, 0.005, 1.0);
    wrenchFilterMx_ = robot_utils::FirstOrderFilterD(0.0025, 0.005, 1.0);
    wrenchFilterMy_ = robot_utils::FirstOrderFilterD(0.0025, 0.005, 1.0);
    wrenchFilterMz_ = robot_utils::FirstOrderFilterD(0.0025, 0.005, 1.0);

    auto sensorJoint = model_->GetJoint("SENSOR_JOINT");
    if(!sensorJoint){
      MELO_ERROR_STREAM("[MabiGazeboPlugin] Cannot find F/T sensor joint");
    }

    sensorJoint_ = sensorJoint;
  }
  /// Inits the ROS subscribers
  void RokubiminiGazeboPlugin::initSubscribers()
  {}
  /// Inits the ROS publishers
  void RokubiminiGazeboPlugin::initPublishers()
  {
    jointStatePublisher_ = nodeHandle_->advertise<sensor_msgs::JointState>(pluginTopicName_, 1);

    ftSensorPublisherRos_ = nodeHandle_->advertise<geometry_msgs::WrenchStamped>("ee_wrench_gazebo", 10);
    auto ftOptions = std::make_shared<cosmo_ros::PublisherRosOptions>("/forcetorque_readings_compensated", *nodeHandle_);
    ftOptions->rosQueueSize_ = 10u;
    ftOptions->rosLatch_ = false;
    ftOptions->autoPublishRos_ = false;
    ftSensorPublisher_ = cosmo_ros::advertiseShmRos<forceTorqueSensorReadingShm,
                                                    forceTorqueSensorReadingRos,
                                                    any_measurements_ros::ConversionTraits>
                                                    ("/forcetorque_readings_compensated", ftOptions);
  }
  /// Inits the ROS services
  void RokubiminiGazeboPlugin::initServices()
  {}

  void RokubiminiGazeboPlugin::publishRobotState()
  {}
  void RokubiminiGazeboPlugin::publishActuatorReadings()
  {}

/*  double RokubiminiGazeboPlugin::computeActuatorCommand(const mabi_model::RD::ActuatorEnum& actuatorEnum)
  {
    return 0.0;
  }
*/
  /// update actuator readings
/*  void RokubiminiGazeboPlugin::updateActuatorReading(
  const mabi_model::RD::ActuatorEnum& actuatorEnum,
  const double jointPosition,
  const double jointVelocity,
  const double jointAcceleration,
  const double jointTorque)
  {}
*/
  GZ_REGISTER_MODEL_PLUGIN(RokubiminiGazeboPlugin)

}
