
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>
#include <rokubimini_ethercat/ObjectDictionary.hpp>
#include <rokubimini_ethercat/TxPdoA.hpp>


namespace rokubimini {
namespace ethercat {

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
        reading_.getWrench().time_ = updateStamp;
        reading_.getWrench().wrench_.getForce().x() = txPdoA.Force_x.floating;
        reading_.getWrench().wrench_.getForce().y() = txPdoA.Force_y.floating;
        reading_.getWrench().wrench_.getForce().z() = txPdoA.Force_z.floating;
        reading_.getWrench().wrench_.getTorque().x() = txPdoA.Torque_x.floating;
        reading_.getWrench().wrench_.getTorque().y() = txPdoA.Torque_y.floating;
        reading_.getWrench().wrench_.getTorque().z() = txPdoA.Torque_z.floating;

        reading_.getImu().time_ = updateStamp;
        reading_.getImu().angularVelocity_.x() = txPdoA.Angular_Rate_x.floating;
        reading_.getImu().angularVelocity_.y() = txPdoA.Angular_Rate_y.floating;
        reading_.getImu().angularVelocity_.z() = txPdoA.Angular_Rate_z.floating;
        reading_.getImu().linearAcceleration_.x() = txPdoA.Acceleration_x.floating;
        reading_.getImu().linearAcceleration_.y() = txPdoA.Acceleration_y.floating;
        reading_.getImu().linearAcceleration_.z() = txPdoA.Acceleration_z.floating; 

        // reading_.getState().setStatusword(Statusword(txPdoA.statusword_));
      }
      break;
      default:
      break;
    }

}

void RokubiminiEthercatSlave::getReading(rokubimini::Reading& reading) const {
  std::lock_guard<std::recursive_mutex> lock(readingMutex_);
  reading = reading_;  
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
}