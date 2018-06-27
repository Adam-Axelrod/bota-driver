#pragma once

// tcan ethercat
#include <tcan_ethercat/EtherCatSlave.hpp>
#include <any_measurements_ros/any_measurements_ros.hpp>

#include <boost/thread.hpp>

namespace rokubimini_ethercat {

class RokubiminiEthercatDriver : public tcan_ethercat::EtherCatSlave {
 public:
    RokubiminiEthercatDriver(const uint16_t address, const std::string& name);
    ~RokubiminiEthercatDriver() override = default;

    bool initDevice() override;
    bool initializeInterface() override;
    void parseIndata(const tcan_ethercat::EtherCatDatagram& datagram);
    tcan_ethercat::EtherCatDatagram setOutdata();

      //! Retreive the latest sensor measurement
    void getWrench(any_measurements::Wrench& wrench) const;
    void getImu(any_measurements::ImuWithCovariance& imu) const;

 private:

 protected:
  //! Latest measurement sample (after adjustment for calibrations)
  any_measurements::Wrench wrenchMeasured_;
  mutable std::mutex mutexWrenchMeasured_;

  any_measurements::ImuWithCovariance imuMeasured_;
  mutable std::mutex mutexImuMeasured_;

};

template <typename Value>
void readValue(const uint8_t* data, const uint16_t pos, Value& value) {
  value = 0;
  const uint16_t len = sizeof(Value);
  for (uint16_t i = 0; i < len; i++) {
    value |= (static_cast<Value>(data[pos+i]) << i*8);
  }
}

} // tcan_example
