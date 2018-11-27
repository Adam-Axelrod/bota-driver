// tcan ethercat
#include <tcan_ethercat/EtherCatBus.hpp>

// anydrive ethercat
#include <rokubimini_ethercat_driver/RokubiminiEthercatDriver.hpp>
#include <rokubimini_ethercat_driver/RokubiEthercatDictionary.hpp>
#include <rokubimini_ethercat_driver/PdoTypeDef.hpp>
#include <rokubimini_ethercat_driver/SerialNumber.hpp>

namespace rokubimini_ethercat {


RokubiminiEthercatDriver::RokubiminiEthercatDriver(const uint16_t address, const std::string& name)
: tcan_ethercat::EtherCatSlave(address, name),
ecatSlavemutex_(),
commandMutex_()

{
}

bool RokubiminiEthercatDriver::initDevice() {


    return true;
}

bool RokubiminiEthercatDriver::initializeInterface() {

//  std::lock_guard<std::recursive_mutex> lock{ecatSlavemutex_};

//  bus_->setStateSafeOp(getAddress());
//  bus_->waitForStateSafeOp(getAddress());

  // Go to state Pre Op.
  bus_->setStatePreOp(getAddress());
  bus_->waitForStatePreOp(getAddress());

  // Configure PDO setup
//  initializeIntefaceConfigureRxTxPdos();
  // DC Sync0
//  syncDistributedClocks(false);

    return true;
}


void RokubiminiEthercatDriver::parseIndata(const tcan_ethercat::EtherCatDatagram& datagram)
{
    // Get data
    uint8_t databuffer[68];
    memcpy(&databuffer[0], datagram.getData(), datagram.getDataLength());

    // Store data
    // TODO parse uint32_t to float
    TxPdoRawData data;
    readValue<uint8_t>(&databuffer[0], 0, data.Status);
    readValue<uint32_t>(&databuffer[0], 1, data.Warnings_Errors_Fatals);
    readValue<uint64_t>(&databuffer[0], 5, data.Timestamp);
    readValue<uint32_t>(&databuffer[0], 13, data.Force_x.uinteger);
    readValue<uint32_t>(&databuffer[0], 17, data.Force_y.uinteger);
    readValue<uint32_t>(&databuffer[0], 21, data.Force_z.uinteger);
    readValue<uint32_t>(&databuffer[0], 25, data.Torque_x.uinteger);
    readValue<uint32_t>(&databuffer[0], 29, data.Torque_y.uinteger);
    readValue<uint32_t>(&databuffer[0], 33, data.Torque_z.uinteger);
    readValue<uint8_t>(&databuffer[0], 37, data.Force_Torque_Saturated);
    readValue<uint32_t>(&databuffer[0], 38, data.Acceleration_x.uinteger);
    readValue<uint32_t>(&databuffer[0], 42, data.Acceleration_y.uinteger);
    readValue<uint32_t>(&databuffer[0], 46, data.Acceleration_z.uinteger);
    readValue<uint8_t>(&databuffer[0], 50, data.Acceleration_Saturated);
    readValue<uint32_t>(&databuffer[0], 51, data.Angular_Rate_x.uinteger);
    readValue<uint32_t>(&databuffer[0], 55, data.Angular_Rate_y.uinteger);
    readValue<uint32_t>(&databuffer[0], 59, data.Angular_Rate_z.uinteger);
    readValue<uint8_t>(&databuffer[0], 63, data.Angular_Rate_Saturated);
    readValue<uint32_t>(&databuffer[0], 64, data.Temperature.uinteger);

//    std::cout << "Temperature: " << data.Temperature.floating << std::endl;

    kindr::WrenchD wrench;
    wrench.getForce().x() = data.Force_x.floating;
    wrench.getForce().y() = data.Force_y.floating;
    wrench.getForce().z() = data.Force_z.floating;
    wrench.getTorque().x() = data.Torque_x.floating;
    wrench.getTorque().y() = data.Torque_y.floating;
    wrench.getTorque().z() = data.Torque_z.floating;

    kindr::LocalAngularVelocityD angularVelocityImu;
    angularVelocityImu.x() = data.Angular_Rate_x.floating;
    angularVelocityImu.y() = data.Angular_Rate_y.floating;
    angularVelocityImu.z() = data.Angular_Rate_z.floating;
    kindr::Acceleration3D linearAccelerationImu;
    linearAccelerationImu.x() = data.Acceleration_x.floating;
    linearAccelerationImu.y() = data.Acceleration_y.floating;
    linearAccelerationImu.z() = data.Acceleration_z.floating; 

    // TODO: forward timestamp
    any_measurements::Time time;
    time = any_measurements::Time::Now();

    {
      std::unique_lock<std::mutex> lock{mutexWrenchMeasured_};
      wrenchMeasured_.time_ = time;
      wrenchMeasured_.wrench_ = wrench;
    }
    {
      std::unique_lock<std::mutex> lock{mutexImuMeasured_};
      imuMeasured_.time_ = time;
      imuMeasured_.angularVelocity_ = angularVelocityImu;
      imuMeasured_.linearAcceleration_ = linearAccelerationImu;
    }

}

void RokubiminiEthercatDriver::getWrench(any_measurements::Wrench& wrench) const
{
  std::unique_lock<std::mutex> lock{mutexWrenchMeasured_};
  wrench = wrenchMeasured_;
}

void RokubiminiEthercatDriver::getImu(any_measurements::ImuWithCovariance& imu) const {
  std::unique_lock<std::mutex> lock{mutexImuMeasured_};
  imu = imuMeasured_;  
}

void RokubiminiEthercatDriver::parseOutdata(
    const tcan_ethercat::EtherCatDatagram& datagram) {

  RxPdoRawData outData;
  //uint8_t databuffer[28];

  outData.Set_as_Zero_TARE = 0x01;
  outData.Set_Load[0].uinteger = 0x00;
  outData.Set_Load[1].uinteger = 0x00;
  outData.Set_Load[2].uinteger = 0x00;
  outData.Set_Load[3].uinteger = 0x00;
  outData.Set_Load[4].uinteger = 0x00;
  outData.Set_Load[5].uinteger = 0x00;
  outData.Reset_TARE_Reset_Load = 0x01;
//  std::cout<< " Data1 =  " << Offset.Set_as_Zero_TARE <<std::endl;
  writeValue<uint8_t>(datagram.data_, 0, outData.Set_as_Zero_TARE);
  writeValue<uint32_t>(datagram.data_, 1, outData.Set_Load[0].uinteger);
  writeValue<uint32_t>(datagram.data_, 5, outData.Set_Load[1].uinteger);
  writeValue<uint32_t>(datagram.data_, 9, outData.Set_Load[2].uinteger);
  writeValue<uint32_t>(datagram.data_, 13, outData.Set_Load[3].uinteger);
  writeValue<uint32_t>(datagram.data_, 17, outData.Set_Load[4].uinteger);
  writeValue<uint32_t>(datagram.data_, 21, outData.Set_Load[5].uinteger);

}

tcan_ethercat::EtherCatDatagram RokubiminiEthercatDriver::setOutdata() {

  static uint8_t aa, bb;
  aa++;
  bb++;
  tcan_ethercat::EtherCatDatagram rxDatagram;
  rxDatagram.resize(68);
  rxDatagram.setZero();
  uint8_t databuffer[68];

  for (unsigned int i = 0; i < 68; i++) {
    databuffer[i] = 0;
  }

  databuffer[0] = 0x03;
  memcpy(rxDatagram.data_, &databuffer[0], rxDatagram.getDataLength());

  return rxDatagram;

}

void RokubiminiEthercatDriver::getSdodata(){

  float C00;
  float C11;
  float C22;
  float C33;
  float C44;
  float C55;
  float CM[36];
  uint32_t F11;
  SdoData sdo_data;
  bool c;

//  bool c1 = tcan_ethercat::EtherCatSlave::sendSdoRead(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT00, 0, C00);
////  sleep(1);
//  c1 = tcan_ethercat::EtherCatSlave::sendSdoRead(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT11, 0, C11);
////  sleep(1);
//  c1 = tcan_ethercat::EtherCatSlave::sendSdoRead(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT22, 0, C22);
////  sleep(1);
//  c1 = tcan_ethercat::EtherCatSlave::sendSdoRead(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT33, 0, C33);
////  sleep(1);
//  c1 = tcan_ethercat::EtherCatSlave::sendSdoRead(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT44, 0, C44);
////  sleep(1);
//  c1 = tcan_ethercat::EtherCatSlave::sendSdoRead(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT55, 0, C55);
////  sleep(1);
  for (int i=0; i<36; i++){
    c = tcan_ethercat::EtherCatSlave::sendSdoRead(sdo_data.Force_Torque_Calibration_Matrix[i].Index, sdo_data.Force_Torque_Calibration_Matrix[i].SubIndex, false, CM[i]);
//    sleep(1);
    std::cout <<"Data read: " << CM[i] << std::endl;
  }

//  std::cout <<"Data read: " << C00 << std::endl;
//  std::cout <<"Data read: " << C11 << std::endl;
//  std::cout <<"Data read: " << C22 << std::endl;
//  std::cout <<"Data read: " << C33 << std::endl;
//  std::cout <<"Data read: " << C44 << std::endl;
//  std::cout <<"Data read: " << C55 << std::endl;
//  std::cout <<"Data filter read: " << F11 << std::endl;
}

void RokubiminiEthercatDriver::setSdodata(){

  SdoData sdo_data;

  float CM[36];
  load_calibration_matrix(CM);
  bool c = 0;


  //Set Passphrase to change calmatrix
  c = tcan_ethercat::EtherCatSlave::sendSdoWrite(sdo_data.Passphrase.Index, sdo_data.Passphrase.SubIndex, false, 0x87654321);

//  c = tcan_ethercat::EtherCatSlave::sendSdoWrite(sdo_data.Sampling_Rate.Index, sdo_data.Sampling_Rate.SubIndex,false, 0x02);
  // Load the calibration matrix from file xxx_serial_number_xxx.hpp to device's EEPROM
  for (int i=0; i<36; i++){
    c = tcan_ethercat::EtherCatSlave::sendSdoWrite(sdo_data.Force_Torque_Calibration_Matrix[i].Index, sdo_data.Force_Torque_Calibration_Matrix[i].SubIndex, false, CM[i]);
//    sleep(1);
  }

  // Load the temperature


}

void RokubiminiEthercatDriver::initializeIntefaceConfigureRxTxPdos()
{
  // RxPDO assignments in SM2
  configureRxPdoTypeA();


}

void RokubiminiEthercatDriver::configureRxPdoTypeA()
{
  uint8_t rxPDOnum;
  uint16_t rxPDOId;
}


}
