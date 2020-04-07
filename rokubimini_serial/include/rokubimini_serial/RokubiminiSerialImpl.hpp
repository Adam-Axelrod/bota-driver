/*
* RokubiminiSerialImpl.hpp
*  Created on: April, 2020
*  Author(s):  Mike Karamousadakis, Ilias Patsiaouras
* 
*  and is based on:
* 
* ForceTorqueSensor.hpp
*  Created on:   Dec 19, 2016
*  Author(s):    Christian Gehring, Vassilios Tsounis, Klajd Lika
*/

#pragma once

//! System dependencies
#include <fcntl.h>
#include <sys/types.h>
#include <termios.h>
#include <boost/thread.hpp>
#include <chrono>
#include <string>
#include <iostream>
#include <fstream>
#include <string>

//! Defines geometric/physical data types
#include <kindr/Core>

//! Device driver specific dependencies
// #include "rokubimini_serial/RokubiminiSerialImplOptions.hpp"
#include <rokubimini_serial/states.hpp>
#include <rokubimini_serial/types.hpp>

#include <rokubimini/Command.hpp>
#include <rokubimini/Reading.hpp>
#include <rokubimini/configuration/Configuration.hpp>
#include <rokubimini/calibration/SensorCalibration.hpp>
#include <rokubimini/configuration/SensorConfiguration.hpp>
#include <rokubimini/configuration/ForceTorqueFilter.hpp>

namespace rokubimini
{
namespace serial
{

union DataStatus {
  struct __attribute__((__packed__))
  {
    uint16_t app_took_too_long : 1;
    uint16_t overrange : 1;
    uint16_t invalid_measurements : 1; //saturation, short, open circuit
    uint16_t raw_measurements : 1;     // gages instead of forces
    uint16_t : 12;                     //reserved
  };
  uint16_t byte;
};

union AppOutput {
  struct __attribute__((__packed__))
  {
    DataStatus status;
    float forces[6];
    uint32_t timestamp;
    float temperature;
    //float volts;
  };
  uint8_t bytes[1];
};

union RxFrame {
  struct __attribute__((__packed__))
  {
    uint8_t header;
    AppOutput data;
    uint16_t crc16_ccitt;
  };
  uint8_t bytes[1];
};

class RokubiminiSerialImpl
{
public:
  RokubiminiSerialImpl() = delete;
  RokubiminiSerialImpl(const std::string &name, const std::string &port, const std::uint32_t &baudRate);

  ~RokubiminiSerialImpl() = default;

  //! Staryup and initialize the device. It automatically connects to
  //! the serial-port if configured to run in threaded mode
  bool startup();
  void updateRead(){};
  void updateWrite(){};

  //! Shutdown the device. It automatically shuts-down threads
  //! and disconnects from serial-port
  void shutdown();

  void setState(const uint16_t state){};
  bool waitForState(const uint16_t state) { return false; }

  //! Accessesors for device name
  std::string getName() const { return name_; }

  // Methods for all the SDOs
  bool getSerialNumber(unsigned int &serialNumber) { return false; }
  bool getForceTorqueSamplingRate(int &samplingRate) { return false; }
  bool setForceTorqueFilter(const configuration::ForceTorqueFilter &filter) { return false; }
  bool setAccelerationFilter(const unsigned int filter) { return false; }
  bool setAngularRateFilter(const unsigned int filter) { return false; }
  bool setAccelerationRange(const unsigned int range) { return false; }
  bool setAngularRateRange(const unsigned int range) { return false; }
  bool setForceTorqueOffset(const Eigen::Matrix<double, 6, 1> &forceTorqueOffset) { return false; }
  bool setSensorConfiguration(const configuration::SensorConfiguration &sensorConfiguration) { return false; }
  bool setSensorCalibration(const calibration::SensorCalibration &sensorCalibration) { return false; }

  void setCommand(const Command &command){};
  void getReading(rokubimini::Reading &reading);

private:
  bool sendCalibrationMatrixEntry(const uint8_t subId, const double entry) { return false; }

  // Mike's additions
  /************ rokubimini_interface methods **************/

  //! Connect to the Serial-over-USB port
  bool connect();
  bool connect(const std::string &port);

