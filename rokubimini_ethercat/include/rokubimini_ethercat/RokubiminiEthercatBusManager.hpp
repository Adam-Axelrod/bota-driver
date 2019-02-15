#pragma once

// std
#include <memory>
#include <mutex>

// rokubimini
#include <soem_interface/EthercatBusManagerBase.hpp>

#include <rokubimini/setup/Setup.hpp>

namespace rokubimini {
namespace ethercat {

class RokubiminiManagerEthercat;

class RokubiminiEthercatBusManager : public soem_interface::EthercatBusManagerBase {
 public:
  RokubiminiEthercatBusManager() = default;
  ~RokubiminiEthercatBusManager() = default;

  void addEthercatBus(const std::pair<std::string, soem_interface::EthercatBusBasePtr>& busPair);

  bool loadSetup(const std::shared_ptr<rokubimini::setup::Setup> setup, RokubiminiManagerEthercat* rokubiminiManager);
};

using RokubiminiEthercatBusManagerPtr = std::shared_ptr<RokubiminiEthercatBusManager>;

}  // namespace ethercat
}  // namespace rokubimini