
#include <unistd.h>
#include <string>

#include <rokubimini/Command.hpp>
#include <rokubimini/Reading.hpp>

#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>
#include <rokubimini_ethercat/setup/SetupEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiManagerEthercat.hpp>

#include <soem_interface/EthercatBusBase.hpp>

#include <message_logger/message_logger.hpp>

using namespace rokubimini;
using namespace ethercat;

int main(int argc, char** argv) {
  constexpr static unsigned int waitMicroSeconds = 5000;
  const bool isStandalone = false;
  const bool installSignalHandler = false;

  std::string setupFile;
  if (argc == 2) {
    setupFile = argv[1];
  }
  else {
    MELO_WARN_STREAM("No config file specified");
    MELO_ERROR_STREAM("Correct usage 'rosrun rokubimini_ethercat rokubimini_ethercat_ethercat_example path_to_setup_file'");
  }

  RokubiminiManagerEthercat rokubiminiManager(isStandalone, installSignalHandler);
  rokubiminiManager.loadSetup(setupFile);
  rokubiminiManager.startup();
  
  auto rokubiminis = rokubiminiManager.getRokubiminis();

  const rokubimini::Command command;
  rokubimini::Reading reading;

  while (true) {
    rokubiminiManager.updateCommunicationManagerReadMessages();
    rokubiminiManager.updateProcessReadings();
    for (auto& rokubimini : rokubiminis) {
      rokubimini->stageCommand(command);
    }
    rokubiminiManager.updateSendStagedCommands();
    rokubiminiManager.updateCommunicationManagerWriteMessages();
    for (auto& rokubimini : rokubiminis) {
      rokubimini->getReading(reading);
    }
    usleep(waitMicroSeconds);
  }

  rokubiminiManager.shutdown();
  return 0;
}