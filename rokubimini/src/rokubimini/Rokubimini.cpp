// std
#include <chrono>

// rokubimini
#include <rokubimini/Rokubimini.hpp>

#include <message_logger/message_logger.hpp>

namespace rokubimini
{
bool Rokubimini::loadRokubiminiSetup(const setup::Rokubimini* setup)
{
  name_ = setup->name_;
  configuration_ = setup->configuration_;
  return true;
}

void Rokubimini::startupWithoutCommunication()
{
}

void Rokubimini::clearGoalStateEnum()
{
  // stateMachine_.clearGoalStateEnum();
}

void Rokubimini::errorCb()
{
  for (const auto& errorCb : errorCbs_)
  {
    errorCb.second(getName());
  }
}

void Rokubimini::errorRecoveredCb()
{
  clearGoalStateEnum();
  for (const auto& errorRecoveredCb : errorRecoveredCbs_)
  {
    errorRecoveredCb.second(getName());
  }
}

bool Rokubimini::deviceIsInErrorState()
{
  return true;
  // return getStatusword().getStateEnum() == fsm::StateEnum::Error;
}

void Rokubimini::fatalCb()
{
  for (const auto& fatalCb : fatalCbs_)
  {
    fatalCb.second(getName());
  }
}

void Rokubimini::fatalRecoveredCb()
{
  clearGoalStateEnum();
  for (const auto& fatalRecoveredCb : fatalRecoveredCbs_)
  {
    fatalRecoveredCb.second(getName());
  }
}

bool Rokubimini::deviceIsInFatalState()
{
  return true;
  // return getStatusword().getStateEnum() == fsm::StateEnum::Fatal;
}

void Rokubimini::deviceDisconnectedCb()
{
  statuswordRequested_ = false;
  clearGoalStateEnum();
  for (const auto& deviceDisconnectedCb : deviceDisconnectedCbs_)
  {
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
    if (getConfiguration().getSetReadingToNanOnDisconnect())
    {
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
  for (const auto& readingCb : readingCbs_)
  {
    readingCb.second(getName(), reading);
  }
}

void Rokubimini::deviceReconnectedCb()
{
  // setGoalStateEnum(getConfiguration().getGoalStateEnumStartup());
  for (const auto& deviceReconnectedCb : deviceReconnectedCbs_)
  {
    deviceReconnectedCb.second(getName());
  }
}

void Rokubimini::stageCommand(const Command& command)
{
  std::lock_guard<std::recursive_mutex> lock(stagedCommandMutex_);
  stagedCommand_ = command;
  commandIsStaged_ = true;
}

Reading Rokubimini::getReading() const
{
  std::lock_guard<std::recursive_mutex> lock(readingMutex_);
  return reading_;
}

void Rokubimini::getReading(Reading& reading) const
{
  std::lock_guard<std::recursive_mutex> lock(readingMutex_);
  reading = reading_;
}

void Rokubimini::setStatusword(Statusword& statusword)
{
  // If the stamp has not changed, we assume it is again the same statusword.
  if (statusword.getStamp() == statusword_.getStamp())
  {
    return;
  }

  // Check if statusword contains new data.
  if (statusword_.isEmpty() || statusword.getData() != statusword_.getData())
  {
    MELO_DEBUG_STREAM("Received new statusword (" << statusword << ").");
    std::vector<std::string> infos;
    std::vector<std::string> warnings;
    std::vector<std::string> errors;
    std::vector<std::string> fatals;
    statusword.getMessagesDiff(statusword_, infos, warnings, errors, fatals);
    for (const std::string& info : infos)
    {
      MELO_INFO_STREAM(info);
    }
    for (const std::string& warning : warnings)
    {
      MELO_WARN_STREAM(warning);
    }
    for (const std::string& error : errors)
    {
      MELO_ERROR_STREAM(error);
    }
    for (const std::string& fatal : fatals)
    {
      MELO_ERROR_STREAM(fatal);
    }
  }

  // Always update statusword to set new time stamp.
  statusword_ = statusword;
}

}  // namespace rokubimini
