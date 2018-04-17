// tcan ethercat
#include <tcan_ethercat/EtherCatBus.hpp>

// anydrive ethercat
#include <rokubimini_ethercat_driver/rokubimini_ethercat_driver.hpp>


namespace rokubimini_ethercat {

rokubimini_ethercat_driver::rokubimini_ethercat_driver(const uint16_t address, const std::string& name)
: tcan_ethercat::EtherCatSlave(address, name)
{
}

rokubimini_ethercat_driver::~rokubimini_ethercat_driver(){}

bool rokubimini_ethercat_driver::initDevice() {
    return true;
}

bool rokubimini_ethercat_driver::initializeInterface() {

  // DC Sync0
  syncDistributedClocks(false);

    return true;
}


void rokubimini_ethercat_driver::parseIndata(const tcan_ethercat::EtherCatDatagram& datagram)
{
    // Get data
    uint8_t databuffer[8];
    uint32_t hb=0, sum=0;

    memcpy(&databuffer[0], datagram.getData(), datagram.getDataLength());

    // Store data
		readValue(&databuffer[0], 0, sum);
    readValue(&databuffer[0], 4, hb);

    std::cout << "hb: " << hb << " gauge value " << sum << std::endl;


}

tcan_ethercat::EtherCatDatagram rokubimini_ethercat_driver::setOutdata()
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
