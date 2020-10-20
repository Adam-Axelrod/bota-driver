#include <bota_device_driver/BotaDeviceProduction.hpp>

#include <message_logger/message_logger.hpp>

#include <string>
#include <utility>

namespace bota_device_driver
{
BotaDeviceProduction::BotaDeviceProduction(const any_node::Node::NodeHandlePtr& nh) : nh_(nh), any_node::Node(nh)
{
}

bool BotaDeviceProduction::init()
{
  const bool is_standalone = false;
  const bool install_signal_handler = false;
  const double time_step = param<double>("time_step", 0.01);
  const std::string setup_file = param<std::string>("rokubimini_setup_file", "");
  const std::string sensor_config_name = param<std::string>("sensor_config_name", "");

  rokubiminiManager_ = std::make_unique<RokubiminiManager>(is_standalone, install_signal_handler, time_step);

  if (!rokubiminiManager_->loadSetup(setup_file))
  {
    ROS_ERROR_STREAM("Could not load setup file");
  }

  if (!rokubiminiManager_->prepInitialDeviceCalibration())
  {
    ROS_ERROR("Manager could not perform initial Device Calibration");
    return false;
  }

  if (!rokubiminiManager_->initialDeviceCalibration())
  {
    ROS_ERROR("Manager could not perform initial Device Calibration");
    return false;
  }

  rokubiminiPublishers_.clear();
  if (sensor_config_name.empty())
  {
    // No name specified. Load all available
    std::vector<Rokubimini*> rokubiminis = rokubiminiManager_->getRokubiminis();
    if (rokubiminis.empty())
    {
      ROS_ERROR_STREAM("No rokubimini available");
      return false;
    }
    for (auto rokubimini : rokubiminis)
    {
      rokubiminiPublishers_.emplace_back(initRokubiminiPublisher(rokubimini));
    }
  }
  else
  {
    Rokubimini* rokubimini = rokubiminiManager_->getRokubimini(sensor_config_name);
    if (rokubimini == nullptr)
    {
      ROS_ERROR_STREAM("No configuration found for Rokubimini with name '" << sensor_config_name << "'");
      return false;
    }
    rokubiminiPublishers_.emplace_back(initRokubiminiPublisher(rokubimini));
  }

  any_worker::WorkerOptions options;
  options.callback_ = std::bind(&BotaDeviceProduction::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10;  // this has high priority
  options.name_ = "BotaDeviceProduction::updateWorker";

  int minimumft_sampling_rate = std::numeric_limits<int>::max();
  /* the following function has to be after setting the filter in order Sampling rate Object to be updated.
   * The filters are set inside the startup function above */
  for (auto& rokubimini_publisher : rokubiminiPublishers_)
  {
    int ft_sampling_rate;
    rokubimini_publisher.rokubimini_->getForceTorqueSamplingRate(ft_sampling_rate);
    minimumft_sampling_rate = std::min(minimumft_sampling_rate, ft_sampling_rate);
  }

  /* never compare with equality floats */
  if (time_step <= 0.000001)
  {
    options.timeStep_ = 1.0 / static_cast<float>(minimumft_sampling_rate);
    ROS_WARN_STREAM("Starting Worker at " << 1 / options.timeStep_ << " Hz, based on force/torque sampling rate.");
  }
  else
  {
    options.timeStep_ = time_step;
    ROS_WARN_STREAM("Starting Worker at " << 1 / options.timeStep_ << " Hz, based on selected time step.");
  }

  if (!this->addWorker(options))
  {
    ROS_ERROR_STREAM("[BotaDeviceProduction] Worker " << options.name_ << "could not be added!");
    return false;
  }
  ROS_DEBUG("Finished performing initial Device Calibration");
  return true;
}

bool BotaDeviceProduction::update(const any_worker::WorkerEvent& event)
{
  ROS_DEBUG("[BotaDeviceProduction]: update called");
  rokubiminiManager_->updateCommunicationManagerReadMessages();
  rokubiminiManager_->updateProcessReadings();

  rokubiminiManager_->updateCommunicationManagerWriteMessages();

  for (auto& rokubimini_publisher : rokubiminiPublishers_)
  {
    rokubimini_publisher.rokubimini_->getReading(rokubimini_publisher.reading_);

    rokubimini_msgs::Reading reading;
    reading.header.stamp = rokubimini_publisher.reading_.getWrench().header.stamp;
    reading.header.frame_id = rokubimini_publisher.reading_.getWrench().header.frame_id;
    reading.statusword = rokubimini_publisher.reading_.getStatusword().getData();
    reading.imu = rokubimini_publisher.reading_.getImu();
    reading.wrench = rokubimini_publisher.reading_.getWrench();
    reading.externalImu = rokubimini_publisher.reading_.getExternalImu();
    reading.isForceTorqueSaturated = rokubimini_publisher.reading_.isForceTorqueSaturated();
    reading.temperature = rokubimini_publisher.reading_.getTemperature();

    rokubimini_publisher.readingPublisher_->publish(reading);
    rokubimini_publisher.wrenchPublisher_->publish(rokubimini_publisher.reading_.getWrench());
    rokubimini_publisher.imuPublisher_->publish(rokubimini_publisher.reading_.getImu());
    rokubimini_publisher.temperaturePublisher_->publish(rokubimini_publisher.reading_.getTemperature());
  }
  return true;
}
void BotaDeviceProduction::cleanup()
{
  rokubiminiManager_->shutdown();
}

BotaDeviceProduction::RokubiminiPublisherData BotaDeviceProduction::initRokubiminiPublisher(Rokubimini* rokubimini)
{
  RokubiminiPublisherData rokubimini_publisher;
  rokubimini_publisher.rokubimini_ = rokubimini;

  unsigned int serial_number;
  rokubimini->getSerialNumber(serial_number);
  ROS_DEBUG_STREAM("Sensor with config name: '" << rokubimini->getName() << "' has S/N: " << serial_number);

  rokubimini_publisher.readingPublisher_ = std::make_shared<ros::Publisher>(
      nh_->advertise<RokubiminiReadingRos>(rokubimini->getName() + "/ft_sensor_readings/reading", 10, false));

  rokubimini_publisher.wrenchPublisher_ = std::make_shared<ros::Publisher>(
      nh_->advertise<RokubiminiWrenchRos>(rokubimini->getName() + "/ft_sensor_readings/wrench", 10, false));

  rokubimini_publisher.imuPublisher_ = std::make_shared<ros::Publisher>(
      nh_->advertise<RokubiminiImuRos>(rokubimini->getName() + "/ft_sensor_readings/imu", 10, false));

  rokubimini_publisher.temperaturePublisher_ = std::make_shared<ros::Publisher>(
      nh_->advertise<RokubiminiTemperatureRos>(rokubimini->getName() + "/ft_sensor_readings/temperature", 10, false));

  return rokubimini_publisher;
}
}  // namespace bota_device_driver
