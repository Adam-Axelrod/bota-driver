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

//! System dependencies
#include <stdint.h>
#include <stdlib.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <cerrno>
#include <fstream>
#include <functional>
#include <thread>

#include <asm/ioctls.h>
#include <linux/serial.h>
#include <sys/ioctl.h>
#include <iostream>
#include <fstream>
#include <string>

#include "ros/ros.h"
//! Library dependencies
#include <message_logger/message_logger.hpp>

//! Class header file
#include <rokubimini_serial/RokubiminiSerialImpl.hpp>

namespace rokubimini
{
  namespace serial
  {
    RokubiminiSerialImpl::RokubiminiSerialImpl(const std::string &name,
                                               const std::string &port,
                                               const std::uint32_t &baudRate) : name_(name),
                                                                                port_(port),
                                                                                baudRate_(baudRate),
                                                                                usbFileDescriptor_{-1},
                                                                                frameSync_{false},
                                                                                usbStream_{NULL},
                                                                                timeStampSecs_(0.0),
                                                                                runInThreadedMode_(true),
                                                                                pollingThreadUpdateRateSecs_(0.0025),
                                                                                useDeviceTimeStamps_(false),
                                                                                connectionThread_(),
                                                                                pollingThread_(),
                                                                                connectionState_(ConnectionState::DISCONNECTED),
                                                                                errorState_(ErrorState::NO_ERROR),
                                                                                isRunning_{true},
                                                                                pollingSyncErrorCounter_(0),
                                                                                frameReceivedCounter_(0),
                                                                                frameSuccessCounter_(0),
                                                                                frameCrcErrorCounter_(0),
                                                                                frameSyncErrorCounter_(0),
                                                                                maxFrameSyncErrorCounts_(10000)
    {
      std::cout << "Port is: " << port_ << " and baudrate: " << baudRate_ << std::endl;
      ros::Time::init();
    }

    bool RokubiminiSerialImpl::startup()
    {
      MELO_INFO("[ForceTorqueSensor::%s] Attempting to start-up device.", name_.c_str());

      // Step.1 Initialize driver internals
      // TODO

      // Step.2 Load calibrations from file
      // Done through loadSetup() from Manager.
      // if (!initCalibrations())
      // {
      //   std::string error = getErrorString();
      //   MELO_ERROR("[ForceTorqueSensor::%s] Calibrations not found. Error = '%s'.", name_.c_str(), error.c_str());
      // }
      // else
      // {
      //   MELO_INFO("[ForceTorqueSensor::%s] Sensor is calibrated.", name_.c_str());
      // }

      // Step.3 Connect to serial port
      if (connect())
      {
        MELO_INFO("[ForceTorqueSensor::%s] Start-up successful.", name_.c_str());

        // Step.4 Start the polling thread if driver is to run in threaded mode and if
        // the polling thread is not already running
        if (runInThreadedMode_ && !pollingThread_.joinable())
        {
          MELO_INFO("[ForceTorqueSensor::%s] Launching polling thread.", name_.c_str());
          pollingThread_ = boost::thread{&RokubiminiSerialImpl::pollingWorker, this};
        }
      }
      else
      {
        MELO_ERROR_STREAM("[ForceTorqueSensor] Could not establish connection with device. Start-up failed.");
        return false;
      }

      return true;
    }

    void RokubiminiSerialImpl::shutdown()
    {
      MELO_INFO("[ForceTorqueSensor::%s] Driver will attempt to shut-down", name_.c_str());

      // Signal for termination (all background thread)
      isRunning_ = false;

      // Shutdown the connection thread if running
      if (runInThreadedMode_ && connectionThread_.joinable())
      {
        connectionThread_.join();
      }

      // Shutdown the polling thread if running
      if (runInThreadedMode_ && pollingThread_.joinable())
      {
        pollingThread_.join();
      }

      // Close the serial-port file descriptior
      if (usbFileDescriptor_ != -1)
      {
        MELO_INFO("[ForceTorqueSensor::%s] Closing Serial Communication", name_.c_str());
        close(usbFileDescriptor_);
      }

      MELO_INFO("[ForceTorqueSensor::%s] Shut-down successful", name_.c_str());
    }

