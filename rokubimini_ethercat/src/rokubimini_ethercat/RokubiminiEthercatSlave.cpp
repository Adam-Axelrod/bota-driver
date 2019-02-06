
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>
#include <rokubimini_ethercat/ObjectDictionary.hpp>


namespace rokubimini_ethercat {

RokubiminiEthercatSlave::RokubiminiEthercatSlave(soem_interface::EthercatBusBase* bus, const uint32_t address) :
soem_interface::EthercatSlaveBase(bus, address) {
  PdoInfo pdoInfo;

  // pdoInfo.rxPdoId_ = OD_DSP402_RX_PDO_SID_VAL_A;
  // pdoInfo.txPdoId_ = OD_DSP402_TX_PDO_SID_VAL_A;
  // pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  // pdoInfo.txPdoSize_ = sizeof(TxPdoA);
  // pdoInfo.moduleId_ = 0x00119800;
  // pdoInfos_.insert({PdoTypeEnum::A, pdoInfo});

  // pdoInfo.rxPdoId_ = OD_DSP402_RX_PDO_SID_VAL_B;
  // pdoInfo.txPdoId_ = OD_DSP402_TX_PDO_SID_VAL_B;
  // pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  // pdoInfo.txPdoSize_ = sizeof(TxPdoB);
  // pdoInfo.moduleId_ = 0x00219800;
  // pdoInfos_.insert({PdoTypeEnum::B, pdoInfo});

  // pdoInfo.rxPdoId_ = OD_DSP402_RX_PDO_SID_VAL_C;
  // pdoInfo.txPdoId_ = OD_DSP402_TX_PDO_SID_VAL_C;
  // pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  // pdoInfo.txPdoSize_ = sizeof(TxPdoC);
  // pdoInfo.moduleId_ = 0x00319800;
  // pdoInfos_.insert({PdoTypeEnum::C, pdoInfo});

  // pdoInfo.rxPdoId_ = OD_DSP402_RX_PDO_SID_VAL_D;
  // pdoInfo.txPdoId_ = OD_DSP402_TX_PDO_SID_VAL_D;
  // pdoInfo.rxPdoSize_ = sizeof(RxPdo);
  // pdoInfo.txPdoSize_ = sizeof(TxPdoD);
  // pdoInfo.moduleId_ = 0x00419800;
  // pdoInfos_.insert({PdoTypeEnum::D, pdoInfo});
}

bool RokubiminiEthercatSlave::startup() {

  return true;
}

void RokubiminiEthercatSlave::updateRead() {

  TxPdoA txPdoA;
  const any_measurements::Time updateStamp = bus_->getUpdateReadStamp();

  switch (getCurrentPdoTypeEnum())
  {
    case PdoTypeEnum::A:
      bus_->readTxPdo(address_, txPdoA);
      {
        std::lock_guard<std::recursive_mutex> lockReading(readingMutex_);
        reading_.getState().setStamp(updateStamp);
        reading_.getState().setStatusword(Statusword(txPdoA.statusword_));
        reading_.getState().setTemperature(temperatureScalingInv_*txPdoA.measuredTemperature_ + temperatureOffset_);
        reading_.getState().setVoltage(motorVoltageScalingInv_*txPdoA.measuredMotorVoltage_);
        reading_.getState().setMotorPosition(motorPositionScalingInv_*txPdoA.measuredMotorPosition_);
        reading_.getState().setGearPosition(gearPositionScalingInv_*txPdoA.measuredGearPosition_);
        reading_.getState().setJointPosition(jointPositionScalingInv_*txPdoA.measuredJointPosition_);
        reading_.getState().setCurrent(motorCurrentScalingInv_*txPdoA.measuredMotorCurrent_);
        reading_.getState().setMotorVelocity(motorVelocityScalingInv_*txPdoA.measuredMotorVelocity_);
        reading_.getState().setGearVelocity(gearVelocityScalingInv_*txPdoA.measuredGearVelocity_);
        reading_.getState().setJointVelocity(jointVelocityScalingInv_*txPdoA.measuredJointVelocity_);
        reading_.getState().setJointAcceleration(jointAccelerationScalingInv_*txPdoA.measuredJointAcceleration_);
        reading_.getState().setJointTorque(jointTorqueScalingInv_*txPdoA.measuredJointTorque_);
      }
      break;
      default:
      break;
    }

}

void RokubiminiEthercatSlave::updateWrite() {

}

void RokubiminiEthercatSlave::shutdown() {

}

bool RokubiminiEthercatSlave::deviceIsMissing() const {


  return false;
}

void RokubiminiEthercatSlave::setState(const uint16_t state) {


}

bool RokubiminiEthercatSlave::waitForState(const uint16_t state) {

  return true;
}

RokubiminiEthercatSlave::PdoInfo RokubiminiEthercatSlave::getCurrentPdoInfo() const {
  return pdoInfos_.at(currentPdoTypeEnum_);
}

std::string RokubiminiEthercatSlave::getName() const {
  std::string out;

  return out;

}

bool RokubiminiEthercatSlave::configurePdo(const PdoTypeEnum pdoTypeEnum) {
  if (pdoTypeEnum == PdoTypeEnum::NA) {
    MELO_ERROR_STREAM("Invalid EtherCAT PDO Type.");
    return false;
  }

  // If PDO setup is already active, return.
  if (pdoTypeEnum == getCurrentPdoTypeEnum()) {
    return true;
  }

  {
    std::lock_guard<std::recursive_mutex> lock(busMutex_);
    if (!sendSdoWrite(OD_SWITCH_PDO_ID, OD_SWITCH_PDO_SID, false, pdoInfos_.at(pdoTypeEnum).moduleId_)) {
      return false;
    }
  }

  currentPdoTypeEnum_ = pdoTypeEnum;
  return true;
}


}