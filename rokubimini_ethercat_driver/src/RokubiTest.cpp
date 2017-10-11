#include <signal.h>
//#include <unordered_map>

#include "tcan_ethercat/EtherCatBus.hpp"
#include "tcan_ethercat/EtherCatBusManager.hpp"

#include <rokubimini_ethercat_driver/rokubimini_ethercat_driver.hpp>


using namespace rokubimini_ethercat;

bool g_running = true;

void signal_handler(int signal) {
    g_running = false;
}


int main(int argc, char *argv[]) {
    /*if (argc != 2) {
        MELO_ERROR_STREAM("Missing port name (e.g. enp0s31f6).");
        return 0;
    }*/

    ros::Time::init();
	// Start bus and add slave to bus
    const tcan::BusOptions::Mode mode = tcan::BusOptions::Mode::Synchronous;

    signal(SIGINT, signal_handler);

    rokubimini_ethercat_driver slave(1, "Rokubimini");

    std::unique_ptr<tcan_ethercat::EtherCatBusOptions> busOptions(new tcan_ethercat::EtherCatBusOptions());
    busOptions->name_ = "enp0s31f6";//argv[1];
    busOptions->mode_ = mode;
    tcan_ethercat::EtherCatBus bus(std::move(busOptions));
    bus.addSlave(&slave);


    tcan_ethercat::EtherCatBusManager busManager;
    if (!busManager.addBus(&bus)) {
        MELO_ERROR_STREAM("Bus could not be added.");
        return 0;
    }

    if (!bus.setupCommunication()) {
        MELO_ERROR_STREAM("Bus communication could not be setup.");
        return 0;
    }


    auto nextStep = std::chrono::steady_clock::now();

    int i = 0;
    int print_counter = 0;
    int print_counter_statusword = 0;

    slave.initializeInterface();

    // Datagrams
    tcan_ethercat::EtherCatDatagram txDatagram;
    txDatagram.resize(8);
    txDatagram.setZero();
    tcan_ethercat::EtherCatDatagram rxDatagram;


    while(g_running) {
        if (mode != tcan::BusOptions::Mode::Asynchronous) {
            busManager.readMessagesSynchronous();
            busManager.sanityCheckSynchronous();

        }
        rxDatagram = slave.setOutdata();
        bus.sendMessage(1,{rxDatagram, txDatagram});



        // as an alternative, sendMessage(..) can be used, if emplacing the
        // message is not appropriate

        if (txDatagram.getData()) {
           slave.parseIndata(txDatagram);

            if(++print_counter >= 5) {
                //printf("Processdata cycle %4d\n", i++);
                // printf(" T:%"PRId64"",ecatContext_.DCtime[0]);
                //printf(", Command Data: 0x%4x, %16ld", outdata.controlword.all, outdata.desired_joint_position);
              //  printf(", Feedback Data: 0x%4x, %4d, %8d, %16ld, %16ld, %16ld", indata.statusword.all, indata.measured_motor_voltage, indata.measured_motor_current, indata.measured_motor_position, indata.measured_gear_position, indata.measured_joint_position);
                //printf("\r");
                print_counter = 0;
            }
        }


     if (mode != tcan::BusOptions::Mode::Asynchronous) {
            busManager.writeMessagesSynchronous();
        }

        nextStep += std::chrono::microseconds(1000);
        std::this_thread::sleep_until(nextStep);
    }
    return 0;
}