    bool RokubiminiSerialImpl::connect()
    {
      // Abort attempt if the driver is already in the process of connecting
      if (connectionState_ == ConnectionState::ISCONNECTING)
      {
        return false;
      }
      else
      {
        connectionState_ = ConnectionState::ISCONNECTING;
      }

      // Close the file descriptor if it was already open
      if (usbFileDescriptor_ != -1)
      {
        close(usbFileDescriptor_);
        usbFileDescriptor_ = -1;
      }

      // Reset error counters and error state
      frameReceivedCounter_ = 0;
      frameSuccessCounter_ = 0;
      frameCrcErrorCounter_ = 0;
      frameSyncErrorCounter_ = 0;
      errorState_ = ErrorState::NO_ERROR;

      // Check if the driver is set to run in threaded mode
      if (!runInThreadedMode_)
      {
        return initSensorCommunication(false);
      }
      else
      {
        // Start the connection thread
        connectionThread_ = boost::thread{&RokubiminiSerialImpl::connectionWorker, this};
      }

      return true;
    }

    bool RokubiminiSerialImpl::connect(const std::string &port)
    {
      port_ = port;
      return connect();
    }

    bool RokubiminiSerialImpl::readDevice(RxFrame &frame)
    {
      while (errorState_ == ErrorState::NO_ERROR && isRunning_)
      {
        /* read the next available byte and check if is the header 
     * make sure to unget it after. emulating peek. Using static
     * variable for the sync flag will preserve status of sync
     * between calls */
        while (!frameSync_)
        {
          uint8_t possible_header;
          /* read bytes 1 by 1 to find the header */
          usbStream_.read((char *)&possible_header, sizeof(possible_header));
          if (possible_header == frameHeader)
          {
            /* read the remaining frame to make check also CRC */
            usbStream_.read((char *)&frame.bytes[sizeof(frame.header)], sizeof(frame) - sizeof(frame.header));
            if (frame.crc16_ccitt == calcCrc16_x25(frame.data.bytes, sizeof(frame.data)))
            {
              MELO_INFO("Frame synced with 0x%X header", frameHeader);
              frameSync_ = true;
            }
            else
            {
              /* if there is a frame that included the header 0xAA in
           * a fixed position. Could be the above checking mechanism
           * will get stuck because will find the wrong value as header 
           * then will remove from the buffer n bytes where n the size
           * of the frame and then will find again exactly the same 
           * situation the wrong header. So we read on extra byte to make
           * sure next time will start from the position that is size of frame
           * plus 1. It works */
              char dummy;
              usbStream_.read((char *)&dummy, sizeof(dummy));
              MELO_WARN("Skipping incomplete frame");
            }
          }
        }
        /* Read the sensor measurements frame assuming that is alligned with the RX buffer */
        try
        {
          usbStream_.read((char *)frame.bytes, sizeof(frame));
        }
        catch (std::exception &e)
        {
          MELO_ERROR("[ForceTorqueSensor::%s] Error while reading a packet, %s", name_.c_str(), e.what());
          errorState_ = ErrorState::PACKET_READING_ERROR;
          return false;
        }

        /* Check if the frame is still alligned, otherwise exit */
        if (frame.header != frameHeader)
        {
          frameSync_ = false;
          //char buf[200];
          //usbStream_.read(buf, 1); //consume the peeked charachters
          //MELO_WARN(buf);
          /* keep some statistics */
          if (++frameSyncErrorCounter_ >= maxFrameSyncErrorCounts_)
          {
            MELO_WARN("[ForceTorqueSensor::%s] Reached max syncing errors. Disconnecting sensor.", name_.c_str());
            errorState_ = ErrorState::SYNC_ERROR;
            connectionState_ = ConnectionState::DISCONNECTED;
          }
          return false;
        }
        // Read and check CRC 16-bit
        try
        {
          uint16_t crcReceived = frame.crc16_ccitt;
          uint16_t crcComputed = calcCrc16_x25(frame.data.bytes, sizeof(frame.data));
          if (crcReceived != crcComputed)
          {
            frameCrcErrorCounter_++;
            MELO_WARN("CRC missmatch received: 0x%04x calculated: 0x%04x", crcReceived, crcComputed);
            return false;
          }
        }
        catch (std::exception &e)
        {
          MELO_ERROR("[ForceTorqueSensor::%s] Error while reading a packet, %s", name_.c_str(), e.what());
          errorState_ = ErrorState::PACKET_READING_ERROR;
          return false;
        }

        if (frame.data.status.app_took_too_long)
        {
          MELO_WARN("[ForceTorqueSensor::%s] Warning force sensor is skipping measurements, Increase sinc length", name_.c_str());
        }
        if (frame.data.status.overrange)
        {
          MELO_WARN("[ForceTorqueSensor::%s] Warning measuring range exceeded", name_.c_str());
        }
        if (frame.data.status.invalid_measurements)
        {
          MELO_ERROR("[ForceTorqueSensor::%s] Warning force torque measurements are invalid, Permanent damage may occur", name_.c_str());
        }
        if (frame.data.status.raw_measurements)
        {
          MELO_WARN_THROTTLE(1.0, "[ForceTorqueSensor::%s] Warning raw force torque measurements from gages", name_.c_str());
        }

        // sample.getForce().x() = frame.data.forces[0];
        // sample.getForce().y() = frame.data.forces[1];
        // sample.getForce().z() = frame.data.forces[2];
        // sample.getTorque().x() = frame.data.forces[3];
        // sample.getTorque().y() = frame.data.forces[4];
        // sample.getTorque().z() = frame.data.forces[5];

        // tempCount = frame.data.temperature;
        // timeStamp = frame.data.timestamp;
        frameSuccessCounter_++;
        return true;
      }

      // This point should not be reached
      return false;
    }

