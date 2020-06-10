
#include <rokubimini_ethercat/ObjectDictionary.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>
#include <rokubimini_ethercat/TxPdoA.hpp>
#include <rokubimini_ethercat/TxPdoB.hpp>
#include <rokubimini_ethercat/TxPdoC.hpp>
#include <rokubimini_ethercat/TxPdoZ.hpp>
#include <rokubimini_ethercat/sdo/RxSdoCalibration.hpp>

namespace rokubimini
{
namespace ethercat
{
RokubiminiEthercatSlave::RokubiminiEthercatSlave(const std::string& name, soem_interface::EthercatBusBase* bus,
                                                 const uint32_t address, const PdoTypeEnum pdoTypeEnum)
  : soem_interface::EthercatSlaveBase(bus, address)
  , name_(name)
  , pdoTypeEnum_(pdoTypeEnum)
  , currentPdoTypeEnum_(PdoTypeEnum::NA)
{
  PdoInfo pdoInfo;

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_A;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_A;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoA);
  pdoInfo.moduleId_ = 0x00119800;
  pdoInfos_.insert({ PdoTypeEnum::A, pdoInfo });

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_B;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_B;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoB);
  pdoInfo.moduleId_ = 0x00219800;
  pdoInfos_.insert({ PdoTypeEnum::B, pdoInfo });

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_C;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_C;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoC);
  pdoInfo.moduleId_ = 0x00319800;
  pdoInfos_.insert({ PdoTypeEnum::C, pdoInfo });

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_A;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_A;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoZ);
  pdoInfo.moduleId_ = 0x00419800;
  pdoInfos_.insert({ PdoTypeEnum::Z, pdoInfo });

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_A;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_A;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoZ);
  pdoInfo.moduleId_ = 0x00519800;
  pdoInfos_.insert({ PdoTypeEnum::EXTIMU, pdoInfo });
}

bool RokubiminiEthercatSlave::startup()
{
  // Configure PDO setup
  if (!configurePdo(pdoTypeEnum_))
  {
    return false;
  }

  return true;
}

