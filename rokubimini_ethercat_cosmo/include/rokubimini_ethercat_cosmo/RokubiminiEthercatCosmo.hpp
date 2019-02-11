#pragma once

#include <memory>

#include <any_node/any_node.hpp>
#include <cosmo_ros/cosmo_ros.hpp>

#include <rokubimini/Reading.hpp>
#include <rokubimini/Command.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>

#include <soem_interface/EthercatBusBase.hpp>

namespace rokubimini_ethercat_cosmo {

using namespace rokubimini;
using namespace ethercat;

class RokubiminiEthercatCosmo : public any_node::Node {
public:
  using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;    

  RokubiminiEthercatCosmo() = delete;
  RokubiminiEthercatCosmo(NodeHandlePtr nh);
  ~RokubiminiEthercatCosmo() override = default;

  bool init() override;
  void cleanup() override { /* no nothing */ };
  void preCleanup() override;
  bool update(const any_worker::WorkerEvent& event);

private:
  std::unique_ptr<RokubiminiEthercat> rokubimini_;
  std::unique_ptr<soem_interface::EthercatBusBase> bus_;

  rokubimini::Command command_;
  rokubimini::Reading reading_;
};

} // namespace rokubimini_ethercat_cosmo