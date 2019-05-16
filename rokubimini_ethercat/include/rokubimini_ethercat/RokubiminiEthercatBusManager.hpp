#pragma once

// std
#include <memory>
#include <mutex>

// rokubimini
#include <soem_interface/EthercatBusManagerBase.hpp>

#include <rokubimini/setup/Setup.hpp>
#include <rokubimini_ethercat/setup/RokubiminiEthercat.hpp>

namespace rokubimini {
namespace ethercat {

class RokubiminiManagerEthercat;

class RokubiminiEthercatBusManager : public soem_interface::EthercatBusManagerBase {
 public:
  RokubiminiEthercatBusManager() = default;
  ~RokubiminiEthercatBusManager() = default;

  bool loadSetup(const std::shared_ptr<rokubimini::setup::Setup> setup, RokubiminiManagerEthercat* rokubiminiManager);
  bool addRokubiminiToBus(
    RokubiminiEthercat* rokubimini, 
    soem_interface::EthercatBusBase* bus, 
    const std::shared_ptr<setup::RokubiminiEthercat> rokubiminiEthercatSetup) const;
};

using RokubiminiEthercatBusManagerPtr = std::shared_ptr<RokubiminiEthercatBusManager>;

}  // namespace ethercat
}  // namespace rokubimini