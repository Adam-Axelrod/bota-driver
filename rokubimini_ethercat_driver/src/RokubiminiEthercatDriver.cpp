// tcan ethercat
#include <tcan_ethercat/EtherCatBus.hpp>

// anydrive ethercat
#include <rokubimini_ethercat_driver/RokubiminiEthercatDriver.hpp>

namespace rokubimini_ethercat {

struct Sensor_Data
{
  uint8_t Status;//:2;
  // uint8_t pad0:6;
  uint32_t Warnings_Errors_Fatals;
  uint64_t Timestamp;
  uint32_t Force_x;
  uint32_t Force_y;
  uint32_t Force_z;
  uint32_t Torque_x;
  uint32_t Torque_y;
  uint32_t Torque_z;
  uint8_t Force_Torque_Saturated;//:1;
  // uint8_t pad1:7;
  uint32_t Acceleration_x;
  uint32_t Acceleration_y;
  uint32_t Acceleration_z;
  uint8_t Acceleration_Saturated;//:3;
  // uint8_t pad2:5;
  uint32_t Angular_Rate_x;
  uint32_t Angular_Rate_y;
  uint32_t Angular_Rate_z;
  uint8_t Angular_Rate_Saturated;//:3;
  // uint8_t pad3:5;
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
  //   // Get data
  //   uint8_t databuffer[8];
  //   uint32_t hb=0, sum=0;

  //   memcpy(&databuffer[0], datagram.getData(), datagram.getDataLength());

  //   // Store data
		// readValue(&databuffer[0], 0, sum);
  //   readValue(&databuffer[0], 4, hb);

    // std::cout << "hb: " << hb << " gauge value " << sum << std::endl;

    // Get data
    uint8_t databuffer[56];
    memcpy(&databuffer[0], datagram.getData(), datagram.getDataLength());

    // Store data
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

    std::cout << "hb: " << data.Status << " gauge value " << data.Warnings_Errors_Fatals << std::endl;

    kindr::WrenchD wrench;
    wrench.getForce().x() = data.Force_x;
    wrench.getForce().y() = data.Force_y;
    wrench.getForce().z() = data.Force_z;
    wrench.getTorque().x() = data.Torque_x;
    wrench.getTorque().y() = data.Torque_y;
    wrench.getTorque().z() = data.Torque_z;

    // TODO: forward timestamp
    any_measurements::Time time;
    // time.setSeconds();
    // time.setNanoSeconds();
    time = any_measurements::Time::Now();


    boost::shared_lock<boost::shared_mutex> lock{mutexWrenchMeasured_};
    wrenchMeasured_.time_ = time;
    wrenchMeasured_.wrench_ = wrench;
}

void RokubiminiEthercatDriver::getWrench(any_measurements::Wrench& wrench)
{
  boost::shared_lock<boost::shared_mutex> lock{mutexWrenchMeasured_};
  wrench = wrenchMeasured_;
}

/*!
     * Send a writing SDO.
     * @param index          Index of the SDO.
     * @param subindex       Sub-index of the SDO.
     * @param completeAccess Access all sub-inidices at once.
     * @param value          Value to write.
     * @return True if successful.
     */
// template <typename Value>
// bool sendSdoWrite(const uint16_t index, const uint8_t subindex, const bool completeAccess, const Value value);

 /*!
     * Send a reading SDO.
     * @param index          Index of the SDO.
     * @param subindex       Sub-index of the SDO.
     * @param completeAccess Access all sub-inidices at once.
     * @param value          Return argument, will contain the value which was read.
     * @return True if successful.
     */
// template <typename Value>
// bool sendSdoRead(const uint16_t index, const uint8_t subindex, const bool completeAccess, Value& value);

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
