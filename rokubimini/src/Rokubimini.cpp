// std
#include <chrono>

// anydrive
#include "anydrive/Anydrive.hpp"


namespace anydrive {


bool Anydrive::loadSetup(const setup::AnydrivePtr& setup)
{
  name_ = setup->name_;
  configuration_ = setup->configuration_;
  return true;
}

std::string Anydrive::getName() const
{
  return name_;
}

configuration::Configuration& Anydrive::getConfiguration()
{
  return configuration_;
}

const configuration::Configuration& Anydrive::getConfiguration() const
{
  return configuration_;
}

void Anydrive::addReadingCb(const ReadingCb& readingCb, const int priority)
{
  readingCbs_.insert({priority, readingCb});
}

void Anydrive::addErrorCb(const ErrorCb& errorCb, const int priority)
{
  errorCbs_.insert({priority, errorCb});
}

void Anydrive::addErrorRecoveredCb(const ErrorRecoveredCb& errorRecoveredCb, const int priority)
{
  errorRecoveredCbs_.insert({priority, errorRecoveredCb});
}

void Anydrive::addFatalCb(const FatalCb& fatalCb, const int priority)
{
  fatalCbs_.insert({priority, fatalCb});
}

void Anydrive::addFatalRecoveredCb(const FatalRecoveredCb& fatalRecoveredCb, const int priority)
{
  fatalRecoveredCbs_.insert({priority, fatalRecoveredCb});
}

void Anydrive::addDeviceDisconnectedCb(const DeviceDisconnectedCb& deviceDisconnectedCb, const int priority)
{
  deviceDisconnectedCbs_.insert({priority, deviceDisconnectedCb});
}

void Anydrive::addDeviceReconnectedCb(const DeviceReconnectedCb& deviceReconnectedCb, const int priority)
{
  deviceReconnectedCbs_.insert({priority, deviceReconnectedCb});
}

void Anydrive::startupWithoutCommunication()
{
  ANYDRIVE_NAMED_DEBUG("Starting up ANYdrive without communication ...");

  const fsm::StateEnum goalStateEnumStartup = getConfiguration().getGoalStateEnumStartup();
  if (goalStateEnumStartup == fsm::StateEnum::NA)
    ANYDRIVE_NAMED_DEBUG("No startup goal state has been set.")
  else
    stateMachine_.setGoalStateEnum(goalStateEnumStartup);
  if (getConfiguration().getAutoStageLastCommand())
    stageFreeze();
}

void Anydrive::shutdownWithCommunication()
{
  ANYDRIVE_NAMED_DEBUG("Preparing to shut down ANYdrive ...");
  fsm::StateEnum goalStateEnumShutdown = getConfiguration().getGoalStateEnumShutdown();
  if (deviceIsMissing())
  {
    ANYDRIVE_NAMED_WARN("Device is missing, cannot transition to shutdown state '" <<
        fsm::stateEnumToName(goalStateEnumShutdown) << "'.");
  }
  else if (getActiveStateEnum() == fsm::StateEnum::Error ||
           getActiveStateEnum() == fsm::StateEnum::Fatal)
  {
    // Nothing should be done.
    return;
  }
  else
  {
    // Special case if the drive is in ControlOp.
    if (getActiveStateEnum() == fsm::StateEnum::ControlOp)
    {
      stageFreeze();

      // The drive should not remain in ControlOp.
      if (goalStateEnumShutdown == fsm::StateEnum::NA)
      {
        goalStateEnumShutdown = fsm::StateEnum::MotorOp;
      }
    }

    // Reach the shutdown goal state if it is set.
    if (goalStateEnumShutdown == fsm::StateEnum::NA)
    {
      ANYDRIVE_NAMED_DEBUG("No shutdown goal state has been set.");
    }
    else
    {
      if (setGoalStateEnum(goalStateEnumShutdown, true))
        ANYDRIVE_NAMED_DEBUG("Shutdown goal state has been reached.")
      else
        ANYDRIVE_LOGGED_NAMED_ERROR("Shutdown goal state has not been reached within timeout.")
    }
  }
}

void Anydrive::shutdownWithoutCommunication()
{
  ANYDRIVE_NAMED_DEBUG("Shutting down ANYdrive ...");
//  communicationInterface_->shutdown();
}

fsm::StateEnum Anydrive::getActiveStateEnum() const
{
  return stateMachine_.getActiveStateEnum();
}

fsm::StateEnum Anydrive::getGoalStateEnum() const
{
  return stateMachine_.getGoalStateEnum();
}

bool Anydrive::goalStateHasBeenReached() const
{
  return stateMachine_.goalStateHasBeenReached();
}

bool Anydrive::setGoalStateEnum(
    const fsm::StateEnum goalStateEnum,
    const bool reachState,
    const double timeout,
    const double checkingFrequency)
{
  stateMachine_.setGoalStateEnum(goalStateEnum);

  if (!reachState)
    return true;

  const double timeStep = 1.0/checkingFrequency;
  double timeSlept = 0.0;
  while (true)
  {
    if (timeSlept > timeout)
      return false;
    if (goalStateHasBeenReached())
      return true;
    thread_sleep(timeStep);
    timeSlept += timeStep;
  }
}

void Anydrive::clearGoalStateEnum()
{
  stateMachine_.clearGoalStateEnum();
}

void Anydrive::errorCb()
{
  for (const auto& errorCb : errorCbs_)
    errorCb.second(getName());
}

void Anydrive::errorRecoveredCb()
{
  clearGoalStateEnum();
  for (const auto& errorRecoveredCb : errorRecoveredCbs_)
    errorRecoveredCb.second(getName());
}

bool Anydrive::deviceIsInErrorState()
{
  return getStatusword().getStateEnum() == fsm::StateEnum::Error;
}

void Anydrive::fatalCb()
{
  for (const auto& fatalCb : fatalCbs_)
    fatalCb.second(getName());
}

void Anydrive::fatalRecoveredCb()
{
  clearGoalStateEnum();
  for (const auto& fatalRecoveredCb : fatalRecoveredCbs_)
    fatalRecoveredCb.second(getName());
}

bool Anydrive::deviceIsInFatalState()
{
  return getStatusword().getStateEnum() == fsm::StateEnum::Fatal;
}

void Anydrive::deviceDisconnectedCb()
{
  statuswordRequested_ = false;
  clearGoalStateEnum();
  for (const auto& deviceDisconnectedCb : deviceDisconnectedCbs_)
    deviceDisconnectedCb.second(getName());

  // Set statusword and reading accordingly.
//  statusword_.resetData();
  ReadingExtended reading;
  const any_measurements::Time stamp = any_measurements::Time::NowWallClock();

  {
    std::lock_guard<std::recursive_mutex> lock(readingMutex_);
    StateExtended& state = reading_.getState();
    state.setStamp(stamp);
    state.setStatusword(statusword_);
    if (getConfiguration().getSetReadingToNanOnDisconnect())
    {
      // State.
      state.setCurrent(nan_);
      state.setGearPosition(nan_);
      state.setGearVelocity(nan_);
      state.setJointPosition(nan_);
      state.setJointVelocity(nan_);
      state.setJointAcceleration(nan_);
      state.setJointTorque(nan_);

      // Extended state.
      state.setMotorPosition(nan_);
      state.setMotorVelocity(nan_);
      state.setGearPositionTicks(0);
      state.setJointPositionTicks(0);
      state.setTemperature(nan_);
      state.setVoltage(nan_);
      state.setTimestamp(0);
      state.setDesiredCurrentD(nan_);
      state.setMeasuredCurrentD(nan_);
      state.setDesiredCurrentQ(nan_);
      state.setMeasuredCurrentQ(nan_);
      state.setMeasuredCurrentPhaseU(nan_);
      state.setMeasuredVoltagePhaseU(nan_);
      state.setMeasuredCurrentPhaseV(nan_);
      state.setMeasuredVoltagePhaseV(nan_);
      state.setMeasuredCurrentPhaseW(nan_);
      state.setMeasuredVoltagePhaseW(nan_);
    }
    reading = reading_;
  }

  // External reading callbacks.
  for (const auto& readingCb : readingCbs_)
    readingCb.second(getName(), reading);
}

void Anydrive::deviceReconnectedCb()
{
  setGoalStateEnum(getConfiguration().getGoalStateEnumStartup());
  for (const auto& deviceReconnectedCb : deviceReconnectedCbs_)
    deviceReconnectedCb.second(getName());
}

bool Anydrive::isWithinJointPositionLimitsSdk() const
{
  common::Limits limits;
  getJointPositionLimitsSdk(limits);
  return limits.liesWithin(getReading().getState().getJointPosition());
}

bool Anydrive::isWithinJointPositionLimitsSoft() const
{
  return getStatusword().hasErrorJointPositionLimitsSoft();
}

bool Anydrive::isWithinJointPositionLimitsHard() const
{
  return getStatusword().hasFatalJointPositionLimitsHard();
}

bool Anydrive::getDriveInfo(DriveInfo& driveInfo) const
{
  if (getActiveStateEnum() != fsm::StateEnum::Configure)
  {
    ANYDRIVE_LOGGED_NAMED_ERROR("Device needs to be in configure state to get the drive info.");
    return false;
  }

  bool success = true;
  success &= getDriveInfoSerialNumber(driveInfo.getSerialNumber());
  success &= getDriveInfoName(driveInfo.getName());
  success &= getDriveInfoId(driveInfo.getId());
  success &= getDriveInfoBootloaderVersion(driveInfo.getBootloaderVersion());
  success &= getDriveInfoFirmwareVersion(driveInfo.getFirmwareVersion());
  return success;
}

bool Anydrive::getCalibration(
    const calibration::CalibrationTypeEnum calibrationTypeEnum,
    calibration::parameter::Calibration& calibration) const
{
  if (getActiveStateEnum() != fsm::StateEnum::Calibrate)
  {
    ANYDRIVE_LOGGED_NAMED_ERROR("Device needs to be in calibrate state to get calibration values.");
    return false;
  }

  bool success = true;
  success &= getCalibrationMotorEncoderOffset(calibrationTypeEnum, calibration.motorEncoderOffset_);
  success &= getCalibrationMotorEncoderParameters(calibrationTypeEnum, calibration.motorEncoderParameters_);
  success &= getCalibrationGearJointEncoderOffset(calibrationTypeEnum, calibration.gearJointEncoderOffset_);
  success &= getCalibrationGearAndJointEncoderHoming(calibrationTypeEnum, calibration.gearAndJointEncoderHoming_);
  success &= getCalibrationImuGyroscopeDcBias(calibrationTypeEnum, calibration.imuGyroscopeDcBias_);
  success &= getCalibrationSpringStiffness(calibrationTypeEnum, calibration.springStiffness_);
  success &= getCalibrationFrictionEstimation(calibrationTypeEnum, calibration.frictionEstimation_);
  return success;
}

bool Anydrive::getJointPositionLimitsSdk(common::Limits& limits) const
{
  limits = getConfiguration().getJointPositionLimitsSdk();
  return true;
}

bool Anydrive::setJointPositionLimitsSdk(const common::Limits& limits)
{
  getConfiguration().setJointPositionLimitsSdk(limits);
  return true;
}

Statusword Anydrive::getStatusword() const
{
  return statusword_;
}

void Anydrive::stageDisable()
{
  Command command;
  command.setModeEnum(mode::ModeEnum::Disable);
  stageCommand(command);
}

void Anydrive::stageFreeze()
{
  Command command;
  command.setModeEnum(mode::ModeEnum::Freeze);
  stageCommand(command);
}

void Anydrive::stageZeroJointTorque()
{
  Command command;
  command.setModeEnum(mode::ModeEnum::JointTorque);
  stageCommand(command);
}

void Anydrive::stageCommand(const Command& command)
{
  std::lock_guard<std::recursive_mutex> lock(stagedCommandMutex_);
  stagedCommand_ = command;
  commandIsStaged_ = true;
}

bool Anydrive::commandIsStaged() const
{
  return commandIsStaged_;
}

bool Anydrive::waitForMode(const mode::ModeEnum& mode, double timeout, double checkingFrequency) const
{
  const double timeStep = 1.0/checkingFrequency;
  double timeSlept = 0.0;
  while (true)
  {
    if (timeSlept > timeout)
      return false;
    if (statusword_.getModeEnum() == mode)
      return true;
    thread_sleep(timeStep);
    timeSlept += timeStep;
  }
}

ReadingExtended Anydrive::getReading() const
{
  std::lock_guard<std::recursive_mutex> lock(readingMutex_);
  return reading_;
}

void Anydrive::getReading(ReadingExtended& reading) const
{
  std::lock_guard<std::recursive_mutex> lock(readingMutex_);
  reading = reading_;
}

void Anydrive::startLog(const std::string& name)
{
  logger_.startLog(name);
}

void Anydrive::stopLog()
{
  logger_.stopLog();
}

Log<ReadingExtended> Anydrive::getLog(const std::string& name) const
{
  return logger_.getLog(name);
}

void Anydrive::clearLogs()
{
  logger_.clearLogs();
}

void Anydrive::printInfo(const std::string& prefix) const
{
  std::cout << prefix << getName() << std::endl;
}

void Anydrive::setStatusword(Statusword& statusword)
{
  // If the stamp has not changed, we assume it is again the same statusword.
  if (statusword.getStamp() == statusword_.getStamp())
    return;

  // Check if statusword contains new data.
  if (statusword_.isEmpty() ||
      statusword.getData() != statusword_.getData())
  {
    ANYDRIVE_NAMED_DEBUG("Received new statusword (" << statusword << ").");
    std::vector<std::string> infos;
    std::vector<std::string> warnings;
    std::vector<std::string> errors;
    std::vector<std::string> fatals;
    statusword.getMessagesDiff(statusword_, infos, warnings, errors, fatals);
    for (const std::string& info : infos)
      ANYDRIVE_NAMED_INFO(info);
    for (const std::string& warning : warnings)
      ANYDRIVE_NAMED_WARN(warning);
    for (const std::string& error : errors)
      ANYDRIVE_LOGGED_NAMED_ERROR(error);
    for (const std::string& fatal : fatals)
      ANYDRIVE_LOGGED_NAMED_ERROR(fatal);

    if (statusword.getModeEnum() != statusword_.getModeEnum())
    {
      ANYDRIVE_NAMED_DEBUG("Changed mode to '" << mode::modeEnumToName(statusword.getModeEnum()) << "'.");
    }
  }

  // Always update statusword to set new time stamp.
  statusword_ = statusword;
}

} // anydrive
