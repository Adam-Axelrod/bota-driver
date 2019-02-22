#pragma once


#include <Eigen/Core>
#include <yaml_tools/YamlNode.hpp>

namespace rokubimini {
namespace calibration {

class SensorCalibration {
public:
  SensorCalibration() = default;
  ~SensorCalibration() = default;

  void fromFile(const yaml_tools::YamlNode& yamlNode);

  const uint32_t getPassPhrase() const { return passphrase_; }
  void setPassPhrase(const uint32_t passphrase) { passphrase_  = passphrase; }

  const Eigen::Matrix<double, 6, 6>& getCalibrationMatrix() const { return calibrationMatrix_; }
  Eigen::Matrix<double, 6, 6>& getCalibrationMatrix() { return calibrationMatrix_; }
  void setCalibrationMatrix(const Eigen::Matrix<double, 6, 6>& calibrationMatrix) { calibrationMatrix_ = calibrationMatrix; }

private:
  uint32_t passphrase_{0x87654321};
  Eigen::Matrix<double, 6, 6> calibrationMatrix_{Eigen::Matrix<double, 6, 6>::Zero()};
  double calibrationTemperature_{0.0};
  Eigen::Matrix<double, 6, 1> calibrationOffset_{Eigen::Matrix<double, 6, 1>::Zero()};
  uint8_t adcRange_{0};
  Eigen::Matrix<double, 2, 1> thermistorCalibration_{Eigen::Matrix<double, 2, 1>::Zero()};
  Eigen::Matrix<double, 6, 1> temperatureGain_{Eigen::Matrix<double, 6, 1>::Zero()};
  Eigen::Matrix<double, 6, 1> accelerationOffset_{Eigen::Matrix<double, 6, 1>::Zero()};
  Eigen::Matrix<double, 6, 1> angularRateOffset_{Eigen::Matrix<double, 6, 1>::Zero()};
  Eigen::Matrix<double, 10, 1> inertia_{Eigen::Matrix<double, 10, 1>::Zero()};
  uint32_t calibrationDate_{0};
  uint8_t serialNumber_{0};
  uint8_t firmwareVersion_{0};
};


}
}