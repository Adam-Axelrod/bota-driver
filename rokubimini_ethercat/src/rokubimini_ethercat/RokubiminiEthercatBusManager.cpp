
#include <rokubimini_ethercat/setup/SetupEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiManagerEthercat.hpp>

#include <rokubimini_ethercat/RokubiminiEthercatBusManager.hpp>

namespace rokubimini {
namespace ethercat {

bool RokubiminiEthercatBusManager::loadSetup(const std::shared_ptr<rokubimini::setup::Setup> setup, RokubiminiManagerEthercat* rokubiminiManager) {
  assert(std::dynamic_pointer_cast<setup::SetupEthercat>(setup));

  // Loop through all Rokubiminis and create their buses.
  for (const auto& rokubiminiSetup : setup->rokubiminis_) {
    const auto rokubiminiEthercatSetup =
        std::dynamic_pointer_cast<setup::RokubiminiEthercat>(rokubiminiSetup);
        
    const std::string busName = rokubiminiEthercatSetup->ethercatBus_;
    if (busName.empty()) {
      MELO_ERROR_STREAM("Rokubimini '" << rokubiminiSetup->name_ << "': The name of the bus is empty.");
      return false;
    }
    soem_interface::EthercatBusBase* bus;
    const auto& it = buses_.find(busName);
    if (it == buses_.end()) {
      // Create a new bus.
      bus = new soem_interface::EthercatBusBase(busName);
      buses_.insert(std::make_pair(busName, std::unique_ptr<soem_interface::EthercatBusBase>(bus)));
    }
    else {
      // Take existing bus.
      bus = it->second.get();
    }

    const auto rokubimini = rokubiminiManager->getRokubimini(rokubiminiEthercatSetup->name_);

    if(!addRokubiminiToBus(rokubimini, bus, rokubiminiEthercatSetup)) {
      return false;
    }
  }

  return true;
}

bool RokubiminiEthercatBusManager::addRokubiminiToBus(
  RokubiminiEthercat* rokubimini, 
  soem_interface::EthercatBusBase* bus,
  const std::shared_ptr<setup::RokubiminiEthercat> rokubiminiEthercatSetup) const{

  auto slave = std::make_shared<RokubiminiEthercatSlave>(
    rokubiminiEthercatSetup->name_, bus, rokubiminiEthercatSetup->ethercatAddress_, rokubiminiEthercatSetup->ethercatPdoTypeEnum_);

  if (!bus->addSlave(slave)) {
    return false;    
  }

  rokubimini->setSlavePointer(slave);
  return true;  
}

}
}