void RokubiminiEthercatSlave::updateRead()
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  const auto& updateStamp = bus_->getUpdateReadStamp();

  switch (getCurrentPdoTypeEnum())
  {
    case PdoTypeEnum::A:
      TxPdoA txPdoA;
      bus_->readTxPdo(address_, txPdoA);
      {
        reading_.getWrench().time_ = updateStamp;
        reading_.getWrench().wrench_.getForce().x() = txPdoA.forceX_;
        reading_.getWrench().wrench_.getForce().y() = txPdoA.forceY_;
        reading_.getWrench().wrench_.getForce().z() = txPdoA.forceZ_;
        reading_.getWrench().wrench_.getTorque().x() = txPdoA.torqueX_;
        reading_.getWrench().wrench_.getTorque().y() = txPdoA.torqueY_;
        reading_.getWrench().wrench_.getTorque().z() = txPdoA.torqueZ_;

        reading_.getImu().time_ = updateStamp;
        reading_.getImu().angularVelocity_.x() = txPdoA.angularRateX_;
        reading_.getImu().angularVelocity_.y() = txPdoA.angularRateY_;
        reading_.getImu().angularVelocity_.z() = txPdoA.angularRateZ_;
        reading_.getImu().linearAcceleration_.x() = txPdoA.accelerationX_;
        reading_.getImu().linearAcceleration_.y() = txPdoA.accelerationY_;
        reading_.getImu().linearAcceleration_.z() = txPdoA.accelerationZ_;
        reading_.getImu().orientation_.x() = txPdoA.estimatedOrientationX_;
        reading_.getImu().orientation_.y() = txPdoA.estimatedOrientationY_;
        reading_.getImu().orientation_.z() = txPdoA.estimatedOrientationZ_;
        reading_.getImu().orientation_.w() = txPdoA.estimatedOrientationW_;

        reading_.setStatusword(Statusword(txPdoA.warningsErrorsFatals_));
        reading_.setTemperature(txPdoA.temperature_);
      }
      break;
    case PdoTypeEnum::B:
      TxPdoB txPdoB;
      bus_->readTxPdo(address_, txPdoB);
      {
        reading_.getWrench().time_ = updateStamp;
        reading_.getWrench().wrench_.getForce().x() = txPdoB.forceX_;
        reading_.getWrench().wrench_.getForce().y() = txPdoB.forceY_;
        reading_.getWrench().wrench_.getForce().z() = txPdoB.forceZ_;
        reading_.getWrench().wrench_.getTorque().x() = txPdoB.torqueX_;
        reading_.getWrench().wrench_.getTorque().y() = txPdoB.torqueY_;
        reading_.getWrench().wrench_.getTorque().z() = txPdoB.torqueZ_;

        reading_.getImu().time_ = updateStamp;
        reading_.getImu().angularVelocity_.x() = txPdoB.angularRateX_;
        reading_.getImu().angularVelocity_.y() = txPdoB.angularRateY_;
        reading_.getImu().angularVelocity_.z() = txPdoB.angularRateZ_;
        reading_.getImu().linearAcceleration_.x() = txPdoB.accelerationX_;
        reading_.getImu().linearAcceleration_.y() = txPdoB.accelerationY_;
        reading_.getImu().linearAcceleration_.z() = txPdoB.accelerationZ_;
        reading_.getImu().orientation_.x() = txPdoB.estimatedOrientationX_;
        reading_.getImu().orientation_.y() = txPdoB.estimatedOrientationY_;
        reading_.getImu().orientation_.z() = txPdoB.estimatedOrientationZ_;
        reading_.getImu().orientation_.w() = txPdoB.estimatedOrientationW_;

        reading_.setStatusword(Statusword(txPdoB.warningsErrorsFatals_));
        reading_.setTemperature(txPdoB.temperature_);
      }

      break;
    case PdoTypeEnum::C:
      TxPdoC txPdoC;
      bus_->readTxPdo(address_, txPdoC);
      {
        reading_.getWrench().time_ = updateStamp;
        reading_.getWrench().wrench_.getForce().x() = txPdoC.forceX_;
        reading_.getWrench().wrench_.getForce().y() = txPdoC.forceY_;
        reading_.getWrench().wrench_.getForce().z() = txPdoC.forceZ_;
        reading_.getWrench().wrench_.getTorque().x() = txPdoC.torqueX_;
        reading_.getWrench().wrench_.getTorque().y() = txPdoC.torqueY_;
        reading_.getWrench().wrench_.getTorque().z() = txPdoC.torqueZ_;

        reading_.getImu().time_ = updateStamp;
        reading_.getImu().angularVelocity_.x() = txPdoC.angularRateX_;
        reading_.getImu().angularVelocity_.y() = txPdoC.angularRateY_;
        reading_.getImu().angularVelocity_.z() = txPdoC.angularRateZ_;
        reading_.getImu().linearAcceleration_.x() = txPdoC.accelerationX_;
        reading_.getImu().linearAcceleration_.y() = txPdoC.accelerationY_;
        reading_.getImu().linearAcceleration_.z() = txPdoC.accelerationZ_;
        reading_.getImu().orientation_.x() = txPdoC.estimatedOrientationX_;
        reading_.getImu().orientation_.y() = txPdoC.estimatedOrientationY_;
        reading_.getImu().orientation_.z() = txPdoC.estimatedOrientationZ_;
        reading_.getImu().orientation_.w() = txPdoC.estimatedOrientationW_;

        reading_.getExternalImu().time_ = updateStamp;
        reading_.getExternalImu().angularVelocity_.x() = txPdoC.externalAngularRateX_;
        reading_.getExternalImu().angularVelocity_.y() = txPdoC.externalAngularRateY_;
        reading_.getExternalImu().angularVelocity_.z() = txPdoC.externalAngularRateZ_;
        reading_.getExternalImu().linearAcceleration_.x() = txPdoC.externalAccelerationX_;
        reading_.getExternalImu().linearAcceleration_.y() = txPdoC.externalAccelerationY_;
        reading_.getExternalImu().linearAcceleration_.z() = txPdoC.externalAccelerationZ_;
        reading_.getExternalImu().orientation_.x() = txPdoC.externalEstimatedOrientationX_;
        reading_.getExternalImu().orientation_.y() = txPdoC.externalEstimatedOrientationY_;
        reading_.getExternalImu().orientation_.z() = txPdoC.externalEstimatedOrientationZ_;
        reading_.getExternalImu().orientation_.w() = txPdoC.externalEstimatedOrientationW_;

        reading_.setStatusword(Statusword(txPdoC.warningsErrorsFatals_));
        reading_.setTemperature(txPdoC.temperature_);
      }

      break;
    case PdoTypeEnum::Z:
    /* dont use break to go to case EXTIMU as it is the same */
    case PdoTypeEnum::EXTIMU:
      TxPdoZ txPdoZ;
      bus_->readTxPdo(address_, txPdoZ);
      {
        reading_.getWrench().time_ = updateStamp;
        reading_.getWrench().wrench_.getForce().x() = txPdoZ.forceX_;
        reading_.getWrench().wrench_.getForce().y() = txPdoZ.forceY_;
        reading_.getWrench().wrench_.getForce().z() = txPdoZ.forceZ_;
        reading_.getWrench().wrench_.getTorque().x() = txPdoZ.torqueX_;
        reading_.getWrench().wrench_.getTorque().y() = txPdoZ.torqueY_;
        reading_.getWrench().wrench_.getTorque().z() = txPdoZ.torqueZ_;

        reading_.getImu().time_ = updateStamp;
        reading_.getImu().angularVelocity_.x() = txPdoZ.angularRateX_;
        reading_.getImu().angularVelocity_.y() = txPdoZ.angularRateY_;
        reading_.getImu().angularVelocity_.z() = txPdoZ.angularRateZ_;
        reading_.getImu().linearAcceleration_.x() = txPdoZ.accelerationX_;
        reading_.getImu().linearAcceleration_.y() = txPdoZ.accelerationY_;
        reading_.getImu().linearAcceleration_.z() = txPdoZ.accelerationZ_;
        reading_.getImu().orientation_.x() = txPdoZ.estimatedOrientationX_;
        reading_.getImu().orientation_.y() = txPdoZ.estimatedOrientationY_;
        reading_.getImu().orientation_.z() = txPdoZ.estimatedOrientationZ_;
        reading_.getImu().orientation_.w() = txPdoZ.estimatedOrientationW_;

        reading_.getExternalImu().time_ = updateStamp;
        reading_.getExternalImu().angularVelocity_.x() = txPdoZ.externalAngularRateX_;
        reading_.getExternalImu().angularVelocity_.y() = txPdoZ.externalAngularRateY_;
        reading_.getExternalImu().angularVelocity_.z() = txPdoZ.externalAngularRateZ_;
        reading_.getExternalImu().linearAcceleration_.x() = txPdoZ.externalAccelerationX_;
        reading_.getExternalImu().linearAcceleration_.y() = txPdoZ.externalAccelerationY_;
        reading_.getExternalImu().linearAcceleration_.z() = txPdoZ.externalAccelerationZ_;
        reading_.getExternalImu().orientation_.x() = txPdoZ.externalEstimatedOrientationX_;
        reading_.getExternalImu().orientation_.y() = txPdoZ.externalEstimatedOrientationY_;
        reading_.getExternalImu().orientation_.z() = txPdoZ.externalEstimatedOrientationZ_;
        reading_.getExternalImu().orientation_.w() = txPdoZ.externalEstimatedOrientationW_;

        reading_.setStatusword(Statusword(txPdoZ.warningsErrorsFatals_));
        reading_.setTemperature(txPdoZ.temperature_);
      }
      break;
    default:
      break;
  }
}

