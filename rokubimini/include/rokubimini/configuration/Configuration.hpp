#pragma once

#include <climits>
#include <mutex>
#include <string>

#include <yaml_tools/YamlNode.hpp>

#include <rokubimini/calibration/SensorCalibration.hpp>
#include <rokubimini/configuration/SensorConfiguration.hpp>
#include <rokubimini/configuration/ForceTorqueFilter.hpp>
#include <Eigen/Core>

namespace rokubimini
{
  namespace configuration
  {
    /**
     * @class Configuration
     * 
     * @brief Class holding the configuration of the sensor.
     * 
    */
    class Configuration
    {
    public:
      /**
       * @fn Configuration()
       * 
       * @brief Default constructor.
       * 
      */
      Configuration() = default;

      /**
       * @fn Configuration(const Configuration &other)
       * 
       * @brief Copy constructor.
       * @param other The other configuration to copy from.
      */
      Configuration(const Configuration &other);
      virtual ~Configuration() = default;

      /**
       * @fn Configuration &operator=(const Configuration &other)
       * 
       * @brief Assignment operator for Configuration.
       * 
      */
      Configuration &operator=(const Configuration &other);

      /**
       * @fn void fromFile(const std::string &path)
       * 
       * @brief Fetches the Configuration from file.
       * @param path The path to the file.
       * 
      */
      void fromFile(const std::string &path);

      /**
       * @fn void setSetReadingToNanOnDisconnect(const bool setReadingToNanOnDisconnect)
       * 
       * @brief Sets the \a setReadingToNanOnDisconnect variable.
       * @param setReadingToNanOnDisconnect The value to set.
       * 
      */
      void setSetReadingToNanOnDisconnect(const bool setReadingToNanOnDisconnect);

      /**
       * @fn bool getSetReadingToNanOnDisconnect() const
       * 
       * @brief Gets the \a setReadingToNanOnDisconnect variable.
       * @return The \a setReadingToNanOnDisconnect value.
       * 
      */

      bool getSetReadingToNanOnDisconnect() const;
      
      /**
       * @fn void setMaxCommandAge(const double maxCommandAge)
       * 
       * @brief Sets the \a maxCommandAge variable.
       * @param maxCommandAge The value to set.
       * 
      */
      void setMaxCommandAge(const double maxCommandAge);
      
      /**
       * @fn double getMaxCommandAge() const
       * 
       * @brief Gets the \a maxCommandAge variable.
       * @return The value of \a maxCommandAge to get.
       * 
      */
      double getMaxCommandAge() const;
      
      /**
       * @fn void setAutoStageLastCommand(const bool keepSendingLastCommand)
       * 
       * @brief Sets the \a autoStageLastCommand variable.
       * @param keepSendingLastCommand The value to set.
       * 
      */
      void setAutoStageLastCommand(const bool keepSendingLastCommand);

      /**
       * @fn bool getAutoStageLastCommand() const
       * 
       * @brief Gets the \a autoStageLastCommand variable.
       * @return The value of \a autoStageLastCommand to get.
       * 
      */
      bool getAutoStageLastCommand() const;

      /**
       * @fn void setForceTorqueFilter(const ForceTorqueFilter &forceTorqueFilter)
       * 
       * @brief Sets the \a forceTorqueFilter variable.
       * @param forceTorqueFilter The value to set.
       * 
      */
      void setForceTorqueFilter(const ForceTorqueFilter &forceTorqueFilter);

      /**
       * @fn const ForceTorqueFilter &getForceTorqueFilter() const
       * 
       * @brief Gets the \a forceTorqueFilter variable.
       * @return The value of \a forceTorqueFilter to get.
       * 
      */
      const ForceTorqueFilter &getForceTorqueFilter() const;

      /**
       * @fn void setForceTorqueOffset(const Eigen::Matrix<double, 6, 1> &forceTorqueOffset)
       * 
       * @brief Sets the \a forceTorqueOffset variable.
       * @param forceTorqueOffset The value to set.
       * 
      */
      void setForceTorqueOffset(const Eigen::Matrix<double, 6, 1> &forceTorqueOffset);
      
      /**
       * @fn const Eigen::Matrix<double, 6, 1> &getForceTorqueOffset() const
       * 
       * @brief Gets the \a forceTorqueOffset variable.
       * @return The value of \a forceTorqueOffset to get.
       * 
      */
      const Eigen::Matrix<double, 6, 1> &getForceTorqueOffset() const;

      /**
       * @fn void setUseCustomCalibration(const bool useCustomCalibration)
       * 
       * @brief Sets the \a useCustomCalibration variable.
       * @param useCustomCalibration The value to set.
       * 
      */
      void setUseCustomCalibration(const bool useCustomCalibration);
      
      /**
       * @fn bool getUseCustomCalibration() const
       * 
       * @brief Gets the \a useCustomCalibration variable.
       * @return The value of \a useCustomCalibration to get.
       * 
      */
      bool getUseCustomCalibration() const;

      /**
       * @fn void setSensorConfiguration(const SensorConfiguration &sensorConfiguration)
       * 
       * @brief Sets the \a sensorConfiguration variable.
       * @param sensorConfiguration The value to set.
       * 
      */
      void setSensorConfiguration(const SensorConfiguration &sensorConfiguration);
      
      /**
       * @fn const SensorConfiguration &getSensorConfiguration() const
       * 
       * @brief Gets the \a sensorConfiguration variable.
       * @return The value of \a sensorConfiguration to get.
       * 
      */
      const SensorConfiguration &getSensorConfiguration() const;

      /**
       * @fn void setSensorCalibration(const calibration::SensorCalibration &sensorCalibration)
       * 
       * @brief Sets the \a sensorCalibration variable.
       * @param sensorCalibration The value to set.
       * 
      */
      void setSensorCalibration(const calibration::SensorCalibration &sensorCalibration);
      
