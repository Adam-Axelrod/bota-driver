#include <math.h>
#include <rokubimini_msgs/Reading.h>
#include <ros/ros.h>
#include <sensor_msgs/Imu.h>
#include <sensor_msgs/JointState.h>
#include <sensor_msgs/Temperature.h>
#include <gazebo/common/Plugin.hh>
#include <gazebo/common/common.hh>
#include <gazebo/gazebo.hh>
#include <gazebo/physics/physics.hh>
#include <gazebo/sensors/sensors.hh>
#include <rokubimini/Reading.hpp>

namespace gazebo
{
/*!
 * This class implements the discrete time (DT) realization of a first order continuous time (CT) transfer function. In
 * CT it is: mu_0 G(s)    =    ------------- 1 + tau*s
 */
class FirstOrderFilter
{
public:
  FirstOrderFilter() : FirstOrderFilter(0.01, 0.01, 1.0)
  {
  }

  FirstOrderFilter(const double dt, const double continuousTimeConstant, const double gain, const double& y0 = 0.0)
    : dt_(dt), tau_(continuousTimeConstant), mu0_(gain), input_(y0), output_(y0)
  {
  }

  ~FirstOrderFilter() = default;

  double advance(const double& input)
  {
    // Convert first-order CT filter to DT filter with bilinear transform
    // based on "AN ALGORITHM FOR THE COMPUTATION OF THE TUSTIN  BILINEAR TRANSFORMATION" by D. Westreich
    double h = 2.0 / dt_;
    double output = mu0_ * input + mu0_ * input_ - (-tau_ * h + 1) * output_;
    output /= tau_ * h + 1;
    input_ = input;
    output_ = output;
    return output;
  }

  //! Sample time
  double dt_ = 0.0;

  //! The time constant tau of the CT system.
  double tau_ = 0.0;

  //! The steady state gain of the CT system.
  double mu0_ = 0.0;

  //! Input & Output
  double input_ = 0.0;
  double output_ = 0.0;
};

class RokubiminiGazeboPlugin : public ModelPlugin
{
public:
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
  std::string jointName_;
  std::string readingTopicName_;

  FirstOrderFilter wrenchFilterFx_;
  FirstOrderFilter wrenchFilterFy_;
  FirstOrderFilter wrenchFilterFz_;
  FirstOrderFilter wrenchFilterMx_;
  FirstOrderFilter wrenchFilterMy_;
  FirstOrderFilter wrenchFilterMz_;
  float temperature_;

#if (GAZEBO_MAJOR_VERSION >= 8)
  ignition::math::Vector3d forceOffset_;
  ignition::math::Vector3d torqueOffset_;
  ignition::math::Vector3d forceDrift_;
  ignition::math::Vector3d torqueDrift_;
#else
  math::Vector3 forceOffset_;
  math::Vector3 torqueOffset_;
  math::Vector3 forceDrift_;
  math::Vector3 torqueDrift_;
#endif

  ros::NodeHandle* nodeHandle_ = nullptr;

  double loopUpdateRate_;

  // ROS publisher
  ros::Publisher ftSensorPublisher_;
};
}  // namespace gazebo
