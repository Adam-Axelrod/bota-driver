// tcan ethercat
#include <tcan_ethercat/EtherCatBus.hpp>

// anydrive ethercat
#include <rokubimini_ethercat_driver/RokubiminiEthercatDriver.hpp>
#include <rokubimini_ethercat_driver/RokubiEthercatDictionary.hpp>

namespace rokubimini_ethercat {

typedef union {
  uint32_t uinteger;
  float floating;
} uint_float_union;

struct Sensor_Data
{
  // TODO change uint32_t to float
  uint8_t Status;
  uint32_t Warnings_Errors_Fatals;
  uint64_t Timestamp;
  uint_float_union Force_x;
  uint_float_union Force_y;
  uint_float_union Force_z;
  uint_float_union Torque_x;
  uint_float_union Torque_y;
  uint_float_union Torque_z;
  uint8_t Force_Torque_Saturated;
  uint_float_union Acceleration_x;
  uint_float_union Acceleration_y;
  uint_float_union Acceleration_z;
  uint8_t Acceleration_Saturated;
  uint_float_union Angular_Rate_x;
  uint_float_union Angular_Rate_y;
  uint_float_union Angular_Rate_z;
  uint8_t Angular_Rate_Saturated;
  uint_float_union Temperature;
};

struct Sensor_Offset
{
   uint8_t Set_as_Zero_TARE;
   uint_float_union Set_Load[6];
   uint8_t Reset_TARE_Reset_Load;
};

RokubiminiEthercatDriver::RokubiminiEthercatDriver(const uint16_t address, const std::string& name)
: tcan_ethercat::EtherCatSlave(address, name)
{
}

bool RokubiminiEthercatDriver::initDevice() {
    return true;
}

bool RokubiminiEthercatDriver::initializeInterface() {

  // DC Sync0
  syncDistributedClocks(false);

    return true;
}


void RokubiminiEthercatDriver::parseIndata(const tcan_ethercat::EtherCatDatagram& datagram)
{
    // Get data
    uint8_t databuffer[68];
    memcpy(&databuffer[0], datagram.getData(), datagram.getDataLength());
//    for (int i= 0; i <68; i++)
//    {
//      std::cout << databuffer[i] << " ";
//    }
//    std::cout << "\n";

    // Store data
    // TODO parse uint32_t to float
    Sensor_Data data;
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
    tcan_ethercat::EtherCatDatagram& datagram) {

  Sensor_Offset Offset;
  uint8_t databuffer[28];

  Offset.Set_as_Zero_TARE =1;
  Offset.Set_Load[0].uinteger = 0b011111;
  Offset.Set_Load[1].uinteger = 0b011101;
  Offset.Set_Load[2].uinteger = 0b011011;
  Offset.Set_Load[3].uinteger = 0b010111;
  Offset.Set_Load[4].uinteger = 0b011111;
  Offset.Set_Load[5].uinteger = 0b011110;
  Offset.Reset_TARE_Reset_Load = 0;
//  std::cout<< " Data1 =  " << Offset.Set_as_Zero_TARE <<std::endl;
  writeValue<uint8_t>(databuffer, 0, Offset.Set_as_Zero_TARE);
  writeValue<uint32_t>(databuffer, 1, Offset.Set_Load[0].uinteger);
  writeValue<uint32_t>(databuffer, 5, Offset.Set_Load[1].uinteger);
  writeValue<uint32_t>(databuffer, 9, Offset.Set_Load[2].uinteger);
  writeValue<uint32_t>(databuffer, 13, Offset.Set_Load[3].uinteger);
  writeValue<uint32_t>(databuffer, 17, Offset.Set_Load[4].uinteger);
  writeValue<uint32_t>(databuffer, 21, Offset.Set_Load[5].uinteger);

  memcpy(datagram.data_, &databuffer[0], 28);


}

tcan_ethercat::EtherCatDatagram RokubiminiEthercatDriver::setOutdata() {

  Sensor_Offset Offset;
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

  databuffer[0] = 00;
  databuffer[10] = 0x01;
  databuffer[20] = 0x02;
  databuffer[40] = 0x03;
//  databuffer[200] = 0x04;
//  databuffer[300] = 0x05;
//  databuffer[340] = 0x06;
  memcpy(rxDatagram.data_, &databuffer[0], 40);

//  rxDatagram.header_.cmd_;
//  rxDatagram.header_.idx_ = 0x01;
//  rxDatagram.header_.address_ = 0;
//  rxDatagram.header_.lenRCM_.all_ = 352;
//  rxDatagram.header_.irq_ = 0;


  return rxDatagram;

}

void RokubiminiEthercatDriver::getSdodata(){

  float C00;
  bool c1 = tcan_ethercat::EtherCatSlave::sendSdoRead(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT00, 0, C00);
  std::cout <<"Data read: " << C00 << std::endl;


}

void RokubiminiEthercatDriver::setSdodata(){

  float C00 = 1;
  float C11 = 1;
  float C22 = 1;
  float C33 = 1;
  float C44 = 1;
  float C55 = 1;
  bool c1 = tcan_ethercat::EtherCatSlave::sendSdoWrite(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT00, 0, C00);
   c1 = tcan_ethercat::EtherCatSlave::sendSdoWrite(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT11, 0, C11);
   c1 = tcan_ethercat::EtherCatSlave::sendSdoWrite(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT22, 0, C22);
   c1 = tcan_ethercat::EtherCatSlave::sendSdoWrite(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT33, 0, C33);
   c1 = tcan_ethercat::EtherCatSlave::sendSdoWrite(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT44, 0, C44);
   c1 = tcan_ethercat::EtherCatSlave::sendSdoWrite(IDX_DEVICE_SPECIFICS,SUBIDX_CALMAT55, 0, C55);
  std::cout <<"Data set was: " << C00 << std::endl;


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
//  sendSdoWrite(0x1c12, 0, false, static_cast<uint8_t>(1));
//  sendSdoRead(0x1c13, 0, false, rxPDOnum);
//  sendSdoWrite(0x1c12, 1, true, static_cast<uint16_t>(0x1605) );
//  sendSdoRead(0x1c13, 1, true, rxPDOId);
}


}
