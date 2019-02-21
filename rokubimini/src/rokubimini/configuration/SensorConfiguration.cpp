#include <rokubimini/configuration/SensorConfiguration.hpp>

namespace rokubimini {
namespace configuration {

SensorConfiguration::SensorConfiguration(const uint8_t calibrationMatrixActive, const uint8_t temperatureCompensationActive,
                                         const uint8_t imuActive, const uint8_t coordinateSystemConfigurationActive,
                                         const uint8_t inertiaCompensationActive, const uint8_t orientationEstimationActive)
    : calibrationMatrixActive_(calibrationMatrixActive),
      temperatureCompensationActive_(temperatureCompensationActive),
      imuActive_(imuActive),
      coordinateSystemConfigurationActive_(coordinateSystemConfigurationActive),
      inertiaCompensationActive_(inertiaCompensationActive),
      orientationEstimationActive_(orientationEstimationActive) {}

void SensorConfiguration::fromFile(const yaml_tools::YamlNode& yamlNode) {
  // TODO


}

}  // namespace configuration
}  // namespace rokubimini