bool RokubiminiEthercatSlave::getSerialNumber(unsigned int& serialNumber)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  bool success = true;
  uint32_t serialNumber_;
  success &= sendSdoRead(OD_IDENTITY_ID, OD_IDENTITY_SID_SERIAL_NUMBER, false, serialNumber_);
  serialNumber = static_cast<unsigned int>(serialNumber_);
  MELO_DEBUG_STREAM("Reading serial number: " << serialNumber);
  return success;
}

bool RokubiminiEthercatSlave::getForceTorqueSamplingRate(int& samplingRate)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  bool success = true;
  int16_t samplingRate_;
  success &= sendSdoRead(OD_SAMPLING_RATE_ID, 0x00, false, samplingRate_);
  samplingRate = static_cast<int>(samplingRate_);
  MELO_DEBUG_STREAM("Force/Torque sampling rate: " << samplingRate << " Hz");
  return success;
}

bool RokubiminiEthercatSlave::setForceTorqueFilter(const configuration::ForceTorqueFilter& filter)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  MELO_DEBUG_STREAM("Setting force/torque filter");
  MELO_DEBUG_STREAM("\tchop: " << filter.getChopEnable());
  MELO_DEBUG_STREAM("\tfast: " << filter.getFastEnable());
  MELO_DEBUG_STREAM("\tskip: " << filter.getSkipEnable());
  MELO_DEBUG_STREAM("\tsize: " << filter.getSincFilterSize());
  bool success = true;
  /* the following order is mandatory as the sinc filter size range is depending on the other values.
   * Thats why has to be the last one to be changed */
  success &=
      sendSdoWrite(OD_FORCE_TORQUE_FILTER_ID, OD_FORCE_TORQUE_FILTER_SID_CHOP_ENABLE, false, filter.getChopEnable());
  success &=
      sendSdoWrite(OD_FORCE_TORQUE_FILTER_ID, OD_FORCE_TORQUE_FILTER_SID_FAST_ENABLE, false, filter.getFastEnable());
  success &=
      sendSdoWrite(OD_FORCE_TORQUE_FILTER_ID, OD_FORCE_TORQUE_FILTER_SID_FIR_DISABLE, false, filter.getSkipEnable());
  success &=
      sendSdoWrite(OD_FORCE_TORQUE_FILTER_ID, OD_FORCE_TORQUE_FILTER_SID_SINC_SIZE, false, filter.getSincFilterSize());
  return success;
}

