#ifndef __ROKUBIMINI_ETHERCAT_DRIVER_HPP__
#define __ROKUBIMINI_ETHERCAT_DRIVER_HPP__


// tcan ethercat
#include <tcan_ethercat/EtherCatSlave.hpp>



namespace rokubimini_ethercat {


class rokubimini_ethercat_driver : public tcan_ethercat::EtherCatSlave {
 public:
    rokubimini_ethercat_driver(const uint16_t address, const std::string& name);
    ~rokubimini_ethercat_driver();

    bool initDevice();
    bool initializeInterface();
    void parseIndata(const tcan_ethercat::EtherCatDatagram& datagram);
    tcan_ethercat::EtherCatDatagram setOutdata();

 private:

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


#endif