    bool RokubiminiSerialImpl::isConnected() const
    {
      return (connectionState_ == ConnectionState::CONNECTED);
    }

    bool RokubiminiSerialImpl::isConnecting() const
    {
      return (connectionState_ == ConnectionState::ISCONNECTING);
    }

    bool RokubiminiSerialImpl::hasError() const
    {
      return (errorState_ != ErrorState::NO_ERROR);
    }

    ConnectionState RokubiminiSerialImpl::getConnectionState() const
    {
      return connectionState_;
    }

    ErrorState RokubiminiSerialImpl::getErrorState() const
    {
      return errorState_;
    }

    std::string RokubiminiSerialImpl::getErrorString() const
    {
      switch (errorState_)
      {
      case ErrorState::NO_ERROR:
        return std::string{"No Error"};

      case ErrorState::OFFSET_ERROR:
        return std::string{"Offset Error"};

      case ErrorState::CALIBRATION_ERROR:
        return std::string{"Calibration Error"};

      case ErrorState::PACKET_READING_ERROR:
        return std::string{"Packet Reading Error"};

      case ErrorState::SYNC_ERROR:
        return std::string{"Sync Error"};

      default:
        return std::string{"Undefined"};
      }

      return std::string{"No Error"};
    }

    bool RokubiminiSerialImpl::initSensorCommunication(bool keepConnecting)
    {
      MELO_INFO("[ForceTorqueSensor::%s] Initializing serial-port at: %s", name_.c_str(), port_.c_str());

      // Block, continuously trying to connect to the serial-port, until
      // signaled to stop or connection is established
      bool connected;
      do
      {
        connected = initSerialPort(port_);
        std::this_thread::sleep_for(std::chrono::microseconds(100000));
      } while (isRunning_ && keepConnecting && !connected);

      if (!isRunning_)
      {
        // connection process was cancelled from somewhere else
        MELO_ERROR("[ForceTorqueSensor::%s] Sensor is disconnected.", name_.c_str());
        connectionState_ = ConnectionState::DISCONNECTED;
        return false;
      }

      connectionState_ = ConnectionState::CONNECTED;
      return true;
    }