bool RokubiminiEthercatSlave::setAccelerationFilter(const unsigned int filter)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  MELO_DEBUG_STREAM("Setting acceleration filter: " << filter);
  bool success = true;
  success &= sendSdoWrite(OD_ACCELERATION_FILTER_ID, 0x00, false, static_cast<uint8_t>(filter));
  return success;
}

bool RokubiminiEthercatSlave::setAngularRateFilter(const unsigned int filter)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  MELO_DEBUG_STREAM("Setting angular rate filter: " << filter);
  bool success = true;
  success &= sendSdoWrite(OD_ANGULAR_RATE_FILTER_ID, 0x00, false, static_cast<uint8_t>(filter));
  return success;
}

bool RokubiminiEthercatSlave::setAccelerationRange(const unsigned int range)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  MELO_DEBUG_STREAM("Setting acceleration range: " << range);
  bool success = true;
  success &= sendSdoWrite(OD_ACCELERATION_RANGE_ID, 0x00, false, static_cast<uint8_t>(range));
  return success;
}

bool RokubiminiEthercatSlave::setAngularRateRange(const unsigned int range)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  MELO_DEBUG_STREAM("Setting angular rate range: " << range);
  bool success = true;
  success &= sendSdoWrite(OD_ANGULAR_RATE_RANGE_ID, 0x00, false, static_cast<uint8_t>(range));
  return success;
}

bool RokubiminiEthercatSlave::setForceTorqueOffset(const Eigen::Matrix<double, 6, 1>& forceTorqueOffset)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  MELO_DEBUG_STREAM("Setting force/Torque offset: \n" << forceTorqueOffset);
  bool success = true;
  success &= sendSdoWrite(OD_SENSOR_FORCE_TORQUE_OFFSET_ID, OD_SENSOR_FORCE_TORQUE_OFFSET_SID_1, false,
                          static_cast<float>(forceTorqueOffset(0, 0)));
  success &= sendSdoWrite(OD_SENSOR_FORCE_TORQUE_OFFSET_ID, OD_SENSOR_FORCE_TORQUE_OFFSET_SID_2, false,
                          static_cast<float>(forceTorqueOffset(1, 0)));
  success &= sendSdoWrite(OD_SENSOR_FORCE_TORQUE_OFFSET_ID, OD_SENSOR_FORCE_TORQUE_OFFSET_SID_3, false,
                          static_cast<float>(forceTorqueOffset(2, 0)));
  success &= sendSdoWrite(OD_SENSOR_FORCE_TORQUE_OFFSET_ID, OD_SENSOR_FORCE_TORQUE_OFFSET_SID_4, false,
                          static_cast<float>(forceTorqueOffset(3, 0)));
  success &= sendSdoWrite(OD_SENSOR_FORCE_TORQUE_OFFSET_ID, OD_SENSOR_FORCE_TORQUE_OFFSET_SID_5, false,
                          static_cast<float>(forceTorqueOffset(4, 0)));
  success &= sendSdoWrite(OD_SENSOR_FORCE_TORQUE_OFFSET_ID, OD_SENSOR_FORCE_TORQUE_OFFSET_SID_6, false,
                          static_cast<float>(forceTorqueOffset(5, 0)));
  return success;
}

