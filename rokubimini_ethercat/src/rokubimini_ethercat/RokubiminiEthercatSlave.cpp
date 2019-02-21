
#include <rokubimini_ethercat/ObjectDictionary.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>
#include <rokubimini_ethercat/TxPdoA.hpp>
#include <rokubimini_ethercat/TxPdoB.hpp>
#include <rokubimini_ethercat/TxPdoC.hpp>
#include <rokubimini_ethercat/TxPdoZ.hpp>

namespace rokubimini {
namespace ethercat {

RokubiminiEthercatSlave::RokubiminiEthercatSlave(const std::string& name, const soem_interface::EthercatBusBasePtr& bus, const uint32_t address,
                                                 const PdoTypeEnum pdoTypeEnum)
    : soem_interface::EthercatSlaveBase(bus, address), name_(name), pdoTypeEnum_(pdoTypeEnum), currentPdoTypeEnum_(PdoTypeEnum::NA) {
  PdoInfo pdoInfo;

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_A;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_A;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoA);
  pdoInfo.moduleId_ = 0x00119800;
  pdoInfos_.insert({PdoTypeEnum::A, pdoInfo});

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_B;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_B;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoB);
  pdoInfo.moduleId_ = 0x00219800;
  pdoInfos_.insert({PdoTypeEnum::B, pdoInfo});

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_C;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_C;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoC);
  pdoInfo.moduleId_ = 0x00319800;
  pdoInfos_.insert({PdoTypeEnum::C, pdoInfo});

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_A;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_A;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoZ);
  pdoInfo.moduleId_ = 0x00419800;
  pdoInfos_.insert({PdoTypeEnum::Z, pdoInfo});

  pdoInfo.rxPdoId_ = OD_RX_PDO_ID_VAL_A;
  pdoInfo.txPdoId_ = OD_TX_PDO_ID_VAL_A;
  pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  pdoInfo.txPdoSize_ = sizeof(TxPdoZ);
  pdoInfo.moduleId_ = 0x00519800;
  pdoInfos_.insert({PdoTypeEnum::EXTIMU, pdoInfo});  
}

bool RokubiminiEthercatSlave::startup() {
  // Configure PDO setup
  if (!configurePdo(pdoTypeEnum_)) {
    return false;
  }

  return true;
}

void RokubiminiEthercatSlave::updateRead() {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  const any_measurements::Time updateStamp = bus_->getUpdateReadStamp();

  switch (getCurrentPdoTypeEnum()) {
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

        reading_.setStatusword(Statusword(txPdoA.warningsErrorsFatals_));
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

        reading_.setStatusword(Statusword(txPdoB.warningsErrorsFatals_));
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

        reading_.getExternalImu().time_ = updateStamp;
        reading_.getExternalImu().angularVelocity_.x() = txPdoC.externalAngularRateX_;
        reading_.getExternalImu().angularVelocity_.y() = txPdoC.externalAngularRateY_;
        reading_.getExternalImu().angularVelocity_.z() = txPdoC.externalAngularRateZ_;
        reading_.getExternalImu().linearAcceleration_.x() = txPdoC.externalAccelerationX_;
        reading_.getExternalImu().linearAcceleration_.y() = txPdoC.externalAccelerationY_;
        reading_.getExternalImu().linearAcceleration_.z() = txPdoC.externalAccelerationZ_;

        reading_.setStatusword(Statusword(txPdoC.warningsErrorsFatals_));
      }

      break;
    case PdoTypeEnum::Z:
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

        reading_.getExternalImu().time_ = updateStamp;
        reading_.getExternalImu().angularVelocity_.x() = txPdoZ.externalAngularRateX_;
        reading_.getExternalImu().angularVelocity_.y() = txPdoZ.externalAngularRateY_;
        reading_.getExternalImu().angularVelocity_.z() = txPdoZ.externalAngularRateZ_;
        reading_.getExternalImu().linearAcceleration_.x() = txPdoZ.externalAccelerationX_;
        reading_.getExternalImu().linearAcceleration_.y() = txPdoZ.externalAccelerationY_;
        reading_.getExternalImu().linearAcceleration_.z() = txPdoZ.externalAccelerationZ_;

        reading_.setStatusword(Statusword(txPdoZ.warningsErrorsFatals_));
      }
      break;
    case PdoTypeEnum::EXTIMU:
      TxPdoZ txPdoExtImu;
      bus_->readTxPdo(address_, txPdoExtImu);
      {
        reading_.getWrench().time_ = updateStamp;
        reading_.getWrench().wrench_.getForce().x() = txPdoExtImu.forceXC_;
        reading_.getWrench().wrench_.getForce().y() = txPdoExtImu.forceYC_;
        reading_.getWrench().wrench_.getForce().z() = txPdoExtImu.forceZC_;
        reading_.getWrench().wrench_.getTorque().x() = txPdoExtImu.torqueXC_;
        reading_.getWrench().wrench_.getTorque().y() = txPdoExtImu.torqueYC_;
        reading_.getWrench().wrench_.getTorque().z() = txPdoExtImu.torqueZC_;

        reading_.getImu().time_ = updateStamp;
        reading_.getImu().angularVelocity_.x() = txPdoExtImu.angularRateXC_;
        reading_.getImu().angularVelocity_.y() = txPdoExtImu.angularRateYC_;
        reading_.getImu().angularVelocity_.z() = txPdoExtImu.angularRateZC_;
        reading_.getImu().linearAcceleration_.x() = txPdoExtImu.accelerationXC_;
        reading_.getImu().linearAcceleration_.y() = txPdoExtImu.accelerationYC_;
        reading_.getImu().linearAcceleration_.z() = txPdoExtImu.accelerationZC_;

        reading_.getExternalImu().time_ = updateStamp;
        reading_.getExternalImu().angularVelocity_.x() = txPdoExtImu.externalAngularRateX_;
        reading_.getExternalImu().angularVelocity_.y() = txPdoExtImu.externalAngularRateY_;
        reading_.getExternalImu().angularVelocity_.z() = txPdoExtImu.externalAngularRateZ_;
        reading_.getExternalImu().linearAcceleration_.x() = txPdoExtImu.externalAccelerationX_;
        reading_.getExternalImu().linearAcceleration_.y() = txPdoExtImu.externalAccelerationY_;
        reading_.getExternalImu().linearAcceleration_.z() = txPdoExtImu.externalAccelerationZ_;

        reading_.setStatusword(Statusword(txPdoExtImu.warningsErrorsFatalsC_));
      }
      break;
    default:
      break;
  }
}