    bool RokubiminiSerialImpl::initSerialPort(const std::string &port)
    {
      // int flags;
      termios newtio;
      struct serial_struct ser_info;

      // Open the Serial Port
      usbFileDescriptor_ = open(port.c_str(), O_RDONLY | O_NOCTTY);
      if (usbFileDescriptor_ < 0)
      {
        MELO_ERROR("[ForceTorqueSensor::%s] Failed to open serial-port: '%s'", name_.c_str(), port.c_str());
        return false;
      }

      // Get the Serial Descriptor Flags
      if (tcgetattr(usbFileDescriptor_, &newtio) < 0)
      {
        MELO_ERROR("[ForceTorqueSensor::%s] Failed to get connection attributes.", name_.c_str());
        return false;
      }

      // Set the Serial Speed
      cfsetispeed(&newtio, B500000);
      cfsetospeed(&newtio, B500000);
      cfmakeraw(&newtio);

      // Set the Serial Connection Attributes (SCA)
      if (tcsetattr(usbFileDescriptor_, TCSAFLUSH, &newtio) < 0)
      {
        MELO_ERROR("[ForceTorqueSensor::%s] Failed to set connection attributes.", name_.c_str());
        return false;
      }

      // Flush the input and output streams
      if (tcflush(usbFileDescriptor_, TCIOFLUSH) < 0)
      {
        MELO_ERROR("[ForceTorqueSensor::%s] Failed to flush the input and output streams.", name_.c_str());
        return false;
      }

      // Enable linux FTDI low latency mode
      ioctl(usbFileDescriptor_, TIOCGSERIAL, &ser_info);
      ser_info.flags |= ASYNC_LOW_LATENCY;
      ioctl(usbFileDescriptor_, TIOCSSERIAL, &ser_info);

      // Get the Serial Descriptor Flags
      if (fcntl(usbFileDescriptor_, F_GETFL) < 0)
      {
        MELO_ERROR("[ForceTorqueSensor::%s] Failed to set the descriptor flags.", name_.c_str());
        return false;
      }

      // create a std stream to read from device
      usbStream_.open(port.c_str(), std::ifstream::in);
      //usbStream_.rdbuf()->pubsetbuf(Buffer, N);

      // wait another second to get measurements
      std::this_thread::sleep_for(std::chrono::seconds(1));
      return true;
    }

    bool RokubiminiSerialImpl::initCalibrations()
    {
      bool ret = true;

      // if (!isCalibrated_)
      // {
      // if (this->configuration_.getSensorCalibration().getCalibrationMatrix() == Eigen::Matrix<double, 6, 6>::Zero()) // TODO
      // {
      //   // const auto matrix = Eigen::Matrix<double, 6, 6>::Identity();
      //   // this->configuration_.getSensorCalibration().setCalibrationMatrix(matrix);
      //   errorState_ = ErrorState::CALIBRATION_ERROR;
      //   ret = false;
      // }

      // if (this->configuration_.getForceTorqueOffset() == Eigen::Matrix<double, 6, 1>::Zero()) // TODO
      // {
      //   errorState_ = ErrorState::OFFSET_ERROR;
      //   ret = false;
      // }

      // if (!this->loadBiasWrenchFromFile(biasWrenchCalibrationsFile_)) // TODO
      // {
      //   biasWrench_.setZero();
      // }
      // }

      return ret;
    }

    inline uint16_t RokubiminiSerialImpl::calcCrc16_x25(uint8_t *data, int len)
    {
      uint16_t crc = 0xFFFF;
      while (len--)
        crc = crc_ccitt_update(crc, *data++);
      return ~crc;
    }

    uint16_t RokubiminiSerialImpl::crc_ccitt_update(uint16_t crc, uint8_t data)
    {
#define lo8(x) ((x)&0xFF)
#define hi8(x) (((x) >> 8) & 0xFF)
      data ^= lo8(crc);
      data ^= data << 4;

      return ((((uint16_t)data << 8) | hi8(crc)) ^ (uint8_t)(data >> 4) ^ ((uint16_t)data << 3));
    }

    void RokubiminiSerialImpl::connectionWorker()
    {
      initSensorCommunication(true);
    }

