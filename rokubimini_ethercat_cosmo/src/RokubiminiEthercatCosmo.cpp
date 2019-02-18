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
  if(!rokubiminiManager_.loadSetup(setupFile)) {
    MELO_ERROR_STREAM("Could not load setup file");
  }

  rokubimini_ = std::shared_ptr<RokubiminiEthercat>(rokubiminiManager_.getRokubimini("ROKUB"));
  bus_ = rokubiminiManager_.getBusManager()->getBusByName("enx000acd223d6c");

  // rokubiminiManager_.startup();
  bus_->startup();
  bus_->setState(EC_STATE_OPERATIONAL);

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
  options.timeStep_ = param<double>("time_step", 0.01);

  if (!this->addWorker(options)) {
    MELO_ERROR_STREAM("[RokubiminiEthercatCosmo] Worker " << options.name_ << "could not be added!");
    return false;
  }

  MELO_INFO_STREAM("Successfully setup RokubiminiEthercatCosmo");

  return true;
}

bool RokubiminiEthercatCosmo::update(const any_worker::WorkerEvent& event) {
  rokubiminiManager_.updateCommunicationManagerReadMessages();
  rokubiminiManager_.updateProcessReadings();
  rokubimini_->stageCommand(command_);
  rokubiminiManager_.updateSendStagedCommands();
  rokubiminiManager_.updateCommunicationManagerWriteMessages();
  rokubimini_->getReading(reading_);

  readingPublisher_->publish(reading_); 
  return true;
}

void RokubiminiEthercatCosmo::preCleanup() {
  rokubimini_->shutdownWithCommunication();
  bus_->shutdown();
}

} // namespace rokubimini_ethercat_cosmo
