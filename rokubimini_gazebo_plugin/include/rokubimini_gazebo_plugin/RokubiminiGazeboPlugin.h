#include <gazebo/gazebo.hh>
#include <gazebo/physics/physics.hh>
#include <gazebo/common/common.hh>
#include <ros/ros.h>
#include <sensor_msgs/JointState.h>
#include <geometry_msgs/WrenchStamped.h>
#include <gazebo/common/Plugin.hh>
#include <gazebo/sensors/sensors.hh>
#include <robot_utils/filters/filters.hpp>
#include <any_measurements/Wrench.hpp>
#include <cosmo_ros/cosmo_ros.hpp>
#include <any_measurements_ros/ConversionTraits.hpp>
#include <any_measurements_ros/ConvertRosMessages.hpp>

#include "message_logger/log/log_messages.hpp"

namespace gazebo
{
  class RokubiminiGazeboPlugin : public ModelPlugin
  {
    public:
      using forceTorqueSensorReadingShm = any_measurements::Wrench;
      using forceTorqueSensorReadingRos = geometry_msgs::WrenchStamped;

      RokubiminiGazeboPlugin();

      ~RokubiminiGazeboPlugin() override;

      void Load(physics::ModelPtr model, sdf::ElementPtr sdf) override;

    private:
      /// Reads parameters from the parameter server
      void readParameters()
      {}
      /// Init joint structures
      void initJointStructures();
      /// Inits the ROS subscribers
      void initSubscribers()
      {}
      /// Inits the ROS publishers
      void initPublishers();
      /// Inits the ROS services
      void initServices()
      {}

      void publishRobotState()
      {}
      void publishActuatorReadings()
      {}

      physics::ModelPtr model_;
      event::ConnectionPtr updateConnection_;

      gazebo::physics::JointPtr sensorJoint_;

      robot_utils::FirstOrderFilterD wrenchFilterFx_;
      robot_utils::FirstOrderFilterD wrenchFilterFy_;
      robot_utils::FirstOrderFilterD wrenchFilterFz_;
      robot_utils::FirstOrderFilterD wrenchFilterMx_;
      robot_utils::FirstOrderFilterD wrenchFilterMy_;
      robot_utils::FirstOrderFilterD wrenchFilterMz_;

      ros::NodeHandle* nodeHandle_ = nullptr;
      ros::Publisher jointStatePublisher_;
      sensor_msgs::JointState jointStateRos_;

      std::string robotNameSpace_;
      std::string pluginTopicName_;

      // COSMO publisher for simulated F/T sensor
      cosmo_ros::PublisherRosPtr<forceTorqueSensorReadingShm,
                                 forceTorqueSensorReadingRos,
                                 any_measurements_ros::ConversionTraits> ftSensorPublisher_;

      void update();
  };
}
