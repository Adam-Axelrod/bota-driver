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
  virtual ~RokubiminiEthercatBusManager() = default;

  bool loadSetup(const rokubimini::ethercat::setup::Setup* setup, RokubiminiManagerEthercat* rokubiminiManager);
};

}  // namespace ethercat
}  // namespace rokubimini