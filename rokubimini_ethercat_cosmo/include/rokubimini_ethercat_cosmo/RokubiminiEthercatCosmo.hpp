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
#include <rokubimini_ros/ConversionTraits.hpp>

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
  void cleanup() override { /* no nothing */ };
  void preCleanup() override;
  bool update(const any_worker::WorkerEvent& event);

private:
  std::shared_ptr<RokubiminiEthercat> rokubimini_;
  std::shared_ptr<soem_interface::EthercatBusBase> bus_;
  std::unique_ptr<RokubiminiManagerEthercat> rokubiminiManager_;

  cosmo_ros::PublisherRosPtr<RokubiminiReadingShm, RokubiminiReadingRos, 
    rokubimini_ros::ConversionTraits> readingPublisher_;

  rokubimini::Command command_;
  rokubimini::Reading reading_;
};

} // namespace rokubimini_ethercat_cosmo