bool RokubiminiEthercatSlave::setSensorConfiguration(const configuration::SensorConfiguration& sensorConfiguration)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  MELO_DEBUG_STREAM("Setting sensor configuration");
  bool success = true;

  success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_CALIBRATION_MATRIX_ACTIVE, false,
                          sensorConfiguration.getCalibrationMatrixActive());
  success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_TEMPERATURE_COMPENSATION, false,
                          sensorConfiguration.getTemperatureCompensationActive());
  success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_IMU_ACTIVE, false,
                          sensorConfiguration.getImuActive());
  success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_COORD_SYSTEM_CONFIGURATION, false,
                          sensorConfiguration.getCoordinateSystemConfigurationActive());
  success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_INERTIA_COMPENSATION, false,
                          sensorConfiguration.getInertiaCompensationActive());
  success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_ORIENTATION_ESTIMATION, false,
                          sensorConfiguration.getOrientationEstimationActive());

  return success;
}

bool RokubiminiEthercatSlave::sendCalibrationMatrixEntry(const uint8_t subId, const double entry)
{
  return sendSdoWrite(OD_SENSOR_CALIBRATION_ID, subId, false, static_cast<float>(entry));
}

bool RokubiminiEthercatSlave::setSensorCalibration(const calibration::SensorCalibration& sensorCalibration)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  bool success = true;

  success &= sendCalibrationMatrixEntry(0x02, sensorCalibration.getCalibrationMatrix()(0, 0));
  success &= sendCalibrationMatrixEntry(0x03, sensorCalibration.getCalibrationMatrix()(0, 1));
  success &= sendCalibrationMatrixEntry(0x04, sensorCalibration.getCalibrationMatrix()(0, 2));
  success &= sendCalibrationMatrixEntry(0x05, sensorCalibration.getCalibrationMatrix()(0, 3));
  success &= sendCalibrationMatrixEntry(0x06, sensorCalibration.getCalibrationMatrix()(0, 4));
  success &= sendCalibrationMatrixEntry(0x07, sensorCalibration.getCalibrationMatrix()(0, 5));
  success &= sendCalibrationMatrixEntry(0x08, sensorCalibration.getCalibrationMatrix()(1, 0));
  success &= sendCalibrationMatrixEntry(0x09, sensorCalibration.getCalibrationMatrix()(1, 1));
  success &= sendCalibrationMatrixEntry(0x0A, sensorCalibration.getCalibrationMatrix()(1, 2));
  success &= sendCalibrationMatrixEntry(0x0B, sensorCalibration.getCalibrationMatrix()(1, 3));
  success &= sendCalibrationMatrixEntry(0x0C, sensorCalibration.getCalibrationMatrix()(1, 4));
  success &= sendCalibrationMatrixEntry(0x0D, sensorCalibration.getCalibrationMatrix()(1, 5));
  success &= sendCalibrationMatrixEntry(0x0E, sensorCalibration.getCalibrationMatrix()(2, 0));
  success &= sendCalibrationMatrixEntry(0x0F, sensorCalibration.getCalibrationMatrix()(2, 1));
  success &= sendCalibrationMatrixEntry(0x10, sensorCalibration.getCalibrationMatrix()(2, 2));
  success &= sendCalibrationMatrixEntry(0x11, sensorCalibration.getCalibrationMatrix()(2, 3));
  success &= sendCalibrationMatrixEntry(0x12, sensorCalibration.getCalibrationMatrix()(2, 4));
  success &= sendCalibrationMatrixEntry(0x13, sensorCalibration.getCalibrationMatrix()(2, 5));
  success &= sendCalibrationMatrixEntry(0x14, sensorCalibration.getCalibrationMatrix()(3, 0));
  success &= sendCalibrationMatrixEntry(0x15, sensorCalibration.getCalibrationMatrix()(3, 1));
  success &= sendCalibrationMatrixEntry(0x16, sensorCalibration.getCalibrationMatrix()(3, 2));
  success &= sendCalibrationMatrixEntry(0x17, sensorCalibration.getCalibrationMatrix()(3, 3));
  success &= sendCalibrationMatrixEntry(0x18, sensorCalibration.getCalibrationMatrix()(3, 4));
  success &= sendCalibrationMatrixEntry(0x19, sensorCalibration.getCalibrationMatrix()(3, 5));
  success &= sendCalibrationMatrixEntry(0x1A, sensorCalibration.getCalibrationMatrix()(4, 0));
  success &= sendCalibrationMatrixEntry(0x1B, sensorCalibration.getCalibrationMatrix()(4, 1));
  success &= sendCalibrationMatrixEntry(0x1C, sensorCalibration.getCalibrationMatrix()(4, 2));
  success &= sendCalibrationMatrixEntry(0x1D, sensorCalibration.getCalibrationMatrix()(4, 3));
  success &= sendCalibrationMatrixEntry(0x1E, sensorCalibration.getCalibrationMatrix()(4, 4));
  success &= sendCalibrationMatrixEntry(0x1F, sensorCalibration.getCalibrationMatrix()(4, 5));
  success &= sendCalibrationMatrixEntry(0x20, sensorCalibration.getCalibrationMatrix()(5, 0));
  success &= sendCalibrationMatrixEntry(0x21, sensorCalibration.getCalibrationMatrix()(5, 1));
  success &= sendCalibrationMatrixEntry(0x22, sensorCalibration.getCalibrationMatrix()(5, 2));
  success &= sendCalibrationMatrixEntry(0x23, sensorCalibration.getCalibrationMatrix()(5, 3));
  success &= sendCalibrationMatrixEntry(0x24, sensorCalibration.getCalibrationMatrix()(5, 4));
  success &= sendCalibrationMatrixEntry(0x25, sensorCalibration.getCalibrationMatrix()(5, 5));
  success &= sendSdoWrite(OD_SENSOR_CALIBRATION_ID, 0x01, false, sensorCalibration.getPassPhrase());

  return success;
}

