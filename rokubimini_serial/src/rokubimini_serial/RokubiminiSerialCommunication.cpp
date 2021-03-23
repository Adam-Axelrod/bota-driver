
#include <rokubimini_serial/RokubiminiSerialCommunication.hpp>
#include <ros/ros.h>

namespace rokubimini
{
namespace serial
{
RokubiminiSerialCommandCommSetup::RokubiminiSerialCommandCommSetup(
    const configuration::SensorConfiguration& sensorConfiguration, const uint8_t& dataFormat, const uint8_t& baudRate)
  : sensorConfiguration_(sensorConfiguration), dataFormat_(dataFormat), baudRate_(baudRate)
{
}

bool RokubiminiSerialCommandCommSetup::formatCommand(std::string& formattedString)
{
  char buffer[100];
  int bytes_count = sprintf(buffer, formatString_.c_str(), sensorConfiguration_.getTemperatureCompensationActive(),
                            sensorConfiguration_.getCalibrationMatrixActive(), dataFormat_, baudRate_);

  if (bytes_count < 0)
  {
    ROS_ERROR("Failed to format communication setup command");
    return false;
  }
  formattedString.clear();
  formattedString.assign(buffer, bytes_count);
  return true;
}

RokubiminiSerialCommandFilter::RokubiminiSerialCommandFilter(const configuration::ForceTorqueFilter& filter)
  : filter_(filter)
{
}

bool RokubiminiSerialCommandFilter::formatCommand(std::string& formattedString)
{
  char buffer[100];
  int bytes_count = sprintf(buffer, formatString_.c_str(), filter_.getSincFilterSize(), filter_.getChopEnable(),
                            filter_.getFastEnable(), filter_.getSkipEnable());

  if (bytes_count < 0)
  {
    ROS_ERROR("Failed to format filters command");
    return false;
  }
  formattedString.clear();
  formattedString.assign(buffer, bytes_count);
  return true;
}

RokubiminiSerialCommandOffset::RokubiminiSerialCommandOffset(const Eigen::Matrix<double, 6, 1>& forceTorqueOffset)
  : forceTorqueOffset_(forceTorqueOffset)
{
}

bool RokubiminiSerialCommandOffset::formatCommand(std::string& formattedString)
{
  char buffer[100];
  int bytes_count =
      sprintf(buffer, formatString_.c_str(), forceTorqueOffset_(0, 0), forceTorqueOffset_(1, 0),
              forceTorqueOffset_(2, 0), forceTorqueOffset_(3, 0), forceTorqueOffset_(4, 0), forceTorqueOffset_(5, 0));

  if (bytes_count < 0)
  {
    ROS_ERROR("Failed to format offset command");
    return false;
  }
  formattedString.clear();
  formattedString.assign(buffer, bytes_count);
  return true;
}

RokubiminiSerialCommandSensorCalibrationRow::RokubiminiSerialCommandSensorCalibrationRow(
    const double& sensorCalibration1, const double& sensorCalibration2, const double& sensorCalibration3,
    const double& sensorCalibration4, const double& sensorCalibration5, const double& sensorCalibration6,
    const uint32_t& row)
  : sensorCalibration1_(sensorCalibration1)
  , sensorCalibration2_(sensorCalibration2)
  , sensorCalibration3_(sensorCalibration3)
  , sensorCalibration4_(sensorCalibration4)
  , sensorCalibration5_(sensorCalibration5)
  , sensorCalibration6_(sensorCalibration6)
  , row_(row)
{
}

bool RokubiminiSerialCommandSensorCalibrationRow::formatCommand(std::string& formattedString)
{
  char buffer[100];
  int bytes_count = sprintf(buffer, formatString_.c_str(), row_, sensorCalibration1_, sensorCalibration2_,
                            sensorCalibration3_, sensorCalibration4_, sensorCalibration5_, sensorCalibration6_);

  if (bytes_count < 0)
  {
    ROS_ERROR("Failed to format offset command");
    return false;
  }
  formattedString.clear();
  formattedString.assign(buffer, bytes_count);
  return true;
}

bool RokubiminiSerialCommandHardReset::formatCommand(std::string& formattedString)
{
  formattedString.clear();
  formattedString.assign(formatString_);
  return true;
}

bool RokubiminiSerialCommandSoftReset::formatCommand(std::string& formattedString)
{
  formattedString.clear();
  formattedString.assign(formatString_);
  return true;
}

bool RokubiminiSerialCommandConfig::formatCommand(std::string& formattedString)
{
  formattedString.clear();
  formattedString.assign(formatString_);
  return true;
}

bool RokubiminiSerialCommandRun::formatCommand(std::string& formattedString)
{
  formattedString.clear();
  formattedString.assign(formatString_);
  return true;
}

bool RokubiminiSerialCommandSave::formatCommand(std::string& formattedString)
{
  formattedString.clear();
  formattedString.assign(formatString_);
  return true;
}

bool RokubiminiSerialCommandLoad::formatCommand(std::string& formattedString)
{
  formattedString.clear();
  formattedString.assign(formatString_);
  return true;
}

bool RokubiminiSerialCommandPrint::formatCommand(std::string& formattedString)
{
  formattedString.clear();
  formattedString.assign(formatString_);
  return true;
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
  ROS_DEBUG("Match size is: %lu", matches.size());
  for (unsigned i = 0; i < matches.size(); ++i)
  {
    ROS_DEBUG_STREAM("match " << i << ": " << matches[i]);
    ROS_DEBUG_STREAM(" (with a length of " << matches[i].length() << ")");
  }
  std::string s = matches[0];
  char temp_comp, calibration, data_format, baud_rate;
  ROS_DEBUG_STREAM("String is: " << s << " and format is: " << format_);
  int bytes_count = sscanf(s.c_str(), format_.c_str(), &temp_comp, &calibration, &data_format, &baud_rate);
  if (bytes_count < 4)
  {
    ROS_ERROR("Failed to format communication setup fields");
    return false;
  }
  // use character arithmetic for extracting integer from ASCII codes.
  tempComp_ = temp_comp - '0';
  calibration_ = calibration - '0';
  dataFormat_ = data_format - '0';
  baudRate_ = baud_rate - '0';
  ROS_DEBUG("Baud rate is: %u, data format is: %u, temp comp: %u, calibration: %u", getBaudRate(), getDataFormat(),
            getTempComp(), getCalibration());
  return success;
}

bool RokubiminiSerialResponseRegexAck::matchInString(const std::string& str)
{
  bool success = false;
  std::smatch matches;
  success = regex_search(str, matches, stringRegex_);
  if (matches.empty() || !matches.ready())
  {
    ROS_ERROR("No matches were found");
    return false;
  }
  ROS_DEBUG("Match size is: %lu", matches.size());
  for (unsigned i = 0; i < matches.size(); ++i)
  {
    ROS_DEBUG_STREAM("match " << i << ": " << matches[i]);
    ROS_DEBUG_STREAM(" (with a length of " << matches[i].length() << ")");
  }
  std::string s = matches[0];
  char first_number, return_code;
  ROS_DEBUG_STREAM("String is: " << s << " and format is: " << format_.c_str());
  int bytes_count = sscanf(s.c_str(), format_.c_str(), &first_number, &command_, &return_code);
  if (bytes_count < 3)
  {
    ROS_ERROR("Failed to format ACK fields");
    return false;
  }
  // use character arithmetic for extracting integer from ASCII codes.
  firstNumber_ = first_number - '0';
  returnCode_ = return_code - '0';
  ROS_DEBUG("First number is: %u, command is: %c, return code: %u", getFirstNumber(), getCommand(), getReturnCode());
  return success;
}

bool RokubiminiSerialResponseRegexProductName::matchInString(const std::string& str)
{
  bool success = false;
  std::smatch matches;
  success = regex_search(str, matches, stringRegex_);
  if (matches.empty() || !matches.ready())
  {
    ROS_ERROR("No matches were found");
    return false;
  }
  ROS_DEBUG("Match size is: %lu", matches.size());
  for (unsigned i = 0; i < matches.size(); ++i)
  {
    ROS_DEBUG_STREAM("match " << i << ": " << matches[i]);
    ROS_DEBUG_STREAM(" (with a length of " << matches[i].length() << ")");
  }
  std::string s = matches[0];
  productName_ = s;
  char first_word[3], second_word[2], third_word[2], fourth_word[2];
  ROS_DEBUG_STREAM("String is: " << s << " and format is: " << format_);
  int bytes_count = sscanf(s.c_str(), format_.c_str(), &first_word, &second_word, &third_word, &fourth_word);
  if (bytes_count < 4)
  {
    ROS_ERROR("Failed to format product name");
    return false;
  }
  firstWord_.assign(first_word, sizeof(first_word));
  secondWord_.assign(second_word, sizeof(second_word));
  thirdWord_.assign(third_word, sizeof(third_word));
  fourthWord_.assign(fourth_word, sizeof(fourth_word));
  ROS_DEBUG("Product name fields are: %s, %s, %s, %s", getFirstWord().c_str(), getSecondWord().c_str(),
            getThirdWord().c_str(), getFourthWord().c_str());
  return success;
}
}  // namespace serial
}  // namespace rokubimini