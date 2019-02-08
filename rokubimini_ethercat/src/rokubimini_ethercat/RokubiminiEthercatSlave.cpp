
#include <rokubimini_ethercat/RokubiminiEthercatSlave.hpp>
#include <rokubimini_ethercat/ObjectDictionary.hpp>
#include <rokubimini_ethercat/TxPdoA.hpp>
#include <rokubimini_ethercat/TxPdoB.hpp>
#include <rokubimini_ethercat/TxPdoC.hpp>
#include <rokubimini_ethercat/TxPdoZ.hpp>


namespace rokubimini {
namespace ethercat {

RokubiminiEthercatSlave::RokubiminiEthercatSlave(
  const std::string& name, 
  soem_interface::EthercatBusBase* bus, 
  const uint32_t address, 
  const PdoTypeEnum pdoTypeEnum) 
:
soem_interface::EthercatSlaveBase(bus, address),
name_(name),
pdoTypeEnum_(pdoTypeEnum),
currentPdoTypeEnum_(PdoTypeEnum::NA)
 {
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
}

bool RokubiminiEthercatSlave::startup() {
  // Configure PDO setup
  if (!configurePdo(pdoTypeEnum_)) {
    return false;
  }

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
      default:
      break;
    }

}

void RokubiminiEthercatSlave::setCommand(const Command& command) {
  std::lock_guard<std::recursive_mutex> lock(commandMutex_);
  command_ = command;
}

void RokubiminiEthercatSlave::getReading(rokubimini::Reading& reading) const {
  std::lock_guard<std::recursive_mutex> lock(readingMutex_);
  reading = reading_;  
}

void RokubiminiEthercatSlave::updateWrite() {
  std::lock_guard<std::recursive_mutex> lock(commandMutex_);
  // const mode::ModeEnum modeEnum = command_.getModeEnum();
  // const uint16_t modeOfOperation = mode::modeEnumToId(modeEnum);
  // const auto& mode = anydrive_->getConfiguration().getMode(modeEnum);
  // if (!mode)
  //   return;

  RxPdo rxPdo;
  rxPdo.setZeroTare_ = command_.isSetAsZeroTare();
  rxPdo.setLoad1_ = static_cast<float>(command_.getZeroTare().getForce().x());
  rxPdo.setLoad2_ = static_cast<float>(command_.getZeroTare().getForce().y());
  rxPdo.setLoad3_ = static_cast<float>(command_.getZeroTare().getForce().z());
  rxPdo.setLoad4_ = static_cast<float>(command_.getZeroTare().getTorque().x());
  rxPdo.setLoad5_ = static_cast<float>(command_.getZeroTare().getTorque().y());
  rxPdo.setLoad6_ = static_cast<float>(command_.getZeroTare().getTorque().z());
  rxPdo.reset_ = command_.isResetTareLoad();

  bus_->writeRxPdo(address_, rxPdo);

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
  // const auto a = pdoInfos_[PdoTypeEnum::A];
  // MELO_INFO_STREAM("pdoInfos_: " << a.rxPdoId_);
  return pdoInfos_.at(currentPdoTypeEnum_);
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

  // {
  //   std::lock_guard<std::recursive_mutex> lock(busMutex_);
  //   if (!sendSdoWrite(OD_SWITCH_PDO_ID, OD_SWITCH_PDO_SID, false, pdoInfos_.at(pdoTypeEnum).moduleId_)) {
  //     return false;
  //   }
  // }

  currentPdoTypeEnum_ = pdoTypeEnum;
  return true;
}


}
}