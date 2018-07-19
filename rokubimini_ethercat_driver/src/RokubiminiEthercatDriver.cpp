// tcan ethercat
#include <tcan_ethercat/EtherCatBus.hpp>

// anydrive ethercat
#include <rokubimini_ethercat_driver/RokubiminiEthercatDriver.hpp>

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
    for (int i= 0; i <68; i++)
    {
      std::cout << databuffer[i] << " ";
    }
    std::cout << "\n";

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

    std::cout << " Force_x " << data.Force_x.uinteger << std::endl;
    std::cout << " Force_y " << data.Force_y.uinteger << std::endl;
    std::cout << " Force_x " << data.Force_z.uinteger << std::endl;
    std::cout << " Torque_x " << data.Torque_x.uinteger << std::endl;
    std::cout << " Torque_y " << data.Torque_y.uinteger << std::endl;
    std::cout << " Torque_z " << data.Torque_z.uinteger << std::endl;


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

tcan_ethercat::EtherCatDatagram RokubiminiEthercatDriver::setOutdata()
{
	static uint8_t aa, bb;
	aa++;
	bb++;
	tcan_ethercat::EtherCatDatagram rxDatagram;
	rxDatagram.resize(4);
	rxDatagram.setZero();
	uint8_t databuffer[8];
	for (unsigned int i = 0; i < 8; i++)
		databuffer[i] = 0;
	databuffer[0] = 00;
	databuffer[4] = bb;
	memcpy(rxDatagram.data_, &databuffer[0], 4);
  return rxDatagram;
}

}
