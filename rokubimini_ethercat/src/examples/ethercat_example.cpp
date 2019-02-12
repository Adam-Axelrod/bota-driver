
#include <unistd.h>
#include <string>

#include <rokubimini/Command.hpp>
#include <rokubimini/Reading.hpp>

#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>
#include <rokubimini_ethercat/setup/SetupEthercat.hpp>

#include <soem_interface/EthercatBusBase.hpp>

#include <message_logger/message_logger.hpp>

using namespace rokubimini;
using namespace ethercat;

int main(int argc, char** argv) {
  constexpr static unsigned int waitMicroSeconds = 5000;

  std::string setupFile = "/home/markusta/git/rokubimini_ethercat_ros/rokubimini_ethercat/config/setup.yaml";

  std::unique_ptr<rokubimini::ethercat::setup::SetupEthercat> setup =
      std::unique_ptr<rokubimini::ethercat::setup::SetupEthercat>(new rokubimini::ethercat::setup::SetupEthercat());
  setup->fromFile(setupFile);

  std::vector<std::unique_ptr<RokubiminiEthercat>> rokubiminis;
  std::unique_ptr<soem_interface::EthercatBusBase> bus;

  for (const auto& rokubiminiSetup : setup->rokubiminis_) {
    const rokubimini::ethercat::setup::RokubiminiEthercat* rokubiminiEthercatSetup =
        dynamic_cast<rokubimini::ethercat::setup::RokubiminiEthercat*>(rokubiminiSetup);

    auto rokubimini = new RokubiminiEthercat();
    rokubimini->loadSetup(rokubiminiSetup);
    rokubiminis.push_back(std::unique_ptr<RokubiminiEthercat>(rokubimini));

    bus = std::unique_ptr<soem_interface::EthercatBusBase>(new soem_interface::EthercatBusBase(rokubiminiEthercatSetup->ethercatBus_));
    auto slave = new RokubiminiEthercatSlave(rokubiminiEthercatSetup->name_, bus.get(), rokubiminiEthercatSetup->ethercatAddress_,
                                             rokubiminiEthercatSetup->ethercatPdoTypeEnum_);

    bus->addSlave(slave);

    rokubimini->setSlavePointer(slave);
  }

  for (auto& rokubimini : rokubiminis) {
    rokubimini->startupWithoutCommunication();
  }

  bus->startup();

  for (auto& rokubimini : rokubiminis) {
    rokubimini->startupWithCommunication();
  }

  const rokubimini::Command command;
  rokubimini::Reading reading;

  configuration::SensorConfiguration sensorConfig;
  sensorConfig.setImuActive(1);

  bool firstRun = true;

  while (true) {
    bus->updateRead();
    for (auto& rokubimini : rokubiminis) {
      rokubimini->updateProcessReading();
    }

    for (auto& rokubimini : rokubiminis) {
      rokubimini->stageCommand(command);
    }

    for (auto& rokubimini : rokubiminis) {
      rokubimini->updateSendStagedCommand();
    }

    bus->updateWrite();

    for (auto& rokubimini : rokubiminis) {
      rokubimini->getReading(reading);
    }

    if (firstRun) {
      for (auto& rokubimini : rokubiminis) {
        rokubimini->setSensorConfiguration(sensorConfig);
      }
      firstRun = false;
    }

    MELO_INFO_STREAM("external: " << reading.getExternalImu().linearAcceleration_);
    MELO_INFO_STREAM("internal: " << reading.getImu().linearAcceleration_);

    usleep(waitMicroSeconds);
  }

  bus->shutdown();
  return 0;
}