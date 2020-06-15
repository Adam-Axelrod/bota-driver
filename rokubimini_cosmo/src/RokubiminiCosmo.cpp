#include <rokubimini_cosmo/RokubiminiCosmo.hpp>

#include <message_logger/message_logger.hpp>

#include <string>

namespace rokubimini_cosmo
{
RokubiminiCosmo::RokubiminiCosmo(any_node::Node::NodeHandlePtr nh) : any_node::Node(nh)
{
}

bool RokubiminiCosmo::init()
{
  const bool isStandalone = false;
  const bool installSignalHandler = false;
  const double timeStep = param<double>("time_step", 0.01);
  const std::string setupFile = param<std::string>("rokubimini_setup_file", "");
  const std::string sensorConfigName = param<std::string>("sensor_config_name", "");

  rokubiminiManager_ = std::make_unique<RokubiminiManager>(isStandalone, installSignalHandler, timeStep);

  if (!rokubiminiManager_->loadSetup(setupFile))
  {
    MELO_ERROR_STREAM("Could not load setup file");
  }

  if (!rokubiminiManager_->startup())
  {
    MELO_WARN_STREAM("Manager could not startup");
    return false;
  }

  rokubiminiPublishers_.clear();
  if (sensorConfigName == "")
  {
    // No name specified. Load all available
    std::vector<Rokubimini*> rokubiminis = rokubiminiManager_->getRokubiminis();
    if (rokubiminis.empty())
    {
      MELO_ERROR_STREAM("No rokubimini available")
      return false;
    }
    for (auto rokubimini : rokubiminis)
    {
      rokubiminiPublishers_.emplace_back(initRokubiminiPublisher(rokubimini));
    }
  }
  else
  {
    Rokubimini* rokubimini = rokubiminiManager_->getRokubimini(sensorConfigName);
    if (rokubimini == nullptr)
    {
      MELO_ERROR_STREAM("No configuration found for Rokubimini with name '" << sensorConfigName << "'")
      return false;
    }
    rokubiminiPublishers_.emplace_back(initRokubiminiPublisher(rokubimini));
  }

  any_worker::WorkerOptions options;
  options.callback_ = std::bind(&RokubiminiCosmo::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10;  // this has high priority
  options.name_ = "RokubiminiCosmo::updateWorker";

  int minimumftSamplingRate = std::numeric_limits<int>::max();
  /* the following function has to be after setting the filter in order Sampling rate Object to be updated.
   * The filters are set inside the startup function above */
  for (auto& rokubiminiPublisher : rokubiminiPublishers_)
  {
    int ftSamplingRate;
    rokubiminiPublisher.rokubimini_->getForceTorqueSamplingRate(ftSamplingRate);
    minimumftSamplingRate = std::min(minimumftSamplingRate, ftSamplingRate);
  }

  /* never compare with equality floats */
  if (timeStep <= 0.000001)
  {
    options.timeStep_ = 1.0 / static_cast<float>(minimumftSamplingRate);
    MELO_WARN_STREAM("Starting Worker at " << 1 / options.timeStep_ << " Hz, based on force/torque sampling rate.");
  }
  else
  {
    options.timeStep_ = timeStep;
    MELO_WARN_STREAM("Starting Worker at " << 1 / options.timeStep_ << " Hz, based on selected time step.");
  }

  if (!this->addWorker(options))
  {
    MELO_ERROR_STREAM("[RokubiminiCosmo] Worker " << options.name_ << "could not be added!");
    return false;
  }
  MELO_DEBUG("Finished initializing cosmo");
  return true;
}

bool RokubiminiCosmo::update(const any_worker::WorkerEvent& event)
{
  MELO_DEBUG("cosmo:update called");
  rokubiminiManager_->updateCommunicationManagerReadMessages();
  rokubiminiManager_->updateProcessReadings();

  for (auto& rokubiminiPublisher : rokubiminiPublishers_)
  {
    rokubiminiPublisher.rokubimini_->stageCommand(rokubiminiPublisher.command_);
  }

  rokubiminiManager_->updateSendStagedCommands();
  rokubiminiManager_->updateCommunicationManagerWriteMessages();

  for (auto& rokubiminiPublisher : rokubiminiPublishers_)
  {
    rokubiminiPublisher.rokubimini_->getReading(rokubiminiPublisher.reading_);
    rokubiminiPublisher.readingPublisher_->publish(rokubiminiPublisher.reading_);
    rokubiminiPublisher.wrenchPublisher_->publish(rokubiminiPublisher.reading_.getWrench());
    rokubiminiPublisher.imuPublisher_->publish(rokubiminiPublisher.reading_.getImu());
  }
  return true;
}

void RokubiminiCosmo::cleanup()
{
  rokubiminiManager_->shutdown();
}

RokubiminiCosmo::RokubiminiPublisherData RokubiminiCosmo::initRokubiminiPublisher(Rokubimini* rokubimini)
{
  RokubiminiPublisherData rokubiminiPublisher;
  rokubiminiPublisher.rokubimini_ = rokubimini;

  unsigned int serialNumber;
  rokubimini->getSerialNumber(serialNumber);
  MELO_INFO_STREAM("Sensor with config name: '" << rokubimini->getName() << "' has S/N: " << serialNumber);

  auto pubOptions =
      std::make_shared<cosmo_ros::PublisherRosOptions>(rokubimini->getName() + "/ft_sensor_readings", getNodeHandle());
  pubOptions->rosQueueSize_ = 10;
  pubOptions->rosLatch_ = false;
  pubOptions->autoPublishRos_ = true;
  rokubiminiPublisher.readingPublisher_ =
      cosmo_ros::advertiseShmRos<RokubiminiReadingShm, RokubiminiReadingRos, rokubimini_ros::ConversionTraits>(
          rokubimini->getName() + "/ft_sensor_readings", pubOptions);

  auto wrenchPubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>(
      rokubimini->getName() + "/ft_sensor_readings/wrench", getNodeHandle());
  wrenchPubOptions->rosQueueSize_ = 10;
  wrenchPubOptions->rosLatch_ = false;
  wrenchPubOptions->autoPublishRos_ = true;
  rokubiminiPublisher.wrenchPublisher_ =
      cosmo_ros::advertiseShmRos<RokubiminiWrenchShm, RokubiminiWrenchRos, WrenchImuConversionTraits>(
          rokubimini->getName() + "/ft_sensor_wrench", wrenchPubOptions);

  auto imuPubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>(
      rokubimini->getName() + "/ft_sensor_readings/imu", getNodeHandle());
  imuPubOptions->rosQueueSize_ = 10;
  imuPubOptions->rosLatch_ = false;
  imuPubOptions->autoPublishRos_ = true;
  rokubiminiPublisher.imuPublisher_ =
      cosmo_ros::advertiseShmRos<RokubiminiImuShm, RokubiminiImuRos, WrenchImuConversionTraits>(
          rokubimini->getName() + "/ft_sensor_imu", imuPubOptions);

  return rokubiminiPublisher;
}
}  // namespace rokubimini_cosmo
