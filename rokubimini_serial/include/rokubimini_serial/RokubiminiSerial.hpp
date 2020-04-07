#pragma once

#include <rokubimini/Rokubimini.hpp>
#include <rokubimini_serial/RokubiminiSerialImpl.hpp>

namespace rokubimini {
namespace serial {

class RokubiminiSerial : public Rokubimini {
 public:
  RokubiminiSerial() = default;
  ~RokubiminiSerial() override = default;

  void startupWithCommunication() override;
  void updateProcessReading() override;
  void updateSendStagedCommand() override;
  bool deviceIsMissing() const override;
  void shutdownWithCommunication() override;

  void setImplPointer(const RokubiminiSerialImplPtr & implPtr) { implPtr_ = implPtr; }

  void setState(const uint16_t state) {
    implPtr_->setState(state);
  }
  
  bool waitForState(const uint16_t state) {
    return implPtr_->waitForState(state);
  }
  // Missing: Methods for calling SDO
  bool getSerialNumber(unsigned int & samplingRate);
  bool getForceTorqueSamplingRate(int& samplingRate) override;
  bool setForceTorqueFilter(const configuration::ForceTorqueFilter& filter) override;
  bool setAccelerationFilter(const unsigned int filter) override;
  bool setAngularRateFilter(const unsigned int filter) override;
  bool setAccelerationRange(const unsigned int range) override;
  bool setAngularRateRange(const unsigned int range) override;
  bool setForceTorqueOffset(const Eigen::Matrix<double, 6, 1>& forceTorqueOffset) override;
  bool setSensorConfiguration(const configuration::SensorConfiguration& sensorConfiguration) override;
  bool setSensorCalibration(const calibration::SensorCalibration& sensorCalibration) override;

 protected:
  RokubiminiSerialImplPtr implPtr_{nullptr};
};

}  // namespace serial
}  // namespace rokubimini