#include <rokubimini/configuration/Configuration.hpp>


namespace rokubimini {
namespace configuration { 

void Configuration::fromFile(const std::string& path) {
  // blabla load the shit from file
  // Clear the configuration first.
  // *this = Configuration();

  // yaml_tools::YamlNode yamlNode = yaml_tools::YamlNode::FromFile(path);
  // if (yamlNode.hasKey("max_command_age"))
  //   setMaxCommandAge(
  //       yamlNode["max_command_age"].as<double>());
  // if (yamlNode.hasKey("auto_stage_last_command"))
  //   setAutoStageLastCommand(
  //       yamlNode["auto_stage_last_command"].as<bool>());
  // if (yamlNode.hasKey("set_reading_to_nan_on_disconnect"))
  //   setSetReadingToNanOnDisconnect(
  //       yamlNode["set_reading_to_nan_on_disconnect"].as<bool>());
  // if (yamlNode.hasKey("error_state_behavior"))
  //   setErrorStateBehavior(
  //       yamlNode["error_state_behavior"].as<uint16_t>());
  // if (yamlNode.hasKey("max_current"))
  //   setMaxCurrent(
  //       yamlNode["max_current"].as<double>());
  // if (yamlNode.hasKey("max_freeze_current"))
  //   setMaxFreezeCurrent(
  //       yamlNode["max_freeze_current"].as<double>());
  // if (yamlNode.hasKey("max_motor_velocity"))
  //   setMaxMotorVelocity(
  //       yamlNode["max_motor_velocity"].as<double>());
  // if (yamlNode.hasKey("max_joint_torque"))
  //   setMaxJointTorque(
  //       yamlNode["max_joint_torque"].as<double>());
  // if (yamlNode.hasKey("current_integrator_saturation"))
  //   setCurrentIntegratorSaturation(
  //       yamlNode["current_integrator_saturation"].as<double>());
  // if (yamlNode.hasKey("joint_torque_integrator_saturation"))
  //   setJointTorqueIntegratorSaturation(
  //       yamlNode["joint_torque_integrator_saturation"].as<double>());
  // if (yamlNode.hasKey("direction"))
  //   setDirection(
  //       yamlNode["direction"].as<int16_t>());
  // if (yamlNode.hasKey("joint_position_limits"))
  // {
  //   if (yamlNode["joint_position_limits"].hasKey("sdk"))
  //     setJointPositionLimitsSdk(common::Limits(
  //         yamlNode["joint_position_limits"]["sdk"]["min"].as<double>(),
  //         yamlNode["joint_position_limits"]["sdk"]["max"].as<double>()));
  //   if (yamlNode["joint_position_limits"].hasKey("soft"))
  //     setJointPositionLimitsSoft(common::Limits(
  //         yamlNode["joint_position_limits"]["soft"]["min"].as<double>(),
  //         yamlNode["joint_position_limits"]["soft"]["max"].as<double>()));
  //   if (yamlNode["joint_position_limits"].hasKey("hard"))
  //     setJointPositionLimitsHard(common::Limits(
  //         yamlNode["joint_position_limits"]["hard"]["min"].as<double>(),
  //         yamlNode["joint_position_limits"]["hard"]["max"].as<double>()));
  // }
  // if (yamlNode.hasKey("joint_position_configurations"))
  // {
  //   for (unsigned int i = 0; i < yamlNode["joint_position_configurations"].size(); i++)
  //   {
  //     addJointPositionConfiguration(
  //         yamlNode["joint_position_configurations"][i]["name"].as<std::string>(),
  //         yamlNode["joint_position_configurations"][i]["value"].as<double>());
  //   }
  // }
  // if (yamlNode.hasKey("imu"))
  // {
  //   if (yamlNode["imu"].hasKey("enable"))
  //     setImuEnable(
  //         yamlNode["imu"]["enable"].as<bool>());
  //   if (yamlNode["imu"].hasKey("accelerometer_range"))
  //     setImuAccelerometerRange(
  //         yamlNode["imu"]["accelerometer_range"].as<uint32_t>());
  //   if (yamlNode["imu"].hasKey("gyroscope_range"))
  //     setImuGyroscopeRange(
  //         yamlNode["imu"]["gyroscope_range"].as<uint32_t>());
  // }
  // if (yamlNode.hasKey("fan"))
  // {
  //   if (yamlNode["fan"].hasKey("mode"))
  //     setFanMode(
  //         yamlNode["fan"]["mode"].as<uint32_t>());
  //   if (yamlNode["fan"].hasKey("intensity"))
  //     setFanIntensity(
  //         yamlNode["fan"]["intensity"].as<uint32_t>());
  //   if (yamlNode["fan"].hasKey("lower_temperature"))
  //     setFanLowerTemperature(
  //         yamlNode["fan"]["lower_temperature"].as<float>());
  //   if (yamlNode["fan"].hasKey("upper_temperature"))
  //     setFanUpperTemperature(
  //         yamlNode["fan"]["upper_temperature"].as<float>());
  // }
  // if (yamlNode.hasKey("modes"))
  // {
  //   for (unsigned int i = 0; i < yamlNode["modes"].size(); i++)
  //   {
  //     const std::string modeName = yamlNode["modes"][i]["name"].as<std::string>();
  //     mode::ModeBasePtr mode = getMode(mode::modeNameToEnum(modeName));
  //     if (!mode)
  //     {
  //       ANYDRIVE_LOGGED_ERROR("Mode name '" << modeName << "' does not exist, cannot set gains.");
  //       continue;
  //     }
  //     mode->setPidGains(mode::PidGainsF(
  //         yamlNode["modes"][i]["gains"]["p"].as<double>(),
  //         yamlNode["modes"][i]["gains"]["i"].as<double>(),
  //         yamlNode["modes"][i]["gains"]["d"].as<double>()));
  //   }
  // }
  // if (yamlNode.hasKey("goal_states"))
  // {
  //   if (yamlNode["goal_states"].hasKey("startup"))
  //   setGoalStateEnumStartup(fsm::stateNameToEnum(
  //       yamlNode["goal_states"]["startup"].as<std::string>()));
  //   if (yamlNode["goal_states"].hasKey("shutdown"))
  //   setGoalStateEnumShutdown(fsm::stateNameToEnum(
  //       yamlNode["goal_states"]["shutdown"].as<std::string>()));
  // }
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


}
}