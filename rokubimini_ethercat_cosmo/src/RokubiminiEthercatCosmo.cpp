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

  std::string sensorConfigName = "ROKUB";
  rokubimini_ = rokubiminiManager_->getRokubimini(sensorConfigName);
  if(!rokubiminiManager_->startup()) {
    MELO_WARN_STREAM("Manager could not startup");
    return false;
  }
  unsigned int serialNumber;
  rokubimini_->getSerialNumber(serialNumber);
  MELO_INFO_STREAM("Sensor with config name: '" << sensorConfigName << "' has S/N: " << serialNumber);

  auto pubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>("ft_sensor_readings", getNodeHandle());
  pubOptions->rosQueueSize_ = 10;
  pubOptions->rosLatch_ = false;
  pubOptions->autoPublishRos_ = true;
  readingPublisher_ = cosmo_ros::advertiseShmRos<RokubiminiReadingShm, RokubiminiReadingRos, 
                      rokubimini_ethercat_ros::ConversionTraits>("ft_sensor_readings", pubOptions);

  auto wrenchPubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>("ft_sensor_readings/wrench", getNodeHandle());
  wrenchPubOptions->rosQueueSize_ = 10;
  wrenchPubOptions->rosLatch_ = false;
  wrenchPubOptions->autoPublishRos_ = true;
  wrenchPublisher_ = cosmo_ros::advertiseShmRos<RokubiminiWrenchShm, RokubiminiWrenchRos, 
    WrenchImuConversionTraits>("ft_sensor_wrench", wrenchPubOptions);

  auto imuPubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>("ft_sensor_readings/imu", getNodeHandle());
  imuPubOptions->rosQueueSize_ = 10;
  imuPubOptions->rosLatch_ = false;
  imuPubOptions->autoPublishRos_ = true;
  imuPublisher_ = cosmo_ros::advertiseShmRos<RokubiminiImuShm, RokubiminiImuRos, 
    WrenchImuConversionTraits>("ft_sensor_imu", imuPubOptions);

  any_worker::WorkerOptions options;
  options.callback_ = std::bind(&RokubiminiEthercatCosmo::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10; // this has high priority
  options.name_ = "RokubiminiEthercatCosmo::updateWorker";

  int ftSamplingRate;
  /* the following function has to be after setting the filter in order Sampling rate Object to be updated. 
   * The filters are set inside the startup function above */
  rokubimini_->getForceTorqueSamplingRate(ftSamplingRate);
  /* never compare with equality floats */
  if (timeStep <= 0.000001) {
    options.timeStep_ = 1.0/static_cast<float>(ftSamplingRate);
    MELO_WARN_STREAM("Starting Worker at " << 1/options.timeStep_ << " Hz, based on force/torque sampling rate.");
  }
  else {
    options.timeStep_ = timeStep;
    MELO_WARN_STREAM("Starting Worker at " << 1/options.timeStep_ << " Hz, based on selected time step.");
  }

  if (!this->addWorker(options)) {
    MELO_ERROR_STREAM("[RokubiminiEthercatCosmo] Worker " << options.name_ << "could not be added!");
    return false;
  }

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
  wrenchPublisher_->publish(reading_.getWrench());
  imuPublisher_->publish(reading_.getImu());
  return true;
}

void RokubiminiEthercatCosmo::cleanup() {
  rokubiminiManager_->shutdown();
}

} // namespace rokubimini_ethercat_cosmo
