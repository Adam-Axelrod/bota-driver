#include <rokubimini_ethercat_cosmo/RokubiminiEthercatCosmo.hpp>

#include <message_logger/message_logger.hpp>

#include <rokubimini_ethercat/setup/SetupEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>

namespace rokubimini_ethercat_cosmo {

RokubiminiEthercatCosmo::RokubiminiEthercatCosmo(any_node::Node::NodeHandlePtr nh):
  any_node::Node(nh)
{
}

bool RokubiminiEthercatCosmo::init() {
  const std::string setupFile = param<std::string>("rokubimini_setup_file", "");

  auto setup = std::unique_ptr<rokubimini::ethercat::setup::SetupEthercat>(new rokubimini::ethercat::setup::SetupEthercat());
  setup->fromFile(setupFile);

  const auto rokubiminiEthercatSetup = dynamic_cast<rokubimini::ethercat::setup::RokubiminiEthercat*>(setup->rokubiminis_.front());

  auto rokubiminiPtr = new RokubiminiEthercat();
  rokubiminiPtr->loadSetup(setup->rokubiminis_.front());
  rokubimini_ = std::unique_ptr<RokubiminiEthercat>(rokubiminiPtr);

  bus_ = std::unique_ptr<soem_interface::EthercatBusBase>(new soem_interface::EthercatBusBase(rokubiminiEthercatSetup->ethercatBus_));

  RokubiminiEthercatSlave* slave = 
    new RokubiminiEthercatSlave(
      rokubiminiEthercatSetup->name_, bus_.get(), rokubiminiEthercatSetup->ethercatAddress_, rokubiminiEthercatSetup->ethercatPdoTypeEnum_);
  
  bus_->addSlave(slave);

  rokubimini_->setSlavePointer(slave);
  rokubimini_->startupWithoutCommunication();
  bus_->startup();
  rokubimini_->startupWithCommunication();

  auto optionsImu = std::make_shared<cosmo_ros::PublisherRosOptions>("forcetorque_readings", getNodeHandle());
  optionsImu->rosQueueSize_ = 10;
  optionsImu->rosLatch_ = false;
  optionsImu->autoPublishRos_ = true;
  readingPublisher_ = cosmo_ros::advertiseShmRos<RokubiminiReadingShm, RokubiminiReadingRos, 
                      rokubimini_ros::ConversionTraits>("forcetorque_readings", optionsImu);

  any_worker::WorkerOptions options;
  options.callback_ = std::bind(&RokubiminiEthercatCosmo::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10; // this has high priority
  options.name_ = "RokubiminiEthercatCosmo::updateWorker";
  options.timeStep_ = param<double>("time_step", 0.01);

  if (!this->addWorker(options)) {
    MELO_ERROR_STREAM("[RokubiminiEthercatCosmo] Worker " << options.name_ << "could not be added!");
    return false;
  }

  MELO_INFO_STREAM("Successfully setup RokubiminiEthercatCosmo");

  return true;
}

bool RokubiminiEthercatCosmo::update(const any_worker::WorkerEvent& event) {
  bus_->updateRead();
  rokubimini_->updateProcessReading();
  rokubimini_->stageCommand(command_);
  rokubimini_->updateSendStagedCommand();
  bus_->updateWrite();
  rokubimini_->getReading(reading_);

  readingPublisher_->publish(reading_);  
  return true;
}

void RokubiminiEthercatCosmo::preCleanup() {
  rokubimini_->shutdownWithCommunication();
  bus_->shutdown();
}

} // namespace rokubimini_ethercat_cosmo
