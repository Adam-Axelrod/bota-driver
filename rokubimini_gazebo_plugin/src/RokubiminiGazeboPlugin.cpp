#include "rokubimini_gazebo_plugin/RokubiminiGazeboPlugin.h"

namespace gazebo
{
RokubiminiGazeboPlugin::RokubiminiGazeboPlugin()
{
}

RokubiminiGazeboPlugin::~RokubiminiGazeboPlugin()
{
  nodeHandle_->shutdown();
  delete nodeHandle_;
}

void RokubiminiGazeboPlugin::Load(physics::ModelPtr model, sdf::ElementPtr sdf)
{
  model_ = model;
  nodeHandle_ = new ros::NodeHandle("~");

  if (sdf->HasElement("jointName"))
  {
    jointName_ = sdf->GetElement("jointName")->GetValue()->GetAsString();
    sensorJoint_ = model_->GetJoint(jointName_);
    if (!sensorJoint_) {
      ROS_ERROR_STREAM("[RokubiminiGazeboPlugin] Cannot load joint " << jointName_);
      return;
    }
  }
  else
  {
    ROS_ERROR_STREAM("[RokubiminiGazeboPlugin] Cannot find F/T sensor joint");
    return;
  }

  if (sdf->HasElement("topicName"))
    readingTopicName_ = sdf->GetElement("topicName")->GetValue()->GetAsString();
  else {
    ROS_ERROR_STREAM("[RokubiminiGazeboPlugin] missing <topicName>, defaults to 'ft_sensor'");
    readingTopicName_ = "ft_sensor";
  }

  if (sdf->HasElement("statePublisherRate"))
    loopUpdateRate_ = 1.0 / sdf->GetElement("statePublisherRate")->Get<double>();
  else
    ROS_ERROR_STREAM("[RokubiminiGazeboPlugin] Cannot find update rate");

  if (sdf->HasElement("forceOffset")) {
#if (GAZEBO_MAJOR_VERSION >= 8)
    forceOffset_ = sdf->Get<ignition::math::Vector3d>("forceOffset");
#else
    forceOffset_ = sdf->Get<math::Vector3>("forceOffset");
#endif
  } else {
    ROS_INFO("[RokubiminiGazeboPlugin] missing <forceOffset>, defaults to 0s");
#if (GAZEBO_MAJOR_VERSION >= 8)
    forceOffset_ = ignition::math::Vector3d(0, 0, 0);
#else
    forceOffset_ = math::Vector3(0, 0, 0);
#endif
  }

  if (sdf->HasElement("torqueOffset")) {
#if (GAZEBO_MAJOR_VERSION >= 8)
    torqueOffset_ = sdf->Get<ignition::math::Vector3d>("torqueOffset");
#else
    torqueOffset_ = sdf->Get<math::Vector3>("torqueOffset");
#endif
  } else {
    ROS_INFO("[RokubiminiGazeboPlugin] missing <torqueOffset>, defaults to 0s");
#if (GAZEBO_MAJOR_VERSION >= 8)
    torqueOffset_ = ignition::math::Vector3d(0, 0, 0);
#else
    torqueOffset_ = math::Vector3(0, 0, 0);
#endif
  }

  if (sdf->HasElement("forceDrift")) {
#if (GAZEBO_MAJOR_VERSION >= 8)
    forceDrift_ = sdf->Get<ignition::math::Vector3d>("forceDrift");
#else
    forceDrift_ = sdf->Get<math::Vector3>("forceDrift");
#endif
  } else {
    ROS_INFO("[RokubiminiGazeboPlugin] missing <forceDrift>, defaults to 0s");
#if (GAZEBO_MAJOR_VERSION >= 8)
    forceDrift_ = ignition::math::Vector3d(0, 0, 0);
#else
    forceDrift_ = math::Vector3(0, 0, 0);
#endif
  }

  if (sdf->HasElement("torqueDrift")) {
#if (GAZEBO_MAJOR_VERSION >= 8)
    torqueDrift_ = sdf->Get<ignition::math::Vector3d>("torqueDrift");
#else
    torqueDrift_ = sdf->Get<math::Vector3>("torqueDrift");
#endif
  } else {
    ROS_INFO("[RokubiminiGazeboPlugin] missing <torqueDrift>, defaults to 0s");
#if (GAZEBO_MAJOR_VERSION >= 8)
    torqueDrift_ = ignition::math::Vector3d(0, 0, 0);
#else
    torqueDrift_ = math::Vector3(0, 0, 0);
#endif
  }

  initFilters();
  temperature_ = 25.0;
  initPublishers();

  updateConnection_ = event::Events::ConnectWorldUpdateBegin(boost::bind(&RokubiminiGazeboPlugin::update, this));
}

void RokubiminiGazeboPlugin::update()
{
  double simTime;
#if GAZEBO_MAJOR_VERSION > 7
  double step = model_->GetWorld()->Physics()->GetMaxStepSize();
  simTime = model_->GetWorld()->SimTime().Double();
  double fraction = fmod(simTime + (step / 2.0), loopUpdateRate_);
#else
  double step = model_->GetWorld()->GetPhysicsEngine()->GetMaxStepSize();
  simTime = model_->GetWorld()->GetSimTime().Double();
  double fraction = fmod(simTime + (step / 2.0), loopUpdateRate_);
#endif
  if (!(fraction >= 0.0 && fraction < step))
    return;

  ros::Time currentTime = ros::Time::now();

  auto ft = sensorJoint_->GetForceTorque(0);
  geometry_msgs::WrenchStamped wrench;
  wrench.header.stamp = currentTime;
#if GAZEBO_MAJOR_VERSION > 8
  wrench.wrench.force.x = wrenchFilterFx_.advance(ft.body2Force.X() + forceOffset_.X() + simTime * forceDrift_.X());
  wrench.wrench.force.y = wrenchFilterFy_.advance(ft.body2Force.Y() + forceOffset_.Y() + simTime * forceDrift_.Y());
  wrench.wrench.force.z = wrenchFilterFz_.advance(ft.body2Force.Z() + forceOffset_.Z() + simTime * forceDrift_.Z());
  wrench.wrench.torque.x = wrenchFilterMx_.advance(ft.body2Torque.X() + torqueOffset_.X() + simTime * torqueDrift_.X());
  wrench.wrench.torque.y = wrenchFilterMy_.advance(ft.body2Torque.Y() + torqueOffset_.Y() + simTime * torqueDrift_.Y());
  wrench.wrench.torque.z = wrenchFilterMz_.advance(ft.body2Torque.Z() + torqueOffset_.Z() + simTime * torqueDrift_.Z());
#else
  wrench.wrench.force.x = wrenchFilterFx_.advance(ft.body2Force.x + forceOffset_.x);
  wrench.wrench.force.y = wrenchFilterFy_.advance(ft.body2Force.y + forceOffset_.y);
  wrench.wrench.force.z = wrenchFilterFz_.advance(ft.body2Force.z + forceOffset_.z);
  wrench.wrench.torque.x = wrenchFilterMx_.advance(ft.body2Torque.x + torqueOffset_.x + simTime * torqueDrift_.x);
  wrench.wrench.torque.y = wrenchFilterMy_.advance(ft.body2Torque.y + torqueOffset_.y + simTime * torqueDrift_.y);
  wrench.wrench.torque.z = wrenchFilterMz_.advance(ft.body2Torque.z + torqueOffset_.z + simTime * torqueDrift_.z);
#endif

  rokubimini_msgs::Reading ftIMUReading;
  ftIMUReading.header.stamp = currentTime;
  ftIMUReading.wrench = wrench;
  sensor_msgs::Imu imu;
  imu.header.stamp = currentTime;
  ftIMUReading.imu = imu;
  ftIMUReading.isForceTorqueSaturated = false;
  ftIMUReading.temperature.header.stamp = currentTime;
  ftIMUReading.temperature.temperature = temperature_;

  ftSensorPublisher_.publish(ftIMUReading);
}

// Initialise Filters //
void RokubiminiGazeboPlugin::initFilters()
{
  ROS_INFO("[RokubiminiGazeboPlugin::initFilters] Initializing force/torque filters");
#if GAZEBO_MAJOR_VERSION > 8
  wrenchFilterFx_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, forceOffset_.X());
  wrenchFilterFy_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, forceOffset_.Y());
  wrenchFilterFz_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, forceOffset_.Z());
  wrenchFilterMx_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, torqueOffset_.X());
  wrenchFilterMy_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, torqueOffset_.Y());
  wrenchFilterMz_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, torqueOffset_.Z());
#else
  wrenchFilterFx_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, forceOffset_.x);
  wrenchFilterFy_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, forceOffset_.y);
  wrenchFilterFz_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, forceOffset_.z);
  wrenchFilterMx_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, torqueOffset_.x);
  wrenchFilterMy_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, torqueOffset_.y);
  wrenchFilterMz_ = FirstOrderFilter(loopUpdateRate_, 0.005, 1.0, torqueOffset_.z);
#endif
}

// Inits the ROS publishers //
void RokubiminiGazeboPlugin::initPublishers()
{
  // Advertise
  ftSensorPublisher_ = nodeHandle_->advertise<rokubimini_msgs::Reading>(readingTopicName_, 1);
}

GZ_REGISTER_MODEL_PLUGIN(RokubiminiGazeboPlugin)

}  // namespace gazebo
