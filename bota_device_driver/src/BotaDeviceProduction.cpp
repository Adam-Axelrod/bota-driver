#include <bota_device_driver/BotaDeviceProduction.hpp>

#include <string>
#include <utility>

namespace bota_device_production
{
BotaDeviceProduction::BotaDeviceProduction(const bota_node::Node::NodeHandlePtr& nh) : bota_node::Node(nh), nh_(nh)
{
}

bool BotaDeviceProduction::init()
{
  const bool is_standalone = false;
  const bool install_signal_handler = false;
  double time_step;
  std::string setup_file;
  std::string sensor_config_name;
  nh_->param<double>("time_step", time_step, 0.01);
  nh_->param<std::string>("rokubimini_setup_file", setup_file, "");
  nh_->param<std::string>("sensor_config_name", sensor_config_name, "");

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
  rokubiminiManager_->setNodeHandle(nh_);
  rokubiminiManager_->createRokubiminiRosPublishers();
  rokubiminiManager_->createRokubiminiRosServices();
  std::vector<std::shared_ptr<Rokubimini>> rokubiminis;
  if (sensor_config_name.empty())
  {
    // No name specified. Load all available
    rokubiminis = rokubiminiManager_->getRokubiminis();
    if (rokubiminis.empty())
    {
      ROS_ERROR_STREAM("No rokubimini available");
      return false;
    }
  }
  else
  {
    std::shared_ptr<Rokubimini> rokubimini = rokubiminiManager_->getRokubimini(sensor_config_name);
    if (rokubimini == nullptr)
    {
      ROS_ERROR_STREAM("No configuration found for Rokubimini with name '" << sensor_config_name << "'");
      return false;
    }
    rokubiminis.emplace_back(rokubimini);
  }

  bota_worker::WorkerOptions options;
  options.callback_ = std::bind(&BotaDeviceProduction::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10;  // this has high priority
  options.name_ = "BotaDeviceProduction::updateWorker";

  int minimumft_sampling_rate = std::numeric_limits<int>::max();
  /* the following function has to be after setting the filter in order Sampling rate Object to be updated.
   * The filters are set inside the startup function above */
  for (const auto& rokubimini : rokubiminis)
  {
    int ft_sampling_rate;
    rokubimini->getForceTorqueSamplingRate(ft_sampling_rate);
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
  ROS_DEBUG("Finished Performing initial device calibration");
  return true;
}

bool BotaDeviceProduction::update(const bota_worker::WorkerEvent& event)
{
  ROS_DEBUG("[BotaDeviceProduction]: update called");
  rokubiminiManager_->updateCommunicationManagerReadMessages();
  rokubiminiManager_->updateProcessReadings();

  rokubiminiManager_->updateCommunicationManagerWriteMessages();

  rokubiminiManager_->publishRosMessages();
  return true;
}

void BotaDeviceProduction::cleanup()
{
  rokubiminiManager_->shutdown();
}

}  // namespace bota_device_production
