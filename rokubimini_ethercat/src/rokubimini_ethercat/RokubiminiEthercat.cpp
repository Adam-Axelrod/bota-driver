#include <rokubimini_ethercat/RokubiminiEthercat.hpp>

namespace rokubimini {
namespace ethercat {

void RokubiminiEthercat::updateProcessReading() {
  // Get reading.
  {
    std::lock_guard<std::recursive_mutex> lock(readingMutex_);
    slave_->getReading(reading_);

    // Update statusword.
    auto statusword(reading_.getState().getStatusword());
    setStatusword(statusword);
    statuswordRequested_ = false;

    // Check joint position SDK limits.
    if (getActiveStateEnum() == fsm::StateEnum::ControlOp) {
      if (wasWithinJointPositionLimitsSdk_) {
        if (!isWithinJointPositionLimitsSdk()) {
          wasWithinJointPositionLimitsSdk_ = false;
          ANYDRIVE_LOGGED_NAMED_ERROR("Joint position exceeded SDK limits.");
          errorCb();
        }
      }
      else {
        if (isWithinJointPositionLimitsSdk()) {
          wasWithinJointPositionLimitsSdk_ = true;
          ANYDRIVE_NAMED_INFO("Joint position is again within SDK limits.");
          //        errorRecoveredCb(); // TODO enable?
        }
      }
    }

    // Log if activated.
    if (logger_.logIsActive()) {
      logger_.addDataToLog(reading_);
    }

    // External reading callbacks.
    for (const auto& readingCb : readingCbs_) {
      readingCb.second(getName(), reading_);
    }
  }

  if (deviceIsMissing()) {
    Statusword statusword;
    statusword.setStateEnum(fsm::StateEnum::DeviceMissing);
    setStatusword(statusword);
  }
  else {
    if (statusword_.isEmpty()) {
      requestAndSetStatusword();
    }
    if (statusword_.isEmpty()) {
      return;
    }
  }

  // const fsm::StateEnum activeState = statusword_.getStateEnum();
  // if (activeState == fsm::StateEnum::NA) {
  //   MELO_WARN_STREAM("The FSM state is not available.");
  //   return;
  // }
  // stateMachine_.updateActiveState(activeState);
}

void RokubiminiEthercat::updateSendStagedCommand()
{
  if (!commandIsStaged_) {
    return;
  }

  // Lock the staged command for the entire duration of this function, so that a potential
  // external stage command always overwrites the auto-staged command.
  std::lock_guard<std::recursive_mutex> lock(stagedCommandMutex_);

  // Check the age of the command.
  const double commandAge = stagedCommand_.getStamp().getElapsedTime().toSeconds();
  const double maxCommandAge = getConfiguration().getMaxCommandAge();
  if (commandAge > maxCommandAge) {
    MELO_ERROR_STREAM("Command is older than max age (" << commandAge << " s > " << maxCommandAge << " s).");
    return;
  }

  // Send the command.
  slave_->setCommand(stagedCommand_);
  commandIsStaged_ = false;

  // Auto-stage the last command if configured to do so.
  if (getConfiguration().getAutoStageLastCommand()) {
    Command nextCommand = stagedCommand_;
    nextCommand.setStamp(any_measurements::Time::NowWallClock());
    stageCommand(nextCommand);
  }
}

bool RokubiminiEthercat::deviceIsMissing() const{
  return slave_->deviceIsMissing();
}

bool RokubiminiEthercat::sendSdoReadGeneric(const std::string& indexString, const std::string& subindexString, const std::string& valueTypeString, std::string& valueString){
  return slave_->sendSdoReadGeneric(indexString, subindexString, valueTypeString, valueString);
}

bool RokubiminiEthercat::sendSdoWriteGeneric(const std::string& indexString, const std::string& subindexString, const std::string& valueTypeString, const std::string& valueString){
  return slave_->sendSdoWriteGeneric(indexString, subindexString, valueTypeString, valueString);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, int8_t& value) {
  return slave_->sendSdoReadInt8(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, int16_t& value) {
  return slave_->sendSdoReadInt16(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, int32_t& value) {
  return slave_->sendSdoReadInt32(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, int64_t& value) {
  return slave_->sendSdoReadInt64(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, uint8_t& value) {
  return slave_->sendSdoReadUInt8(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, uint16_t& value) {
  return slave_->sendSdoReadUInt16(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, uint32_t& value) {
  return slave_->sendSdoReadUInt32(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, uint64_t& value) {
  return slave_->sendSdoReadUInt64(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, float& value) {
  return slave_->sendSdoReadFloat(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, double& value) {
  return slave_->sendSdoReadDouble(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const int8_t value) {
  return slave_->sendSdoWriteInt8(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const int16_t value) {
  return slave_->sendSdoWriteInt16(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const int32_t value) {
  return slave_->sendSdoWriteInt32(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const int64_t value) {
  return slave_->sendSdoWriteInt64(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const uint8_t value) {
  return slave_->sendSdoWriteUInt8(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const uint16_t value) {
  return slave_->sendSdoWriteUInt16(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const uint32_t value) {
  return slave_->sendSdoWriteUInt32(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const uint64_t value) {
  return slave_->sendSdoWriteUInt64(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const float value) {
  return slave_->sendSdoWriteFloat(index, subindex, completeAccess, value);
}

template <>
bool AnydriveEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const double value) {
  return slave_->sendSdoWriteDouble(index, subindex, completeAccess, value);
}


}
}