#pragma once

#include <climits>
#include <mutex>
#include <string>

#include <yaml_tools/YamlNode.hpp>

#include <rokubimini/calibration/SensorCalibration.hpp>
#include <rokubimini/configuration/SensorConfiguration.hpp>
#include <rokubimini/configuration/ForceTorqueFilter.hpp>
#include <Eigen/Core>

namespace rokubimini {
namespace configuration {

class Configuration {
 public:
  Configuration() = default;
  Configuration(const Configuration& other);
  virtual ~Configuration() = default;

  Configuration& operator=(const Configuration& other);

  void fromFile(const std::string& path);

  void setSetReadingToNanOnDisconnect(const bool setReadingToNanOnDisconnect);
  bool getSetReadingToNanOnDisconnect() const;

  void setMaxCommandAge(const double maxCommandAge);
  double getMaxCommandAge() const;

  void setAutoStageLastCommand(const bool keepSendingLastCommand);
  bool getAutoStageLastCommand() const;

  void setForceTorqueFilter(const ForceTorqueFilter& forceTorqueFilter);
  const ForceTorqueFilter& getForceTorqueFilter() const;

  void setForceTorqueOffset(const Eigen::Matrix<double, 6, 1>& forceTorqueOffset);
  const Eigen::Matrix<double, 6, 1>& getForceTorqueOffset() const;

  void setUseCustomCalibration(const bool useCustomCalibration);
  bool getUseCustomCalibration() const;

  void setSensorConfiguration(const SensorConfiguration& sensorConfiguration);
  const SensorConfiguration& getSensorConfiguration() const;

  void setSensorCalibration(const calibration::SensorCalibration& sensorConfiguration);
  const calibration::SensorCalibration& getSensorCalibration() const;

  void setImuAccelerationFilter(const unsigned int imuAccelerationFilter);
  unsigned int getImuAccelerationFilter() const;
  void setImuAngularRateFilter(const unsigned int imuAngularRateFilter);
  unsigned int getImuAngularRateFilter() const;

  void setImuAccelerationRange(const uint8_t imuAccelerationRange);
  uint8_t getImuAccelerationRange() const;
  void setImuAngularRateRange(const uint8_t imuAngularRateRange);
  uint8_t getImuAngularRateRange() const;

  void printConfiguration() const;

 protected:
  mutable std::recursive_mutex mutex_;
  // No idea what to put here
  double maxCommandAge_{std::numeric_limits<double>::infinity()};
  bool autoStageLastCommand_{true};
  bool setReadingToNanOnDisconnect_{true};

  ForceTorqueFilter forceTorqueFilter_;
  SensorConfiguration sensorConfiguration_;
  bool useCustomCalibration_{false};
  calibration::SensorCalibration sensorCalibration_;
  unsigned int imuAccelerationFilter_{1};
  unsigned int imuAngularRateFilter_{3};
  unsigned int imuAccelerationRange_{1};
  unsigned int imuAngularRateRange_{1};
  Eigen::Matrix<double, 6, 1> forceTorqueOffset_{Eigen::Matrix<double, 6, 1>::Zero()};

};

}  // namespace configuration

}  // namespace rokubimini