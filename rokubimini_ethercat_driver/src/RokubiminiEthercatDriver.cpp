// tcan ethercat
#include <tcan_ethercat/EtherCatBus.hpp>

// anydrive ethercat
#include <rokubimini_ethercat_driver/RokubiminiEthercatDriver.hpp>

namespace rokubimini_ethercat {

struct Sensor_Data
{
  // TODO change uint32_t to float
  uint8_t Status;
  uint32_t Warnings_Errors_Fatals;
  uint64_t Timestamp;
  uint32_t Force_x;
  uint32_t Force_y;
  uint32_t Force_z;
  uint32_t Torque_x;
  uint32_t Torque_y;
  uint32_t Torque_z;
  uint8_t Force_Torque_Saturated;
  uint32_t Acceleration_x;
  uint32_t Acceleration_y;
  uint32_t Acceleration_z;
  uint8_t Acceleration_Saturated;
  uint32_t Angular_Rate_x;
  uint32_t Angular_Rate_y;
  uint32_t Angular_Rate_z;
  uint8_t Angular_Rate_Saturated;
  uint32_t Temperature;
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
    uint8_t databuffer[56];
    memcpy(&databuffer[0], datagram.getData(), datagram.getDataLength());

    // Store data
    // TODO parse uint32_t to float
    Sensor_Data data;
    readValue(&databuffer[0], 0, data.Status);
    readValue(&databuffer[0], 1, data.Warnings_Errors_Fatals);
    readValue(&databuffer[0], 5, data.Timestamp);
    readValue(&databuffer[0], 13, data.Force_x);
    readValue(&databuffer[0], 17, data.Force_y);
    readValue(&databuffer[0], 21, data.Force_z);
    readValue(&databuffer[0], 25, data.Torque_x);
    readValue(&databuffer[0], 29, data.Torque_y);
    readValue(&databuffer[0], 33, data.Torque_z);
    readValue(&databuffer[0], 37, data.Force_Torque_Saturated);
    readValue(&databuffer[0], 38, data.Acceleration_x);
    readValue(&databuffer[0], 42, data.Acceleration_y);
    readValue(&databuffer[0], 46, data.Acceleration_z);
    readValue(&databuffer[0], 50, data.Acceleration_Saturated);
    readValue(&databuffer[0], 51, data.Angular_Rate_x);
    readValue(&databuffer[0], 55, data.Angular_Rate_y);
    readValue(&databuffer[0], 59, data.Angular_Rate_z);
    readValue(&databuffer[0], 63, data.Angular_Rate_Saturated);
    readValue(&databuffer[0], 64, data.Temperature);

    std::cout << "data.Force_z: " << data.Force_z << " gauge value " << data.Warnings_Errors_Fatals << std::endl;

    kindr::WrenchD wrench;
    wrench.getForce().x() = data.Force_x;
    wrench.getForce().y() = data.Force_y;
    wrench.getForce().z() = data.Force_z;
    wrench.getTorque().x() = data.Torque_x;
    wrench.getTorque().y() = data.Torque_y;
    wrench.getTorque().z() = data.Torque_z;

    kindr::LocalAngularVelocityD angularVelocityImu;
    angularVelocityImu.x() = data.Angular_Rate_x;
    angularVelocityImu.y() = data.Angular_Rate_y;
    angularVelocityImu.z() = data.Angular_Rate_z;
    kindr::Acceleration3D linearAccelerationImu;
    linearAccelerationImu.x() = data.Acceleration_x;
    linearAccelerationImu.y() = data.Acceleration_y;
    linearAccelerationImu.z() = data.Acceleration_z; 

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
	rxDatagram.resize(8);
	rxDatagram.setZero();
	uint8_t databuffer[8];
	for (unsigned int i = 0; i < 8; i++)
		databuffer[i] = 0;
	databuffer[0] = aa;
	databuffer[4] = bb;
	memcpy(rxDatagram.data_, &databuffer[0], 16);
  return rxDatagram;
}

}
