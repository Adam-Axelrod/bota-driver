#include <rokubimini_serial/RokubiminiSerial.hpp>

#include <message_logger/message_logger.hpp>
namespace rokubimini
{
namespace serial
{
void RokubiminiSerial::startupWithCommunication()
{
  setForceTorqueFilter(configuration_.getForceTorqueFilter());
  setAccelerationFilter(configuration_.getImuAccelerationFilter());
  setAngularRateFilter(configuration_.getImuAngularRateFilter());
  setAccelerationRange(configuration_.getImuAccelerationRange());
  setAngularRateRange(configuration_.getImuAngularRateRange());
  setSensorConfiguration(configuration_.getSensorConfiguration());
  setForceTorqueOffset(configuration_.getForceTorqueOffset());
  if (configuration_.getUseCustomCalibration())
  {
    setSensorCalibration(configuration_.getSensorCalibration());
  }
  /*
  ** Print configurations of the sensor
  */
  // configuration_.printConfiguration();
  MELO_DEBUG_STREAM("Calibration Matrix of the sensor: \n"
                    << configuration_.getSensorCalibration().getCalibrationMatrix() << std::endl);

  implPtr_->startup();
}

void RokubiminiSerial::updateProcessReading()
{
  /* ATTENTION
  **
  ** All of this is rokubimini_ethercat_sdk code
  **
  */
  {
    std::lock_guard<std::recursive_mutex> lock(readingMutex_);
    implPtr_->getReading(reading_);

    // Update statusword.
    auto statusword(reading_.getStatusword());
    setStatusword(statusword);
    statuswordRequested_ = false;

    // Handle some errors here

    // Log if activated.
    // if (logger_.logIsActive()) {
    //   logger_.addDataToLog(reading_);
    // }

    // External reading callbacks.
    for (const auto& reading_cb : readingCbs_)
    {
      reading_cb.second(getName(), reading_);
    }
  }

  if (deviceIsMissing())
  {
    Statusword statusword;
    // statusword.setStateEnum(fsm::StateEnum::DeviceMissing);
    setStatusword(statusword);
  }
  else
  {
    // if (statusword_.isEmpty()) {
    //   requestAndSetStatusword();
    // }
    // if (statusword_.isEmpty()) {
    //   return;
    // }
  }

  // const fsm::StateEnum activeState = statusword_.getStateEnum();
  // if (activeState == fsm::StateEnum::NA) {
  //   MELO_WARN_STREAM("The FSM state is not available.");
  //   return;
  // }
  // stateMachine_.updateActiveState(activeState);
}

void RokubiminiSerial::updateSendStagedCommand()
{
  return;
}

void RokubiminiSerial::shutdownWithCommunication()
{
  implPtr_->shutdown();
}

bool RokubiminiSerial::deviceIsMissing() const
{
  return false;
}

bool RokubiminiSerial::getSerialNumber(unsigned int& serialNumber)
{
  return implPtr_->getSerialNumber(serialNumber);
}

bool RokubiminiSerial::getForceTorqueSamplingRate(int& samplingRate)
{
  return implPtr_->getForceTorqueSamplingRate(samplingRate);
}

bool RokubiminiSerial::setForceTorqueFilter(const configuration::ForceTorqueFilter& filter)
{
  return implPtr_->setForceTorqueFilter(filter);
}

bool RokubiminiSerial::setAccelerationFilter(const unsigned int filter)
{
  return implPtr_->setAccelerationFilter(filter);
}

bool RokubiminiSerial::setAngularRateFilter(const unsigned int filter)
{
  return implPtr_->setAngularRateFilter(filter);
}

bool RokubiminiSerial::setAccelerationRange(const unsigned int range)
{
  return implPtr_->setAccelerationRange(range);
}

bool RokubiminiSerial::setAngularRateRange(const unsigned int range)
{
  return implPtr_->setAngularRateRange(range);
}

bool RokubiminiSerial::setForceTorqueOffset(const Eigen::Matrix<double, 6, 1>& forceTorqueOffset)
{
  return implPtr_->setForceTorqueOffset(forceTorqueOffset);
}

bool RokubiminiSerial::setSensorConfiguration(const configuration::SensorConfiguration& sensorConfiguration)
{
  if (!implPtr_->setSensorConfiguration(sensorConfiguration))
  {
    return false;
  }
  getConfiguration().setSensorConfiguration(sensorConfiguration);
  return true;
}

bool RokubiminiSerial::setSensorCalibration(const calibration::SensorCalibration& sensorCalibration)
{
  if (!implPtr_->setSensorCalibration(sensorCalibration))
  {
    return false;
  }
  getConfiguration().setSensorCalibration(sensorCalibration);
  return true;
}

}  // namespace serial
}  // namespace rokubimini