#include <rokubimini_ethercat/RokubiminiEthercat.hpp>

namespace rokubimini {
namespace ethercat {

void RokubiminiEthercat::updateProcessReading() {
  // Get reading.
  {
    std::lock_guard<std::recursive_mutex> lock(readingMutex_);
    communicationInterface_->getReading(reading_);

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

void AnydriveEthercat::updateSendStagedCommand()
{
  if (!commandIsStaged_)
    return;

  // Lock the staged command for the entire duration of this function, so that a potential
  // external stage command always overwrites the auto-staged command.
  std::lock_guard<std::recursive_mutex> lock(stagedCommandMutex_);

  // Check the age of the command.
  const double commandAge = stagedCommand_.getStamp().getElapsedTime().toSeconds();
  const double maxCommandAge = getConfiguration().getMaxCommandAge();
  if (commandAge > maxCommandAge)
  {
    ANYDRIVE_ERROR("Command is older than max age (" << commandAge << " s > " << maxCommandAge << " s).");
    return;
  }

  // Send the command.
  communicationInterface_->setCommand(stagedCommand_);
  commandIsStaged_ = false;

  // Auto-stage the last command if configured to do so.
  if (getConfiguration().getAutoStageLastCommand())
  {
    Command nextCommand = stagedCommand_;
    nextCommand.setStamp(any_measurements::Time::NowWallClock());
    stageCommand(nextCommand);
  }
}



}
}