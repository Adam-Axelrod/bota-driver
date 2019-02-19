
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
  const std::string setupFile = "/home/markusta/git/rokubimini_ethercat_ros/rokubimini_ethercat/config/setup.yaml";

  RokubiminiManagerEthercat rokubiminiManager(isStandalone, installSignalHandler);
  rokubiminiManager.loadSetup(setupFile);

  rokubiminiManager.startup();

  auto rokubiminis = rokubiminiManager.getRokubiminis();

  const rokubimini::Command command;
  rokubimini::Reading reading;

  configuration::SensorConfiguration sensorConfig;
  sensorConfig.setImuActive(1);

  // bool firstRun = true;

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

    // if (firstRun) {
    //   for (auto& rokubimini : rokubiminis) {
    //     rokubimini->setSensorConfiguration(sensorConfig);
    //   }
    //   firstRun = false;
    // }

    // MELO_INFO_STREAM("external: " << reading.getExternalImu().linearAcceleration_);
    // MELO_INFO_STREAM("internal: " << reading.getImu().linearAcceleration_);

    usleep(waitMicroSeconds);
  }

  rokubiminiManager.shutdown();
  return 0;
}