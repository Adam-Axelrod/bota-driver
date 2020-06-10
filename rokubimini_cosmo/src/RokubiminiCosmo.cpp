#include <rokubimini_cosmo/RokubiminiCosmo.hpp>

#include <message_logger/message_logger.hpp>

#include <string>

namespace rokubimini_cosmo
{
RokubiminiCosmo::RokubiminiCosmo(any_node::Node::NodeHandlePtr nh)
  : any_node::Node(nh), readingPublishers_(), wrenchPublishers_(), imuPublishers_(), commands_(), readings_()
{
}

bool RokubiminiCosmo::init()
{
  const bool isStandalone = false;
  const bool installSignalHandler = false;
  const double timeStep = param<double>("time_step", 0.01);
  const std::string setupFile = param<std::string>("rokubimini_setup_file", "");

  rokubiminiManager_ = std::make_unique<RokubiminiManager>(isStandalone, installSignalHandler, timeStep);

  if (!rokubiminiManager_->loadSetup(setupFile))
  {
    MELO_ERROR_STREAM("Could not load setup file");
  }

  std::string sensorConfigName;
  unsigned int serialNumber;
  int ftSamplingRate, maxFtSamplingRate = 0;

  for (const auto& rokubimini : rokubiminiManager_->getRokubiminis())
  {
    rokubimini->getSerialNumber(serialNumber);
    sensorConfigName = rokubimini->getName();
    rokubimini->getForceTorqueSamplingRate(ftSamplingRate);
    if (ftSamplingRate > maxFtSamplingRate)
    {
      maxFtSamplingRate = ftSamplingRate;
    }
    MELO_INFO_STREAM("Sensor with: \nconfig name: " << sensorConfigName << "\nS/N: " << serialNumber
                                                    << "\nsampling rate: " << ftSamplingRate);
  }
  if (!rokubiminiManager_->startup())
  {
    MELO_WARN_STREAM("Manager could not startup");
    return false;
  }
  for (const auto& rokubimini : rokubiminiManager_->getRokubiminis())
  {
    auto pubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>(rokubimini->getName() + "_ft_sensor_readings",
                                                                       getNodeHandle());
    pubOptions->rosQueueSize_ = 10;
    pubOptions->rosLatch_ = false;
    pubOptions->autoPublishRos_ = true;
    readingPublishers_.push_back(
        cosmo_ros::advertiseShmRos<RokubiminiReadingShm, RokubiminiReadingRos, rokubimini_ros::ConversionTraits>(
            rokubimini->getName() + "_ft_sensor_readings", pubOptions));

    auto wrenchPubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>(
        rokubimini->getName() + "_ft_sensor_readings/wrench", getNodeHandle());
    wrenchPubOptions->rosQueueSize_ = 10;
    wrenchPubOptions->rosLatch_ = false;
    wrenchPubOptions->autoPublishRos_ = true;
    wrenchPublishers_.push_back(
        cosmo_ros::advertiseShmRos<RokubiminiWrenchShm, RokubiminiWrenchRos, WrenchImuConversionTraits>(
            rokubimini->getName() + "_ft_sensor_wrench", wrenchPubOptions));

    auto imuPubOptions = std::make_shared<cosmo_ros::PublisherRosOptions>(
        rokubimini->getName() + "_ft_sensor_readings/imu", getNodeHandle());
    imuPubOptions->rosQueueSize_ = 10;
    imuPubOptions->rosLatch_ = false;
    imuPubOptions->autoPublishRos_ = true;
    imuPublishers_.push_back(cosmo_ros::advertiseShmRos<RokubiminiImuShm, RokubiminiImuRos, WrenchImuConversionTraits>(
        rokubimini->getName() + "_ft_sensor_imu", imuPubOptions));
  }
  any_worker::WorkerOptions options;
  options.callback_ = std::bind(&RokubiminiCosmo::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10;  // this has high priority
  options.name_ = "RokubiminiCosmo::updateWorker";

  // Mike's addition
  int tempFtSamplingRate = 10000;
  /* the following function has to be after setting the filter in order Sampling rate Object to be updated.
   * The filters are set inside the startup function above */
  // rokubimini_->getForceTorqueSamplingRate(ftSamplingRate);

  /* never compare with equality floats */
  if (timeStep <= 0.000001)
  {
    if (maxFtSamplingRate == 0)
    {
      maxFtSamplingRate = tempFtSamplingRate;
    }
    options.timeStep_ = 1.0 / static_cast<float>(maxFtSamplingRate);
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
  auto rokubiminis = rokubiminiManager_->getRokubiminis();

  MELO_DEBUG("[cosmo:update] staging starting");
  if (!commands_.empty())
  {
    for (auto i = 0; i < rokubiminis.size(); i++)
    {
      /**
      * This might introduce a bug, in case rokubiminis are
      * say 7 and commands are only 5. "Fixing" it to iterate
      * over commands_ doesn't solve the problem (commands_ could have
      * 7 size and rokubiminis 5 or in general
      * commands_.size() != rokubiminis.size()). Maybe the best
      * approach could be to change the container to a map like:
      * map<Rokubimini, Command>.
      *
      * @todo Fix the underlying bug related to unequal size of
      * commands and rokubiminis.
      */
      rokubiminis[i]->stageCommand(commands_[i]);
    }
  }
  MELO_DEBUG("[cosmo:update] staging completed");

  rokubiminiManager_->updateSendStagedCommands();
  rokubiminiManager_->updateCommunicationManagerWriteMessages();

  readings_.clear();
  for (auto i = 0; i < rokubiminis.size(); i++)
  {
    readings_.push_back(rokubiminis[i]->getReading());
    readingPublishers_[i]->publish(readings_[i]);
    wrenchPublishers_[i]->publish(readings_[i].getWrench());
    imuPublishers_[i]->publish(readings_[i].getImu());
  }
  // rokubiminiManager_->update();
  MELO_DEBUG("cosmo:update finished");
  return true;
}

void RokubiminiCosmo::cleanup()
{
  rokubiminiManager_->shutdown();
}

}  // namespace rokubimini_cosmo
