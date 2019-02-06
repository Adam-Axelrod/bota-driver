#pragma once

#include <functional>
#include <string>

#include <rokubimini/Reading.hpp>

namespace rokubimini{

class Rokubimini {
public:
  using ReadingCb = std::function<void(const std::string&, const Reading&)>;
  using ErrorCb = std::function<void(const std::string&)>;
  using ErrorRecoveredCb = std::function<void(const std::string&)>;
  using FatalCb = std::function<void(const std::string&)>;
  using FatalRecoveredCb = std::function<void(const std::string&)>;
  using DeviceDisconnectedCb = std::function<void(const std::string&)>;
  using DeviceReconnectedCb = std::function<void(const std::string&)>;

  // Anonymous callbacks do not include the name of the device.
  using AnonymousReadingCb = std::function<void(const Reading&)>;
  using AnonymousErrorCb = std::function<void(void)>;

  Rokubimini() = default;
  virtual Rokubimini() = default;

  bool loadSetup(const setup::Rokubimini* setup);
  void addReadingCb(const ReadingCb& readingCb, const int priority = 0);
  void addErrorCb(const ErrorCb& errorCb, const int priority = 0);
  void addErrorRecoveredCb(const ErrorRecoveredCb& errorRecoveredCb, const int priority = 0);
  void addFatalCb(const FatalCb& fatalCb, const int priority = 0);
  void addFatalRecoveredCb(const FatalRecoveredCb& fatalRecoveredCb, const int priority = 0);
  void addDeviceDisconnectedCb(const DeviceDisconnectedCb& deviceDisconnectedCb, const int priority = 0);
  void addDeviceReconnectedCb(const DeviceReconnectedCb& deviceReconnectedCb, const int priority = 0);
  void startupWithoutCommunication();
  virtual void startupWithCommunication() = 0;
  virtual void updateProcessReading() = 0;
  virtual void updateSendStagedCommand() = 0;
  virtual void shutdownWithCommunication() = 0;
  virtual void shutdownWithoutCommunication() = 0;

  // fsm::StateEnum getActiveStateEnum() const;
  // fsm::StateEnum getGoalStateEnum() const;
  // bool goalStateHasBeenReached() const;
  // bool setGoalStateEnum(
  //     const fsm::StateEnum goalStateEnum,
  //     const bool reachState = false,
  //     const double timeout = 5.0,
  //     const double checkingFrequency = 100.0);
  // void clearGoalStateEnum();

  void errorCb();
  void errorRecoveredCb();
  bool deviceIsInErrorState();
  void fatalCb();
  void fatalRecoveredCb();
  bool deviceIsInFatalState();
  void deviceDisconnectedCb();
  void deviceReconnectedCb();
  virtual bool deviceIsMissing() const = 0;

  // Missing: Methods for calling SDO

  Reading getReading() const;
  void getReading(Reading& reading) const;

  // Missing: Methods for logging



protected:
  // Check if needed
  virtual void requestAndSetStatusword() = 0;

  std::string name_;
  mutable std::recursive_mutex readingMutex_;
  Reading reading_;

  // Not sure if needed
  // mutable std::recursive_mutex stagedCommandMutex_;
  // Command stagedCommand_;
  // std::atomic<bool> commandIsStaged_;

  std::multimap<int, ReadingCb, std::greater<int>> readingCbs_;
  std::multimap<int, ErrorCb, std::greater<int>> errorCbs_;
  std::multimap<int, ErrorRecoveredCb, std::greater<int>> errorRecoveredCbs_;
  std::multimap<int, FatalCb, std::greater<int>> fatalCbs_;
  std::multimap<int, FatalRecoveredCb, std::greater<int>> fatalRecoveredCbs_;
  std::multimap<int, DeviceDisconnectedCb, std::greater<int>> deviceDisconnectedCbs_;
  std::multimap<int, DeviceReconnectedCb, std::greater<int>> deviceReconnectedCbs_;

};


}