  //! Read a raw measurement frame from the serial-port
  bool readDevice(RxFrame &frame);

  //! Quick sensor/state testers
  bool isConnected() const;
  bool isConnecting() const;
  bool hasError() const;

  //! Retreive sensor state/status
  ConnectionState getConnectionState() const;
  ErrorState getErrorState() const;

  //! Retreive detaile error indication
  std::string getErrorString() const;

  //! Initializatin-time helper functions
  bool initSensorCommunication(bool keepConnecting);
  bool initSerialPort(const std::string &port);
  bool initCalibrations();
  uint16_t calcCrc16_x25(uint8_t *data, int len);
  uint16_t crc_ccitt_update(uint16_t crc, uint8_t data);

  //! Worker threads for managing sensor connections
  void connectionWorker();
  //! Worker threads for polling the sensors
  void pollingWorker();

  /************ rokubimini_interface methods **************/

  std::string name_;
  Reading reading_;
  Command command_;
  std::string port_;
  std::uint32_t baudRate_;
  // Mutex prohibiting simultaneous access to Serial device.
  mutable std::recursive_mutex mutex_;

  // Mike's additions
  /************ rokubimini_interface variables **************/
  /*
   *  Device USB communication inteface
   */
  // int deviceId_;
  // boost::atomic<int> productId_;
  boost::atomic<int> usbFileDescriptor_;
  boost::atomic<bool> frameSync_;
  std::ifstream usbStream_;

  uint8_t frameHeader = 0xAA;
  RxFrame frame_;

  /*
   *  Device measurements and data buffers
   */

  //! Sample time-stamp
  double timeStampSecs_;

  //! Latest low-pass filtered sample (after adjustment for calibrations)
  // Wrench wrenchFiltered_;
  //! Latest measurement sample (after adjustment for calibrations)
  // Wrench wrenchMeasured_;
  //! Latest measurement sample (after adjustment for calibrations)
  // Wrench wrenchMeasuredCompensated_;

  // boost::shared_mutex mutexWrenchMeasured_;
  // boost::shared_mutex mutexWrenchMeasuredCompensated_;

  /*
   *  Device calibrations
   */

  // bool isCalibrated_;

  // //! The offset calibration
  // WrenchRaw offsetWrenchRaw_;
  // boost::shared_mutex mutexWrenchRawOffset_;

  // //! The sensor calibration matrix
  // Matrix6D calibrationMatrix_;
  // boost::shared_mutex mutexCalibrationMatrix_;

  // //! The bias calibration
  // Wrench biasWrench_;
  // boost::shared_mutex mutexBiasWrench_;
  // //! The bias calibration
  // Wrench biasWrenchCompensated_;
  // boost::shared_mutex mutexBiasWrenchCompensated_;

  // //! The temperature compensation
  // Wrench temperatureCalibration_;
  // boost::shared_mutex mutexTemperatureCalibration_;

  /*
   *  Driver internals
   */

  //! First-order, low-pass (discrete-time IIR) filter coefficient
  // double lowPassFilterCoefficient_;
  //! Flag to indicate whether the driver should setup worker threads at startup
  bool runInThreadedMode_;
  //! If setup, the sensor polling thread will poll at this rate
  double pollingThreadUpdateRateSecs_;
  //! Flag to indicate whether time-stamps should be generated using sensor or system time
  bool useDeviceTimeStamps_;

  //! Worker thread handles
  boost::thread connectionThread_;
  boost::thread pollingThread_;

  //! Interna driver operational states
  boost::atomic<ConnectionState> connectionState_;
  boost::atomic<ErrorState> errorState_;

  //! Internal flags/indicators
  boost::atomic<bool> isRunning_;
  // boost::atomic<bool> isReceivingOffset_;

  //! Internal statistics and error counters
  unsigned long pollingSyncErrorCounter_;
  unsigned long frameReceivedCounter_;
  unsigned long frameSuccessCounter_;
  unsigned long frameCrcErrorCounter_;
  unsigned int frameSyncErrorCounter_;
  unsigned int maxFrameSyncErrorCounts_;
  /************ rokubimini_interface variables **************/
};

using RokubiminiSerialImplPtr = std::shared_ptr<RokubiminiSerialImpl>;

} // namespace serial
} // namespace rokubimini