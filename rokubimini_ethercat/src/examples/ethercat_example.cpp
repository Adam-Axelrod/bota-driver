
#include <string>

#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>

#include <soem_interface/EthercatBusBase.hpp>


int main(int argc, char** argv) {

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

  rokubimini::setup::Rokubimini setup;
  // setup.fromFile(setupFile);

  rokubimini::ethercat::RokubiminiEthercat rokubimini;

  rokubimini.loadSetup(&setup);
  // rokubimini.setSlavePointer(slave);

  while(true) {
    // system_->getAnydriveManager()->updateCommunicationManagerReadMessages();
    // system_->getAnydriveManager()->updateProcessReadings();
    // system_->getAnydriveManager()->updateStageCommands();
    // system_->getAnydriveManager()->updateSendStagedCommands();
    // system_->getAnydriveManager()->updateCommunicationManagerWriteMessages();




  }




  return 0;
}