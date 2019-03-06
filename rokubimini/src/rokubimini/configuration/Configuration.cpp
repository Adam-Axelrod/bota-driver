#include <rokubimini/configuration/Configuration.hpp>

namespace rokubimini {
namespace configuration {

void Configuration::fromFile(const std::string& path) {
  // blabla load the shit from file
  // Clear the configuration first.
  *this = Configuration();

  yaml_tools::YamlNode yamlNode = yaml_tools::YamlNode::FromFile(path);
  if (yamlNode.hasKey("max_command_age")) {
    setMaxCommandAge(yamlNode["max_command_age"].as<double>());
  }
  if (yamlNode.hasKey("auto_stage_last_command")) {
    setAutoStageLastCommand(yamlNode["auto_stage_last_command"].as<bool>());
  }
  if (yamlNode.hasKey("set_reading_to_nan_on_disconnect")) {
    setSetReadingToNanOnDisconnect(yamlNode["set_reading_to_nan_on_disconnect"].as<bool>());
  }

  if (yamlNode.hasKey("sensor_configuration")) {
    SensorConfiguration configuration;
    configuration.fromFile(yamlNode);
    setSensorConfiguration(configuration);
  }

  if(yamlNode.hasKey("sensor_calibration")) {
    calibration::SensorCalibration calibration;
    calibration.fromFile(yamlNode);
    setSensorCalibration(calibration);
  }
}

Configuration& Configuration::operator=(const Configuration& other) {
  maxCommandAge_ = other.getMaxCommandAge();
  autoStageLastCommand_ = other.getAutoStageLastCommand();
  setReadingToNanOnDisconnect_ = other.getSetReadingToNanOnDisconnect();

  return *this;
}

void Configuration::setSetReadingToNanOnDisconnect(const bool setReadingToNanOnDisconnect) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  setReadingToNanOnDisconnect_ = setReadingToNanOnDisconnect;
}

bool Configuration::getSetReadingToNanOnDisconnect() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return setReadingToNanOnDisconnect_;
}

void Configuration::setMaxCommandAge(const double maxCommandAge) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  maxCommandAge_ = maxCommandAge;
}

double Configuration::getMaxCommandAge() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return maxCommandAge_;
}

void Configuration::setAutoStageLastCommand(const bool keepSendingLastCommand) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  autoStageLastCommand_ = keepSendingLastCommand;
}

bool Configuration::getAutoStageLastCommand() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return autoStageLastCommand_;
}

void Configuration::setSensorConfiguration(const SensorConfiguration& sensorConfiguration) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  sensorConfiguration_ = sensorConfiguration;
}

const SensorConfiguration& Configuration::getSensorConfiguration() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return sensorConfiguration_;
}

void Configuration::setSensorCalibration(const calibration::SensorCalibration& sensorCalibration) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  sensorCalibration_ = sensorCalibration;
}

const calibration::SensorCalibration& Configuration::getSensorCalibration() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return sensorCalibration_;
}

}  // namespace configuration
}  // namespace rokubimini