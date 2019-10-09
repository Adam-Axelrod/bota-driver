#pragma once

#include <rokubimini/Rokubimini.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>

namespace rokubimini {
namespace ethercat {

class RokubiminiEthercat : public Rokubimini {
 public:
  RokubiminiEthercat() = default;
  ~RokubiminiEthercat() override = default;

  void startupWithCommunication() override;
  void updateProcessReading() override;
  void updateSendStagedCommand() override;
  bool deviceIsMissing() const override;
  void shutdownWithCommunication() override;

  void setSlavePointer(const RokubiminiEthercatSlavePtr& slavePtr) { slavePtr_ = slavePtr; }

  void setState(const uint16_t state) {
    slavePtr_->setState(state);
  }
  
  bool waitForState(const uint16_t state) {
    return slavePtr_->waitForState(state);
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

  template <typename Value>
  bool sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, Value& value);

  bool sendSdoReadGeneric(const std::string& indexString, const std::string& subindexString, const std::string& valueTypeString,
                          std::string& valueString);

  template <typename Value>
  bool sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const Value value);

  bool sendSdoWriteGeneric(const std::string& indexString, const std::string& subindexString, const std::string& valueTypeString,
                           const std::string& valueString);

 protected:
  RokubiminiEthercatSlavePtr slavePtr_{nullptr};
};

template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, int8_t& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, int16_t& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, int32_t& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, int64_t& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, uint8_t& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, uint16_t& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, uint32_t& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, uint64_t& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, float& value);
template <>
bool RokubiminiEthercat::sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, double& value);

template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const int8_t value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const int16_t value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const int32_t value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const int64_t value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const uint8_t value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const uint16_t value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const uint32_t value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const uint64_t value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const float value);
template <>
bool RokubiminiEthercat::sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const double value);

}  // namespace ethercat
}  // namespace rokubimini