    int tempFlag = 1;
    void RokubiminiSerialImpl::pollingWorker()
    {
      // Configure the scheduling policy for the pollin gthread
      int priority = 99;
      sched_param params;
      params.sched_priority = priority;
      if (sched_setscheduler(getpid(), SCHED_FIFO, &params) != 0)
      {
        MELO_WARN("[ForceTorqueSensor::%s] Failed to set thread priority to %d: %s.", name_.c_str(), priority, std::strerror(errno));
      }

      // Wait for connection to be established before starting to poll
      usleep(100000);
      if (!isConnected())
      {
        while (!isConnected() && isRunning_)
        {
          usleep(1000);
          MELO_WARN_THROTTLE(4.0, "[ForceTorqueSensor::%s] Polling thread waiting for connection. ", name_.c_str());
        }
      }
      // Declare and initialize buffers
      // Wrench receviedWrenchRaw;
      // WrenchRaw offsetWrenchRaw;
      // Wrench measuredWrenchRaw;
      // Wrench tempInit;
      // Wrench tempComp;
      // Wrench measuredWrench;
      // Wrench filteredWrench;
      // Wrench biasWrench;
      double timeStamp = 0.0;
      // unsigned int deviceTimeStamp = 0;
      // unsigned int deviceId = 0;
      // unsigned int tempRaw = 0;

      // Variables for timing
      const double updateRateHz = 1.0 / pollingThreadUpdateRateSecs_;
      struct timespec tnow, tloop, tduration;
      bool runProcessing = true;
      unsigned long loopCounter = 0;
      pollingSyncErrorCounter_ = 0;

      // Initialize timers
      // NOTE: tnow is always measured from the clock, while tloop is incremented
      // according to the sampling rate. If they are different at each loop iteration
      // then processing might be slow, causing sensor polling to be of the
      // synchronization

      clock_gettime(CLOCK_MONOTONIC_RAW, &tnow);
      tloop = tnow;
      tduration.tv_sec = 0;
      tduration.tv_nsec = 0;

      // Start sensor polling
      while (isRunning_)
      {
        // Measure loop periodicity
        //    temp = tperiod;
        //    clock_gettime(CLOCK_MONOTONIC_RAW, &tperiod);
        //    tperiod.tv_nsec -= temp.tv_nsec;
        //    tperiod.tv_sec -= temp.tv_sec;

        // Check if loop is out of synchronization
        double timeDelta = (double)(tduration.tv_sec) + (double)(tduration.tv_nsec) * 1e-9;
        if (fabs(timeDelta) > 5e-3)
        {
          pollingSyncErrorCounter_++;
          MELO_WARN("[ForceTorqueSensor::%s] Polling is out of sync! TimeDelta=%f", name_.c_str(), timeDelta);
        }

        // Poll the serial device, skipping processing in current iteration if no valid data has been received
        RxFrame frame;
        (this->readDevice(frame)) ? (runProcessing = true) : (runProcessing = false);

        // TODO: check if PID of sent data and PID configured match
        // We have to check the connection again because readDevice() may have signalled to disconnect
        // if too many communication errors occurred
        if (connectionState_ == ConnectionState::CONNECTED && runProcessing)
        {
          // Run processing steps:
          /* 1. Correct for device-specific offset calibrations */
          // Wrench OffsetWrenchRaw_(offsetWrenchRaw_.getVector().cast<double>());

          // measuredWrenchRaw = receviedWrenchRaw - OffsetWrenchRaw_;

          /* 2. Multiply with calibration matrix */
          // measuredWrench = Wrench(calibrationMatrix_ * measuredWrenchRaw.getVector().cast<double>());
          // MELO_WARN_THROTTLE_STREAM(0.1,"\n\nMatrix:\n" << calibrationMatrix_);
          /* 3. Correct for system-specific biases */
          // measuredWrench -= biasWrench_;
          /* 4. Perform low-pass filtering */
          // filteredWrench = measuredWrench * lowPassFilterCoefficient_ + filteredWrench * (1.0 - lowPassFilterCoefficient_);

          /* 5. Set the time-stamp */
          if (useDeviceTimeStamps_)
          {
            timeStamp = (double)frame.data.timestamp * 1e-6;
          }
          else
          {
            timeStamp = static_cast<double>(tnow.tv_sec) + 1.0e-9 * static_cast<double>(tnow.tv_nsec);
          }
          // Store the final measurement into the primary buffer
          {
            std::lock_guard<std::recursive_mutex> lock(mutex_);
            // boost::unique_lock<boost::shared_mutex> lock{mutexWrenchMeasured_};
            frame_ = frame;
            // wrenchMeasured_ = measuredWrench;
            // wrenchFiltered_ = filteredWrench;
            timeStampSecs_ = timeStamp;
          }
        }

        // Measure loop duration
        clock_gettime(CLOCK_MONOTONIC_RAW, &tduration);
        tduration.tv_nsec -= tnow.tv_nsec;
        tduration.tv_sec -= tnow.tv_sec;

        // Increment the time predicted time of the loop
        tloop.tv_nsec += (int)(1e+9 / (double)(updateRateHz)) - tduration.tv_nsec;
        tloop.tv_sec += (int)(tloop.tv_nsec * 1e-9) - tduration.tv_sec;
        tloop.tv_nsec = tloop.tv_nsec % 1000000000;

        // Sleep to implement cyclic polling
        clock_nanosleep(CLOCK_MONOTONIC_RAW, TIMER_ABSTIME, &tloop, NULL);

        // Measure the current absolute time
        clock_gettime(CLOCK_MONOTONIC_RAW, &tnow);
        loopCounter++;
      }

      // Show error statistics if errors have been detected
      if ((pollingSyncErrorCounter_ > 0) || (frameSyncErrorCounter_ > 0) || (frameCrcErrorCounter_ > 0))
      {
        MELO_WARN("[ForceTorqueSensor::%s] Sensor polling thread error report:", name_.c_str());
        MELO_WARN("[ForceTorqueSensor::%s]   Total iterations:    %lu", name_.c_str(), loopCounter);
        MELO_WARN("[ForceTorqueSensor::%s]   Frames received:     %lu, (%f%%)", name_.c_str(), frameReceivedCounter_,
                  100.0 * ((double)frameReceivedCounter_ / (double)loopCounter));
        MELO_WARN("[ForceTorqueSensor::%s]   Correct frames:      %lu, (%f%%)", name_.c_str(), frameSuccessCounter_,
                  100.0 * ((double)frameSuccessCounter_ / (double)frameReceivedCounter_));
        MELO_WARN("[ForceTorqueSensor::%s]   Polling sync errors: %lu, (%f%%)", name_.c_str(), pollingSyncErrorCounter_,
                  100.0 * ((double)pollingSyncErrorCounter_ / (double)loopCounter));
        MELO_WARN("[ForceTorqueSensor::%s]   Frame CRC errors:    %lu, (%f%%)", name_.c_str(), frameCrcErrorCounter_,
                  100.0 * ((double)frameCrcErrorCounter_ / (double)frameReceivedCounter_));
        MELO_WARN("[ForceTorqueSensor::%s]   Frame sync errors:   %d", name_.c_str(), frameSyncErrorCounter_);
      }
    }

