
#include <rokubimini_bus_manager/BusManager.hpp>

namespace rokubimini
{
bool RokubiminiBusManager::init()
{
  std::string setup_file;

  name_ = nh_->get_name();
  if (!load())
  {
    RCLCPP_ERROR(nh_->get_logger(), "[%s] Could not load bus configuration", name_.c_str());
    return false;
  }

  if (!startup())
  {
    RCLCPP_WARN(nh_->get_logger(), "[%s] Bus Manager could not startup", name_.c_str());
    return false;
  }
  createRokubiminiRosPublishers();
  createRokubiminiRosServices();
  std::vector<std::shared_ptr<Rokubimini>> rokubiminis;
  if (getRokubiminis().empty())
  {
    RCLCPP_ERROR(nh_->get_logger(), "[%s] No rokubimini available", name_.c_str());
    return false;
  }
  bota_worker::WorkerOptions options;
  options.callback_ = std::bind(&RokubiminiBusManager::update, this, std::placeholders::_1);
  options.defaultPriority_ = 10;  // this has high priority
  options.name_ = "RokubiminiBusManager::updateWorker";
  options.timeStep_ = loadTimeStep();
  if (options.timeStep_ != 0)
  {
    RCLCPP_WARN_STREAM(nh_->get_logger(), "Starting Worker at " << 1 / options.timeStep_ << " Hz, based on force/torque sampling rate.");
    if (!this->addWorker(options))
    {
      RCLCPP_ERROR_STREAM(nh_->get_logger(), "[RokubiminiBusManager] Worker " << options.name_ << "could not be added!");
      return false;
    }
  }
  return true;
}

bool RokubiminiBusManager::startup()
{
  if (isRunning_)
  {
    RCLCPP_WARN_STREAM(nh_->get_logger(), "Cannot start up, Rokubimini Bus Manager is already running.");
    return false;
  }
  RCLCPP_DEBUG_STREAM(nh_->get_logger(), "Starting up Rokubimini Bus Manager ...");
  startupWithoutCommunication();
  if (!startupCommunication())
  {
    shutdownWithoutCommunication();
    return false;
  }
  setConfigMode();
  startupWithCommunication();
  setRunMode();
  isRunning_ = true;
  return true;
}

bool RokubiminiBusManager::update(const bota_worker::WorkerEvent& event)
{
  RCLCPP_DEBUG(nh_->get_logger(), "[RokubiminiBusManager]: update called");
  readBus();
  updateProcessReading();
  writeToBus();
  publishRosMessages();
  return true;
}

void RokubiminiBusManager::cleanup()
{
  shutdown();
}

void RokubiminiBusManager::shutdown()
{
  if (!isRunning_)
  {
    RCLCPP_WARN_STREAM(nh_->get_logger(), "Cannot shut down, Rokubimini Bus Manager is not running.");
    return;
  }
  shutdownWithCommunication();
  shutdownBus();
  shutdownWithoutCommunication();
  isRunning_ = false;
}

bool RokubiminiBusManager::addRokubiminiToBus(const std::shared_ptr<Rokubimini>& rokubimini) const
{
  return true;
};
bool RokubiminiBusManager::load()
{
  if (!loadBusParameters())
  {
    RCLCPP_ERROR(nh_->get_logger(), "[%s] Could not load bus parameters", name_.c_str());
    return false;
  }
  RCLCPP_ERROR_STREAM(nh_->get_logger(), "Create rokubis from parameter server");
  if (!createRokubiminisFromParamServer())
  {
    RCLCPP_ERROR(nh_->get_logger(), "[%s] Could not create rokubiminis from parameter server", name_.c_str());
    return false;
  }
  return true;
}

bool RokubiminiBusManager::createRokubiminisFromParamServer()
{
  // TODO use nh_->get_parameters()
  std::map<std::string, std::string> key_map;
  nh_->get_parameters(std::string(nh_->get_namespace()), key_map);
  std::map<std::string, std::string>::iterator map_it;


  // std::vector<std::string> keys;
  // nh_->get_parameters(keys);

  std::string rokubimini_name;
  for (const auto& key : key_map)
  {
    // append only parameter names with "/bus_name/rokubiminis" and have "/name"
    if (key.first.find(std::string(nh_->get_namespace()) + std::string("/rokubiminis")) != std::string::npos && key.first.find("/name") != std::string::npos)
    {
      rokubimini_name = key.second;
      RCLCPP_DEBUG(nh_->get_logger(), "[%s] Key is: %s and name is: %s", name_.c_str(), key.first.c_str(), rokubimini_name.c_str());
      if (!createRokubimini(rokubimini_name))
      {
        RCLCPP_ERROR(nh_->get_logger(), "[%s] Could not create rokubimini", name_.c_str());
        return false;
      };
      RCLCPP_DEBUG(nh_->get_logger(), "[%s] Successfully created rokubimini with name: %s", name_.c_str(), rokubimini_name.c_str());
    }
  }
  // for (const auto& key : keys)
  // {
  //   // append only parameter names with "/bus_name/rokubiminis" and have "/name"
  //   if (key.find(std::string(nh_->get_namespace()) + std::string("/rokubiminis")) != std::string::npos && key.find("/name") != std::string::npos)
  //   {
  //     nh_->get_parameter(key, rokubimini_name);
  //     RCLCPP_DEBUG(nh_->get_logger(), "[%s] Key is: %s and name is: %s", name_.c_str(), key.c_str(), rokubimini_name.c_str());
  //     if (!createRokubimini(rokubimini_name))
  //     {
  //       RCLCPP_ERROR(nh_->get_logger(), "[%s] Could not create rokubimini", name_.c_str());
  //       return false;
  //     };
  //     RCLCPP_DEBUG(nh_->get_logger(), "[%s] Successfully created rokubimini with name: %s", name_.c_str(), rokubimini_name.c_str());
  //   }
  // }
  return true;
}
}  // namespace rokubimini
