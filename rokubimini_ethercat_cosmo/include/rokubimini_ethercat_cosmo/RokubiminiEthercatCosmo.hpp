#pragma once

#include <any_node/any_node.hpp>
#include <cosmo_ros/cosmo_ros.hpp>
#include <any_measurements_ros/any_measurements_ros.hpp>
#include <any_measurements/Wrench.hpp>
#include <any_measurements/ImuWithCovariance.hpp>
#include <any_msgs/State.h>
#include <any_msgs/Toggle.h>
#include <rokubimini_ethercat_driver/RokubiminiEthercatDriver.hpp>
#include <any_measurements/Wrench.hpp>
#include <geometry_msgs/WrenchStamped.h>
#include <sensor_msgs/Imu.h>
#include <ros/ros.h>
#include <std_srvs/Trigger.h>

namespace rokubimini_cosmo {

class RokubiminiEthercatCosmo : public any_node::Node {
public:
  using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;    
  using WrenchReadingsShm = any_measurements::Wrench;
  using WrenchReadingsRos = geometry_msgs::WrenchStamped;
  using ImuShm = any_measurements::ImuWithCovariance;
  using ImuRos = sensor_msgs::Imu;

  RokubiminiEthercatCosmo() = delete;
  RokubiminiEthercatCosmo(NodeHandlePtr nh);
  ~RokubiminiEthercatCosmo() override = default;

  bool init() override;
  void cleanup() override;
  bool update(const any_worker::WorkerEvent& event);
private:
  std::unique_ptr<RokubiminiEthercat> rokubimini_;
  std::unique_ptr<soem_interface::EthercatBusBase> bus_;

};

} // namespace rokubimini_cosmo