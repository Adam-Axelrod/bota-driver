#pragma once

#include <memory>

#include <any_node/any_node.hpp>
#include <cosmo_ros/cosmo_ros.hpp>

#include <rokubimini/Reading.hpp>
#include <rokubimini/Command.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiManagerEthercat.hpp>
#include <rokubimini_msgs/Command.h>
#include <rokubimini_msgs/Reading.h>
#include <rokubimini_ethercat_ros/ConversionTraits.hpp>

#include <any_msgs/Toggle.h>

#include <soem_interface/EthercatBusBase.hpp>

namespace rokubimini_ethercat_cosmo {

using namespace rokubimini;
using namespace ethercat;

class RokubiminiEthercatCosmo : public any_node::Node {
public:
  using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;
  using RokubiminiReadingShm = Reading;
  using RokubiminiReadingRos = rokubimini_msgs::Reading;

  RokubiminiEthercatCosmo() = delete;
  explicit RokubiminiEthercatCosmo(NodeHandlePtr nh);
  ~RokubiminiEthercatCosmo() override = default;

  bool init() override;
  void cleanup() override;
  bool update(const any_worker::WorkerEvent& event);
  bool calibrateCb(any_msgs::Toggle::Request& req, any_msgs::Toggle::Response& res);

private:
  void setCalibration();
  void setAccelerationRange();

  void setAngularRateRange();

  ros::ServiceServer calibrationServer_;

  std::shared_ptr<RokubiminiEthercat> rokubimini_;
  std::unique_ptr<RokubiminiManagerEthercat> rokubiminiManager_;

  cosmo_ros::PublisherRosPtr<RokubiminiReadingShm, RokubiminiReadingRos, 
    rokubimini_ethercat_ros::ConversionTraits> readingPublisher_;

  rokubimini::Command command_;
  rokubimini::Reading reading_;
};

} // namespace rokubimini_ethercat_cosmo