bool RokubiminiEthercatSlave::setSensorConfiguration(const configuration::SensorConfiguration& sensorConfiguration) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  bool success = true;

  // success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_CALIBRATION_MATRIX,
  //   false, sensorConfiguration.getCalibrationMatrixActive());
  // success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_TEMPERATURE_COMPENSATION,
  //   false, sensorConfiguration.getTemperatureCompensationActive());
  success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_IMU_ACTIVE, 
    false, sensorConfiguration.getImuActive());
  // success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_COORD_SYSTEM_CONFIGURATION,
  //   false, sensorConfiguration.getCoordinateSystemConfigurationActive());
  // success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_INERTIA_COMPENSATION,
  //   false, sensorConfiguration.getInertiaCompensationActive());
  // success &= sendSdoWrite(OD_SENSOR_CONFIGURATION_ID, OD_SENSOR_CONFIGURATION_SID_ORIENTATION_ESTIMATION,
  //   false, sensorConfiguration.getOrientationEstimationActive());

  return success;
}

bool RokubiminiEthercatSlave::setSensorCalibration(const calibration::SensorCalibration& sensorCalibration) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  bool success = true;

  success &= sendSdoWrite(OD_SENSOR_CALIBRATION_ID, OD_SENSOR_CALIBRATION_SID_PASSPHRASE, 
    false, sensorCalibration.getPassPhrase());

  for(int col = 0; col < 6; ++col) {
    for(int row = 0; row < 6; ++row) {  
      success &= sendSdoWrite(OD_SENSOR_CALIBRATION_ID, OD_SENSOR_CALIBRATION_SID_CALIBRATION_MATRIX, 
        false, sensorCalibration.getCalibrationMatrix()(col, row)); 
    }
  }
  
  return success;
}

void RokubiminiEthercatSlave::setCommand(const Command& command) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  command_ = command;
}

void RokubiminiEthercatSlave::getReading(rokubimini::Reading& reading) const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  reading = reading_;
}

void RokubiminiEthercatSlave::updateWrite() {
  std::lock_guard<std::recursive_mutex> lock(mutex_);

  RxPdo rxPdo;
  rxPdo.setZeroTare_ = static_cast<uint8_t>(command_.isSetAsZeroTare());
  rxPdo.setLoad1_ = static_cast<float>(command_.getZeroTare().wrench_.getForce().x());
  rxPdo.setLoad2_ = static_cast<float>(command_.getZeroTare().wrench_.getForce().y());
  rxPdo.setLoad3_ = static_cast<float>(command_.getZeroTare().wrench_.getForce().z());
  rxPdo.setLoad4_ = static_cast<float>(command_.getZeroTare().wrench_.getTorque().x());
  rxPdo.setLoad5_ = static_cast<float>(command_.getZeroTare().wrench_.getTorque().y());
  rxPdo.setLoad6_ = static_cast<float>(command_.getZeroTare().wrench_.getTorque().z());
  rxPdo.reset_ = static_cast<uint8_t>(command_.isResetTareLoad());
  bus_->writeRxPdo(address_, rxPdo);
}

void RokubiminiEthercatSlave::shutdown() {}

void RokubiminiEthercatSlave::setState(const uint16_t state) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  bus_->setState(state, address_);
}

bool RokubiminiEthercatSlave::waitForState(const uint16_t state) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return true;
}

RokubiminiEthercatSlave::PdoInfo RokubiminiEthercatSlave::getCurrentPdoInfo() const {
  // const auto a = pdoInfos_[PdoTypeEnum::A];
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return pdoInfos_.at(currentPdoTypeEnum_);
}

bool RokubiminiEthercatSlave::configurePdo(const PdoTypeEnum pdoTypeEnum) {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  if (pdoTypeEnum == PdoTypeEnum::NA) {
    MELO_ERROR_STREAM("Invalid EtherCAT PDO Type.");
    return false;
  }

  // If PDO setup is already active, return.
  if (pdoTypeEnum == getCurrentPdoTypeEnum()) {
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