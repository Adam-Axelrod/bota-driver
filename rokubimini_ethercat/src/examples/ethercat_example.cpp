
#include <string>
#include <unistd.h>

#include <rokubimini/Reading.hpp>
#include <rokubimini/Command.hpp>

#include <rokubimini_ethercat/setup/SetupEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>

#include <soem_interface/EthercatBusBase.hpp>


int main(int argc, char** argv) {
  constexpr static unsigned int waitMicroSeconds = 500;


  std::string busName = "enx000acd223d6c";
  std::string slaveName = "rokubimini_a";
  std::string setupFile = "/blabla/somePath";

  //Manager does:
  // ctor, loadSetup(setupFile), startup


  const uint32_t busAdress = 0;
  soem_interface::EthercatBusBase bus(busName);
  rokubimini::ethercat::RokubiminiEthercatSlave* slave = 
    new rokubimini::ethercat::RokubiminiEthercatSlave(slaveName, &bus, busAdress);

  bus.addSlave(slave);

  std::unique_ptr<rokubimini::ethercat::setup::SetupEthercat> setup 
    = std::unique_ptr<rokubimini::ethercat::setup::SetupEthercat>(new rokubimini::ethercat::setup::SetupEthercat());
  setup->fromFile(setupFile);

  std::vector<std::unique_ptr<rokubimini::ethercat::RokubiminiEthercat>> rokubiminis;

  for (const auto& rokubiminiSetup : setup->rokubiminis_) {
    auto rokubimini = new rokubimini::ethercat::RokubiminiEthercat();
    rokubimini->loadSetup(rokubiminiSetup);
    rokubiminis.push_back(std::unique_ptr<rokubimini::ethercat::RokubiminiEthercat>(rokubimini));
  }

  for(auto& rokubimini : rokubiminis) {
    rokubimini->setSlavePointer(slave);
  }

  for(auto& rokubimini : rokubiminis) {
    rokubimini->startupWithoutCommunication();
  }

  bus.startup();

  for(auto& rokubimini : rokubiminis) {
    rokubimini->startupWithCommunication();
  }

  const rokubimini::Command command;
  rokubimini::Reading reading;

  while(true) {
    bus.updateRead();
    for(auto& rokubimini : rokubiminis) {
      rokubimini->updateProcessReading();
    }

    for(auto& rokubimini : rokubiminis) {
      rokubimini->stageCommand(command);
    }

    for(auto& rokubimini : rokubiminis) {
      rokubimini->updateSendStagedCommand();
    }

    bus.updateWrite();

    for(auto& rokubimini : rokubiminis) {
      rokubimini->getReading(reading);
    }

    usleep(waitMicroSeconds);

  }




  return 0;
}