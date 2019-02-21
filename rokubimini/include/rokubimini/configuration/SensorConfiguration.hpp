#pragma once

#include <cstdint>

#include <yaml_tools/YamlNode.hpp>

namespace rokubimini {
namespace configuration {

class SensorConfiguration {
 public:
  SensorConfiguration() = default;
  SensorConfiguration(const uint8_t calibrationMatrixActive, const uint8_t temperatureCompensationActive, const uint8_t imuActive,
                      const uint8_t coordinateSystemConfigurationActive, const uint8_t inertiaCompensationActive,
                      const uint8_t orientationEstimationActive);

  ~SensorConfiguration() = default;

  void fromFile(const yaml_tools::YamlNode& yamlNode);

  uint8_t getCalibrationMatrixActive() const { return calibrationMatrixActive_; }
  void setCalibrationMatrixActive(const uint8_t calibrationMatrixActive) { calibrationMatrixActive_ = calibrationMatrixActive; }

  uint8_t getTemperatureCompensationActive() const { return temperatureCompensationActive_; }
  void setTemperatureCompensationActive(const uint8_t temperatureCompensationActive) {
    temperatureCompensationActive_ = temperatureCompensationActive;
  }

  uint8_t getImuActive() const { return imuActive_; }
  void setImuActive(const uint8_t imuActive) { imuActive_ = imuActive; }

  uint8_t getCoordinateSystemConfigurationActive() const { return coordinateSystemConfigurationActive_; }
  void setCoordinateSystemConfigurationActive(const uint8_t coordinateSystemConfigurationActive) {
    coordinateSystemConfigurationActive_ = coordinateSystemConfigurationActive;
  }

  uint8_t getInertiaCompensationActive() const { return inertiaCompensationActive_; }
  void setInertiaCompensationActive(const uint8_t inertiaCompensationActive) { inertiaCompensationActive_ = inertiaCompensationActive; }

  uint8_t getOrientationEstimationActive() const { return orientationEstimationActive_; }
  void setOrientationEstimationActive(const uint8_t orientationEstimationActive) {
    orientationEstimationActive_ = orientationEstimationActive;
  }

 private:
  uint8_t calibrationMatrixActive_{0b00000001};
  uint8_t temperatureCompensationActive_{0b00000001};
  uint8_t imuActive_{0b00000001};
  uint8_t coordinateSystemConfigurationActive_{0b00000000};
  uint8_t inertiaCompensationActive_{0b00000001};
  uint8_t orientationEstimationActive_{0b00000000};
};

}  // namespace configuration
}  // namespace rokubimini