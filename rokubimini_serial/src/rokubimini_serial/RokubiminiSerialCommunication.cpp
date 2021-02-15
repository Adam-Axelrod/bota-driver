
#include <rokubimini_serial/RokubiminiSerialCommunication.hpp>
#include <ros/ros.h>

namespace rokubimini
{
namespace serial
{
RokubiminiSerialCommandCommSetup::RokubiminiSerialCommandCommSetup(
    const configuration::SensorConfiguration& sensorConfiguration, const uint8_t& dataFormat, const uint32_t& baudRate)
  : sensorConfiguration_(sensorConfiguration), dataFormat_(dataFormat), baudRate_(baudRate)
{
  formatString_ = codeToCommandFormatMap.find("c")->second;
}

bool RokubiminiSerialCommandCommSetup::formatCommand(std::string& formattedString)
{
  char buffer[100];
  int ret = sprintf(buffer, formatString_.c_str(), sensorConfiguration_.getTemperatureCompensationActive(),
                    sensorConfiguration_.getCalibrationMatrixActive(), dataFormat_, baudRate_);

  if (ret < 0)
  {
    ROS_ERROR("Failed to format communication setup command");
    return false;
  }
  formattedString.clear();
  formattedString.assign(buffer, ret);
  return true;
}

RokubiminiSerialResponseRegexCommSetup::RokubiminiSerialResponseRegexCommSetup()
{
  setRegex(codeToRegexMap.find("comm_setup")->second.regex);
}

bool RokubiminiSerialResponseRegexCommSetup::matchInString(const std::string& str)
{
  bool success = false;
  std::smatch matches;
  success = regex_search(str, matches, stringRegex_);
  if (matches.empty() || !matches.ready())
  {
    ROS_ERROR("No matches were found");
    return false;
  }
  ROS_INFO("Match size is: %lu", matches.size());
  for (unsigned i = 0; i < matches.size(); ++i)
  {
    ROS_INFO_STREAM("match " << i << ": " << matches[i]);
    ROS_INFO_STREAM(" (with a length of " << matches[i].length() << ")");
  }
  std::string s = matches[0];
  char temp_comp, calibration, data_format, baud_rate;
  ROS_DEBUG_STREAM("String is: " << s << " and format is: " << codeToRegexMap.find("comm_setup")->second.format);
  int ret = sscanf(s.c_str(), codeToRegexMap.find("comm_setup")->second.format.c_str(), &temp_comp, &calibration,
                   &data_format, &baud_rate);
  if (ret < 4)
  {
    ROS_ERROR("Failed to format communication setup fields");
    return false;
  }
  // use character arithmetic for extracting integer from ASCII codes.
  tempComp_ = temp_comp - '0';
  calibration_ = calibration - '0';
  dataFormat_ = data_format - '0';
  baudRate_ = baud_rate - '0';
  ROS_INFO("Baud rate is: %u, data format is: %u, temp comp: %u, calibration: %u", getBaudRate(), getDataFormat(),
           getTempComp(), getCalibration());
  return success;
}

}  // namespace serial
}  // namespace rokubimini