    void RokubiminiSerialImpl::getReading(rokubimini::Reading &reading)
    {
      if (isConnected())
      {
        // My implementation: Ilias please review/change at your will
        {
          std::lock_guard<std::recursive_mutex> lock(mutex_);

          const auto &stamp = any_measurements::Time::NowWallClock();

          serialImplReading_.getWrench().time_ = stamp;
          serialImplReading_.getWrench().wrench_.getForce().x() = frame_.data.forces[0];
          serialImplReading_.getWrench().wrench_.getForce().y() = frame_.data.forces[1];
          serialImplReading_.getWrench().wrench_.getForce().z() = frame_.data.forces[2];
          serialImplReading_.getWrench().wrench_.getTorque().x() = frame_.data.forces[3];
          serialImplReading_.getWrench().wrench_.getTorque().y() = frame_.data.forces[4];
          serialImplReading_.getWrench().wrench_.getTorque().z() = frame_.data.forces[5];

          serialImplReading_.getImu().time_ = stamp;
          // serialImplReading_.getImu().angularVelocity_.x() = frame_.data.imu[0];
          // serialImplReading_.getImu().angularVelocity_.y() = frame_.data.imu[1];
          // serialImplReading_.getImu().angularVelocity_.z() = frame_.data.imu[2];
          // serialImplReading_.getImu().linearAcceleration_.x() = frame_.data.imu[3];
          // serialImplReading_.getImu().linearAcceleration_.y() = frame_.data.imu[4];
          // serialImplReading_.getImu().linearAcceleration_.z() = frame_.data.imu[5];

          // serialImplReading_.setStatusword(Statusword(txPdoA.warningsErrorsFatals_));
          reading = serialImplReading_;
        }
      }
      else if (!isConnecting())
      {
        MELO_WARN_STREAM("[ForceTorqueSensorDriver] Attempting to re-connecting sensor: " << name_);
        if (!connect())
        {
          MELO_ERROR_STREAM("[ForceTorqueSensorDriver] Could not connect sensor: " << name_);
        }
      }
    }

  } // namespace serial
} // namespace rokubimini