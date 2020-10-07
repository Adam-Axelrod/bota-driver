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
    MELO_ERROR_STREAM("Could not load setup file");
  }

  if (!rokubiminiManager_->initialDeviceCalibration())
  {
    MELO_ERROR("Manager could not perform initial Device Calibration");
    return false;
  }
  MELO_DEBUG("Finished performing initial Device Calibration");
  return true;
}

void BotaDeviceProduction::cleanup()
{
  rokubiminiManager_->shutdown();
}
}  // namespace bota_device_driver