void RokubiminiEthercatSlave::setCommand(const Command& command)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  command_ = command;
}

void RokubiminiEthercatSlave::getReading(rokubimini::Reading& reading) const
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  reading = reading_;
}

void RokubiminiEthercatSlave::updateWrite()
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);

  RxPdo rxPdo;
  rxPdo.digitalOutput_ = static_cast<uint8_t>(0);
  bus_->writeRxPdo(address_, rxPdo);
}

void RokubiminiEthercatSlave::shutdown()
{
}

void RokubiminiEthercatSlave::setState(const uint16_t state)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  bus_->setState(state, address_);
}

bool RokubiminiEthercatSlave::waitForState(const uint16_t state)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return bus_->waitForState(state, address_);
}

RokubiminiEthercatSlave::PdoInfo RokubiminiEthercatSlave::getCurrentPdoInfo() const
{
  // const auto a = pdoInfos_[PdoTypeEnum::A];
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return pdoInfos_.at(currentPdoTypeEnum_);
}

bool RokubiminiEthercatSlave::configurePdo(const PdoTypeEnum pdoTypeEnum)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  if (pdoTypeEnum == PdoTypeEnum::NA)
  {
    MELO_ERROR_STREAM("Invalid EtherCAT PDO Type.");
    return false;
  }

  // If PDO setup is already active, return.
  if (pdoTypeEnum == getCurrentPdoTypeEnum())
  {
    return true;
  }

  // {
  //   std::lock_guard<std::recursive_mutex> lock(busMutex_);
  //   if (!sendSdoWrite(OD_SWITCH_PDO_ID, OD_SWITCH_PDO_SID, false, pdoInfos_.at(pdoTypeEnum).moduleId_)) {
  //     return false;
  //   }
  // }

  currentPdoTypeEnum_ = pdoTypeEnum;
  return true;
}

}  // namespace ethercat
}  // namespace rokubimini