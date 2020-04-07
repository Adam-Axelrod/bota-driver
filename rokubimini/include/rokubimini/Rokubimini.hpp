#pragma once

#include <atomic>
#include <functional>
#include <mutex>
#include <string>

#include <rokubimini/Command.hpp>
#include <rokubimini/Reading.hpp>
#include <rokubimini/Statusword.hpp>
#include <rokubimini/configuration/Configuration.hpp>
#include <rokubimini/configuration/SensorConfiguration.hpp>
#include <rokubimini/configuration/ForceTorqueFilter.hpp>
#include <rokubimini/setup/Rokubimini.hpp>

namespace rokubimini {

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
  virtual ~Rokubimini() = default;

  std::string getName() const { return name_; }
  configuration::Configuration& getConfiguration() { return configuration_; }
  const configuration::Configuration& getConfiguration() const { return configuration_; }

  bool loadRokubiminiSetup(const setup::Rokubimini* setup);
  void addReadingCb(const ReadingCb& readingCb, const int priority = 0) { readingCbs_.insert({priority, readingCb}); }
  void addErrorCb(const ErrorCb& errorCb, const int priority = 0) { errorCbs_.insert({priority, errorCb}); }
  void addErrorRecoveredCb(const ErrorRecoveredCb& errorRecoveredCb, const int priority = 0) {
    errorRecoveredCbs_.insert({priority, errorRecoveredCb});
  }
  void addFatalCb(const FatalCb& fatalCb, const int priority = 0) { fatalCbs_.insert({priority, fatalCb}); }
  void addFatalRecoveredCb(const FatalRecoveredCb& fatalRecoveredCb, const int priority = 0) {
    fatalRecoveredCbs_.insert({priority, fatalRecoveredCb});
  }
  void addDeviceDisconnectedCb(const DeviceDisconnectedCb& deviceDisconnectedCb, const int priority = 0) {
    deviceDisconnectedCbs_.insert({priority, deviceDisconnectedCb});
  }
  void addDeviceReconnectedCb(const DeviceReconnectedCb& deviceReconnectedCb, const int priority = 0) {
    deviceReconnectedCbs_.insert({priority, deviceReconnectedCb});
  }
  void startupWithoutCommunication();
  virtual void startupWithCommunication() = 0;
  virtual void updateProcessReading() = 0;
  virtual void updateSendStagedCommand() = 0;
  virtual void shutdownWithCommunication() = 0;
  virtual void shutdownWithoutCommunication(){/* do nothing */};

  void clearGoalStateEnum();

  void errorCb();
  void errorRecoveredCb();
  bool deviceIsInErrorState();
  void fatalCb();
  void fatalRecoveredCb();
  bool deviceIsInFatalState();
  void deviceDisconnectedCb();
  void deviceReconnectedCb();
  virtual bool deviceIsMissing() const = 0;
  Statusword getStatusword() const { return statusword_; }

  virtual bool getSerialNumber(unsigned int & serialNumber) = 0;
  virtual bool getForceTorqueSamplingRate(int& samplingRate) = 0;
  virtual bool setForceTorqueFilter(const configuration::ForceTorqueFilter& filter) = 0;
  virtual bool setAccelerationFilter(const unsigned int filter) = 0;
  virtual bool setAngularRateFilter(const unsigned int filter) = 0;
  virtual bool setAccelerationRange(const unsigned int range) = 0;
  virtual bool setAngularRateRange(const unsigned int range) = 0;
  virtual bool setForceTorqueOffset(const Eigen::Matrix<double, 6, 1>& forceTorqueOffset) = 0;
  virtual bool setSensorConfiguration(const configuration::SensorConfiguration& sensorConfiguration) = 0;
  virtual bool setSensorCalibration(const calibration::SensorCalibration& sensorCalibration) = 0;

  void stageCommand(const Command& command);
  bool commandIsStaged() const { return commandIsStaged_; }

  Reading getReading() const;
  void getReading(Reading& reading) const;

  // Missing: Methods for logging

 protected:
  // Check if needed
  void setStatusword(Statusword& statusword);

  //! NaN abbreviation for convenience.
  static constexpr double nan_ = std::numeric_limits<double>::quiet_NaN();

  std::string name_;
  //! Configuration of the device.
  configuration::Configuration configuration_;

  //! Current statusword.
  Statusword statusword_;
  //! Remember if a statusword has been actively requested.
  std::atomic<bool> statuswordRequested_{false};

  mutable std::recursive_mutex readingMutex_;
  Reading reading_;

  mutable std::recursive_mutex stagedCommandMutex_;
  Command stagedCommand_;
  std::atomic<bool> commandIsStaged_{false};

  std::multimap<int, ReadingCb, std::greater<int>> readingCbs_;
  std::multimap<int, ErrorCb, std::greater<int>> errorCbs_;
  std::multimap<int, ErrorRecoveredCb, std::greater<int>> errorRecoveredCbs_;
  std::multimap<int, FatalCb, std::greater<int>> fatalCbs_;
  std::multimap<int, FatalRecoveredCb, std::greater<int>> fatalRecoveredCbs_;
  std::multimap<int, DeviceDisconnectedCb, std::greater<int>> deviceDisconnectedCbs_;
  std::multimap<int, DeviceReconnectedCb, std::greater<int>> deviceReconnectedCbs_;
};

}  // namespace rokubimini