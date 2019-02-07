// std
#include <chrono>

// rokubimini
#include "rokubimini/Rokubimini.hpp"


namespace rokubimini {


bool Rokubimini::loadSetup(const setup::Rokubimini* setup)
{
  name_ = setup->name_;
  // configuration_ = setup->configuration_;
  return true;
}

void Rokubimini::startupWithoutCommunication() {
  // ANYDRIVE_NAMED_DEBUG("Starting up ANYdrive without communication ...");

  // const fsm::StateEnum goalStateEnumStartup = getConfiguration().getGoalStateEnumStartup();
  // if (goalStateEnumStartup == fsm::StateEnum::NA)
  //   ANYDRIVE_NAMED_DEBUG("No startup goal state has been set.")
  // else
  //   stateMachine_.setGoalStateEnum(goalStateEnumStartup);
  // if (getConfiguration().getAutoStageLastCommand())
  //   stageFreeze();
}

void Rokubimini::shutdownWithCommunication() {
  // ANYDRIVE_NAMED_DEBUG("Preparing to shut down ANYdrive ...");
  // fsm::StateEnum goalStateEnumShutdown = getConfiguration().getGoalStateEnumShutdown();
  // if (deviceIsMissing())
  // {
  //   ANYDRIVE_NAMED_WARN("Device is missing, cannot transition to shutdown state '" <<
  //       fsm::stateEnumToName(goalStateEnumShutdown) << "'.");
  // }
  // else if (getActiveStateEnum() == fsm::StateEnum::Error ||
  //          getActiveStateEnum() == fsm::StateEnum::Fatal)
  // {
  //   // Nothing should be done.
  //   return;
  // }
  // else
  // {
  //   // Special case if the drive is in ControlOp.
  //   if (getActiveStateEnum() == fsm::StateEnum::ControlOp)
  //   {
  //     stageFreeze();

  //     // The drive should not remain in ControlOp.
  //     if (goalStateEnumShutdown == fsm::StateEnum::NA)
  //     {
  //       goalStateEnumShutdown = fsm::StateEnum::MotorOp;
  //     }
  //   }

  //   // Reach the shutdown goal state if it is set.
  //   if (goalStateEnumShutdown == fsm::StateEnum::NA)
  //   {
  //     ANYDRIVE_NAMED_DEBUG("No shutdown goal state has been set.");
  //   }
  //   else
  //   {
  //     if (setGoalStateEnum(goalStateEnumShutdown, true))
  //       ANYDRIVE_NAMED_DEBUG("Shutdown goal state has been reached.")
  //     else
  //       ANYDRIVE_LOGGED_NAMED_ERROR("Shutdown goal state has not been reached within timeout.")
  //   }
  // }
}

void Rokubimini::shutdownWithoutCommunication()
{
  MELO_INFO_STREAM("Shutting down ANYdrive ...");
//  communicationInterface_->shutdown();
}

// fsm::StateEnum Rokubimini::getActiveStateEnum() const
// {
//   return stateMachine_.getActiveStateEnum();
// }

// fsm::StateEnum Rokubimini::getGoalStateEnum() const
// {
//   return stateMachine_.getGoalStateEnum();
// }

// bool Rokubimini::goalStateHasBeenReached() const
// {
//   return stateMachine_.goalStateHasBeenReached();
// }

// bool Rokubimini::setGoalStateEnum(
//     const fsm::StateEnum goalStateEnum,
//     const bool reachState,
//     const double timeout,
//     const double checkingFrequency)
// {
//   stateMachine_.setGoalStateEnum(goalStateEnum);

//   if (!reachState)
//     return true;

//   const double timeStep = 1.0/checkingFrequency;
//   double timeSlept = 0.0;
//   while (true)
//   {
//     if (timeSlept > timeout)
//       return false;
//     if (goalStateHasBeenReached())
//       return true;
//     thread_sleep(timeStep);
//     timeSlept += timeStep;
//   }
// }

void Rokubimini::clearGoalStateEnum() {
  // stateMachine_.clearGoalStateEnum();
}

void Rokubimini::errorCb() {
  for (const auto& errorCb : errorCbs_) {
    errorCb.second(getName());
  }
}

void Rokubimini::errorRecoveredCb() {
  clearGoalStateEnum();
  for (const auto& errorRecoveredCb : errorRecoveredCbs_) {
    errorRecoveredCb.second(getName());
  }
}

bool Rokubimini::deviceIsInErrorState() {
  return true;
  // return getStatusword().getStateEnum() == fsm::StateEnum::Error;
}

void Rokubimini::fatalCb()
{
  for (const auto& fatalCb : fatalCbs_) {
    fatalCb.second(getName());
  }
}

void Rokubimini::fatalRecoveredCb() {
  clearGoalStateEnum();
  for (const auto& fatalRecoveredCb : fatalRecoveredCbs_) {
    fatalRecoveredCb.second(getName());
  }
}

bool Rokubimini::deviceIsInFatalState() {
  return true;
  // return getStatusword().getStateEnum() == fsm::StateEnum::Fatal;
}

void Rokubimini::deviceDisconnectedCb() {
  statuswordRequested_ = false;
  clearGoalStateEnum();
  for (const auto& deviceDisconnectedCb : deviceDisconnectedCbs_) {
    deviceDisconnectedCb.second(getName());
  }

  // Set statusword and reading accordingly.
//  statusword_.resetData();
  Reading reading;
  const auto& stamp = any_measurements::Time::NowWallClock();
  {
    std::lock_guard<std::recursive_mutex> lock(readingMutex_);
    reading_.getWrench().time_ = stamp;
    reading_.getImu().time_ = stamp;
    reading_.setStatusword(statusword_);
    if (getConfiguration().getSetReadingToNanOnDisconnect()) {
      reading_.getWrench().wrench_.getForce().x() = nan_;
      reading_.getWrench().wrench_.getForce().y() = nan_;
      reading_.getWrench().wrench_.getForce().z() = nan_;
      reading_.getWrench().wrench_.getTorque().x() = nan_;
      reading_.getWrench().wrench_.getTorque().y() = nan_;
      reading_.getWrench().wrench_.getTorque().z() = nan_;

      reading_.getImu().angularVelocity_.x() = nan_;
      reading_.getImu().angularVelocity_.y() = nan_;
      reading_.getImu().angularVelocity_.z() = nan_;
      reading_.getImu().linearAcceleration_.x() = nan_;
      reading_.getImu().linearAcceleration_.y() = nan_;
      reading_.getImu().linearAcceleration_.z() = nan_; 

    }
    reading = reading_;
  }

  // External reading callbacks.
  for (const auto& readingCb : readingCbs_) {
    readingCb.second(getName(), reading);
  }
}

void Rokubimini::deviceReconnectedCb()
{
  // setGoalStateEnum(getConfiguration().getGoalStateEnumStartup());
  for (const auto& deviceReconnectedCb : deviceReconnectedCbs_) {
    deviceReconnectedCb.second(getName());
  }
}


// bool Rokubimini::getDriveInfo(DriveInfo& driveInfo) const
// {
//   if (getActiveStateEnum() != fsm::StateEnum::Configure)
//   {
//     ANYDRIVE_LOGGED_NAMED_ERROR("Device needs to be in configure state to get the drive info.");
//     return false;
//   }

//   bool success = true;
//   success &= getDriveInfoSerialNumber(driveInfo.getSerialNumber());
//   success &= getDriveInfoName(driveInfo.getName());
//   success &= getDriveInfoId(driveInfo.getId());
//   success &= getDriveInfoBootloaderVersion(driveInfo.getBootloaderVersion());
//   success &= getDriveInfoFirmwareVersion(driveInfo.getFirmwareVersion());
//   return success;
// }

// bool Rokubimini::getCalibration(
//     const calibration::CalibrationTypeEnum calibrationTypeEnum,
//     calibration::parameter::Calibration& calibration) const
// {
//   if (getActiveStateEnum() != fsm::StateEnum::Calibrate)
//   {
//     ANYDRIVE_LOGGED_NAMED_ERROR("Device needs to be in calibrate state to get calibration values.");
//     return false;
//   }

//   bool success = true;
//   success &= getCalibrationMotorEncoderOffset(calibrationTypeEnum, calibration.motorEncoderOffset_);
//   success &= getCalibrationMotorEncoderParameters(calibrationTypeEnum, calibration.motorEncoderParameters_);
//   success &= getCalibrationGearJointEncoderOffset(calibrationTypeEnum, calibration.gearJointEncoderOffset_);
//   success &= getCalibrationGearAndJointEncoderHoming(calibrationTypeEnum, calibration.gearAndJointEncoderHoming_);
//   success &= getCalibrationImuGyroscopeDcBias(calibrationTypeEnum, calibration.imuGyroscopeDcBias_);
//   success &= getCalibrationSpringStiffness(calibrationTypeEnum, calibration.springStiffness_);
//   success &= getCalibrationFrictionEstimation(calibrationTypeEnum, calibration.frictionEstimation_);
//   return success;
// }

// void Rokubimini::stageCommand(const Command& command) {
//   std::lock_guard<std::recursive_mutex> lock(stagedCommandMutex_);
//   stagedCommand_ = command;
//   commandIsStaged_ = true;
// }

// bool Rokubimini::commandIsStaged() const
// {
//   return commandIsStaged_;
// }

void Rokubimini::stageCommand(const Command& command) {
  std::lock_guard<std::recursive_mutex> lock(stagedCommandMutex_);
  stagedCommand_ = command;
  commandIsStaged_ = true;
}

Reading Rokubimini::getReading() const {
  std::lock_guard<std::recursive_mutex> lock(readingMutex_);
  return reading_;
}

void Rokubimini::getReading(Reading& reading) const {
  std::lock_guard<std::recursive_mutex> lock(readingMutex_);
  reading = reading_;
}


// void Rokubimini::printInfo(const std::string& prefix) const {
//   MELO_INFO_STREAM(prefix << getName());
// }

void Rokubimini::setStatusword(Statusword& statusword)
{
  // If the stamp has not changed, we assume it is again the same statusword.
  if (statusword.getStamp() == statusword_.getStamp())
    return;

  // Check if statusword contains new data.
  if (statusword_.isEmpty() ||
      statusword.getData() != statusword_.getData())
  {
    MELO_INFO_STREAM("Received new statusword (" << statusword << ").");
    std::vector<std::string> infos;
    std::vector<std::string> warnings;
    std::vector<std::string> errors;
    std::vector<std::string> fatals;
    statusword.getMessagesDiff(statusword_, infos, warnings, errors, fatals);
    for (const std::string& info : infos) {
      MELO_INFO_STREAM(info);
    }
    for (const std::string& warning : warnings) {
      MELO_WARN_STREAM(warning);
    }
    for (const std::string& error : errors) {
      MELO_ERROR_STREAM(error);
    }
    for (const std::string& fatal : fatals) {
      MELO_ERROR_STREAM(fatal);
    }
  }

  // Always update statusword to set new time stamp.
  statusword_ = statusword;
}

} // rokubimini
