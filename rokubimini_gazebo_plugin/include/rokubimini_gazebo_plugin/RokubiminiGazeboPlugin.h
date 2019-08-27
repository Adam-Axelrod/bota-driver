#include <math.h>
#include <ros/ros.h>
#include <sensor_msgs/JointState.h>
#include <any_measurements/Wrench.hpp>
#include <any_measurements_ros/ConversionTraits.hpp>
#include <any_measurements_ros/ConvertRosMessages.hpp>
#include <cosmo_ros/cosmo_ros.hpp>
#include <gazebo/common/common.hh>
#include <gazebo/common/Plugin.hh>
#include <gazebo/gazebo.hh>
#include <gazebo/physics/physics.hh>
#include <gazebo/sensors/sensors.hh>
#include <basic_filters/filters.hpp>

#include "message_logger/log/log_messages.hpp"


namespace gazebo {
class RokubiminiGazeboPlugin : public ModelPlugin {
 public:
  using forceTorqueSensorReadingShm = any_measurements::Wrench;
  using forceTorqueSensorReadingRos = geometry_msgs::WrenchStamped;

  RokubiminiGazeboPlugin();

  ~RokubiminiGazeboPlugin() override;

  void Load(physics::ModelPtr model, sdf::ElementPtr sdf) override;

  void update();

 private:
  /// Init joint structures
  void initFilters();
  /// Inits the ROS publishers
  void initPublishers();

  physics::ModelPtr model_;
  event::ConnectionPtr updateConnection_;

  gazebo::physics::JointPtr sensorJoint_;
  std::string joint_name_;
  std::string topic_name_;
  std::string tool_name_;
  std::string tool_topic_name_;

  basic_filters::FirstOrderFilterD wrenchFilterFx_;
  basic_filters::FirstOrderFilterD wrenchFilterFy_;
  basic_filters::FirstOrderFilterD wrenchFilterFz_;
  basic_filters::FirstOrderFilterD wrenchFilterMx_;
  basic_filters::FirstOrderFilterD wrenchFilterMy_;
  basic_filters::FirstOrderFilterD wrenchFilterMz_;

  ros::NodeHandle* nodeHandle_ = nullptr;
  ros::Publisher jointStatePublisher_;
  ros::Publisher toolJointPublisher_;
  sensor_msgs::JointState jointStateRos_;
  sensor_msgs::JointState toolStateRos_;

  std::string robotNameSpace_;
  std::string pluginTopicName_;

  double loopUpdateRate_;

  // COSMO publisher for simulated F/T sensor
  cosmo_ros::PublisherRosPtr<forceTorqueSensorReadingShm, forceTorqueSensorReadingRos, any_measurements_ros::ConversionTraits>
      ftSensorPublisher_;

};
}  // namespace gazebo