      /**
       * @fn const calibration::SensorCalibration &getSensorCalibration() const
       * 
       * @brief Gets the \a sensorCalibration variable.
       * @return The value of \a sensorCalibration to get.
       * 
      */
      const calibration::SensorCalibration &getSensorCalibration() const;

      /**
       * @fn void setImuAccelerationFilter(const unsigned int imuAccelerationFilter)
       * 
       * @brief Sets the \a imuAccelerationFilter variable.
       * @param imuAccelerationFilter The value to set.
       * 
      */
      void setImuAccelerationFilter(const unsigned int imuAccelerationFilter);
      
      /**
       * @fn unsigned int getImuAngularRateFilter() const
       * 
       * @brief Gets the \a imuAccelerationFilter variable.
       * @return The value of \a imuAccelerationFilter to get.
       * 
      */
      unsigned int getImuAccelerationFilter() const;
      
      /**
       * @fn void setImuAngularRateFilter(const unsigned int imuAngularRateFilter)
       * 
       * @brief Sets the \a imuAngularRateFilter variable.
       * @param imuAngularRateFilter The value to set.
       * 
      */
      void setImuAngularRateFilter(const unsigned int imuAngularRateFilter);
      
      /**
       * @fn unsigned int getImuAngularRateFilter() const
       * 
       * @brief Gets the \a imuAngularRateFilter variable.
       * @return The value of \a imuAngularRateFilter to get.
       * 
      */
      unsigned int getImuAngularRateFilter() const;

      /**
       * @fn void setImuAccelerationRange(const uint8_t imuAccelerationRange)
       * 
       * @brief Sets the \a imuAccelerationRange variable.
       * @param imuAccelerationRange The value to set.
       * 
      */
      void setImuAccelerationRange(const uint8_t imuAccelerationRange);
      
      /**
       * @fn uint8_t getImuAccelerationRange() const
       * 
       * @brief Gets the \a imuAccelerationRange variable.
       * @return The value of \a imuAccelerationRange to get.
       * 
      */
      uint8_t getImuAccelerationRange() const;
      
      /**
       * @fn void setImuAngularRateRange(const uint8_t imuAngularRateRange)
       * 
       * @brief Sets the \a imuAngularRateRange variable.
       * @param imuAngularRateRange The value to set.
       * 
      */
      void setImuAngularRateRange(const uint8_t imuAngularRateRange);
      
      /**
       * @fn uint8_t getImuAngularRateRange() const
       * 
       * @brief Gets the \a imuAngularRateRange variable.
       * @return The value of \a imuAngularRateRange to get.
       * 
      */
      uint8_t getImuAngularRateRange() const;

      /**
       * @fn void printConfiguration() const
       * 
       * @brief Prints the existing Configuration.
       * 
      */
      void printConfiguration() const;

    protected:
      /**
       * @var mutable std::recursive_mutex mutex_
       * 
       * @brief Mutex for synchronized access on the object's private variables.
       * 
      */
      mutable std::recursive_mutex mutex_;

      /**
       * @var double maxCommandAge_
       * 
       * @brief The maxCommandAge variable. 
       * LEGACY COMMENT: No idea what to put here.
       * 
      */
      double maxCommandAge_{std::numeric_limits<double>::infinity()};

      /**
       * @var bool autoStageLastCommand_
       * 
       * @brief The autoStageLastCommand variable. 
       * 
      */
      bool autoStageLastCommand_{true};

      /**
       * @var bool setReadingToNanOnDisconnect_
       * 
       * @brief The setReadingToNanOnDisconnect variable. 
       * 
      */
      bool setReadingToNanOnDisconnect_{true};

      /**
       * @var ForceTorqueFilter forceTorqueFilter_
       * 
       * @brief The forceTorqueFilter variable. 
       * 
      */
      ForceTorqueFilter forceTorqueFilter_;

      /**
       * @var SensorConfiguration sensorConfiguration_
       * 
       * @brief The sensorConfiguration variable. 
       * 
      */
      SensorConfiguration sensorConfiguration_;

      /**
       * @var bool useCustomCalibration_
       * 
       * @brief The useCustomCalibration variable. 
       * 
      */
      bool useCustomCalibration_{false};

      /**
       * @var calibration::SensorCalibration sensorCalibration_
       * 
       * @brief The sensorCalibration variable. 
       * 
      */
      calibration::SensorCalibration sensorCalibration_;

      /**
       * @var unsigned int imuAccelerationFilter_
       * 
       * @brief The imuAccelerationFilter variable.
       * 
      */
      unsigned int imuAccelerationFilter_{1};

      /**
       * @var unsigned int imuAngularRateFilter_
       * 
       * @brief The imuAngularRateFilter variable.
       * 
      */
      unsigned int imuAngularRateFilter_{3};

      /**
       * @var unsigned int imuAccelerationRange_
       * 
       * @brief The imuAccelerationRange variable.
       * 
      */
      unsigned int imuAccelerationRange_{1};

      /**
       * @var unsigned int imuAngularRateRange_
       * 
       * @brief The imuAngularRateRange variable.
       * 
      */
      unsigned int imuAngularRateRange_{1};

      /**
       * @var Eigen::Matrix<double, 6, 1> forceTorqueOffset_{Eigen::Matrix<double, 6, 1>::Zero()}
       * 
       * @brief The forceTorqueOffset variable.
       * 
      */
      Eigen::Matrix<double, 6, 1> forceTorqueOffset_{Eigen::Matrix<double, 6, 1>::Zero()};
    };

  } // namespace configuration

} // namespace rokubimini