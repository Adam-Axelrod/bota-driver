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
  const bool isStandalone = false;
  const bool installSignalHandler = false;
  const double timeStep = param<double>("time_step", 0.01);
  const std::string setupFile = param<std::string>("rokubimini_setup_file", "");

  rokubiminiManager_ = std::make_unique<RokubiminiManagerEthercat>(isStandalone, installSignalHandler, timeStep);

  if(!rokubiminiManager_->loadSetup(setupFile)) {
    MELO_ERROR_STREAM("Could not load setup file");
  }

  rokubimini_ = std::shared_ptr<RokubiminiEthercat>(rokubiminiManager_->getRokubimini("ROKUB"));
  if(!rokubiminiManager_->startup()) {
    MELO_WARN_STREAM("Manager could not startup");
    return false;
  }

  auto pubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>("forcetorque_readings", getNodeHandle());
  pubOptions->rosQueueSize_ = 10;
  pubOptions->rosLatch_ = false;
  pubOptions->autoPublishRos_ = true;
  readingPublisher_ = cosmo_ros::advertiseShmRos<RokubiminiReadingShm, RokubiminiReadingRos, 
                      rokubimini_ros::ConversionTraits>("forcetorque_readings", pubOptions);

  any_worker::WorkerOptions options;
  options.callback_ = std::bind(&RokubiminiEthercatCosmo::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10; // this has high priority
  options.name_ = "RokubiminiEthercatCosmo::updateWorker";
  options.timeStep_ = timeStep;

  if (!this->addWorker(options)) {
    MELO_ERROR_STREAM("[RokubiminiEthercatCosmo] Worker " << options.name_ << "could not be added!");
    return false;
  }

  MELO_INFO_STREAM("Successfully setup RokubiminiEthercatCosmo");

  return true;
}

bool RokubiminiEthercatCosmo::update(const any_worker::WorkerEvent& event) {
  rokubiminiManager_->updateCommunicationManagerReadMessages();
  rokubiminiManager_->updateProcessReadings();
  rokubimini_->stageCommand(command_);
  rokubiminiManager_->updateSendStagedCommands();
  rokubiminiManager_->updateCommunicationManagerWriteMessages();
  rokubimini_->getReading(reading_);

  readingPublisher_->publish(reading_); 
  return true;
}

void RokubiminiEthercatCosmo::preCleanup() {
  rokubiminiManager_->shutdown();
  bus_->shutdown();
}

} // namespace rokubimini_ethercat_cosmo
