
#pragma once
#include <regex>
#include <rokubimini/configuration/Configuration.hpp>

namespace rokubimini
{
namespace serial
{
const static std::map<std::string, std::string> codeToCommandFormatMap = {
  { "#", "#" },
  { "C", "C" },
  { "R", "R" },
  { "I", "I" },
  { "c", "c,%u,%u,%u,%u" },
  { "f", "f,%u,%u,%u,%u" },
  { "b", "b,%6.3f,%6.3f,%6.3f,%6.3f,%6.3f,%6.3f" },
  { "m", "m%u,%9.6f,%9.6f,%9.6f,%9.6f,%9.6f,%9.6f" },
  { "s", "s" },
  { "l", "l" },
  { "w", "w" },
};

struct format_regex
{
  std::string format;
  std::regex regex;
};
const static std::map<std::string, format_regex> codeToRegexMap = {
  { "product_name", { "name: BFF-%s-%s-%s", std::regex("name: BFF-\\w{3}(-\\w\\w){3}") } },
  { "comm_setup", { "c,%c,%c,%c,%c", std::regex("\\bc(,\\d){4}\\b") } }

};

class RokubiminiSerialResponseRegex
{
public:
  RokubiminiSerialResponseRegex() = default;

  virtual ~RokubiminiSerialResponseRegex() = default;

  virtual bool matchInString(const std::string& str) = 0;

  inline const std::regex& getRegex()
  {
    return stringRegex_;
  }

  inline void setRegex(const std::regex& regex)
  {
    stringRegex_ = regex;
  }

protected:
  std::regex stringRegex_;
};  // namespace serial

class RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommand() = default;
  virtual ~RokubiminiSerialCommand() = default;
  virtual bool formatCommand(std::string& formattedString) = 0;

protected:
  std::string formatString_;
};

class RokubiminiSerialCommandCommSetup : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandCommSetup() = delete;
  RokubiminiSerialCommandCommSetup(const configuration::SensorConfiguration& sensorConfiguration,
                                   const uint8_t& dataFormat, const uint32_t& baudRate);

  bool formatCommand(std::string& formattedString) override;

private:
  configuration::SensorConfiguration sensorConfiguration_;
  uint8_t dataFormat_;
  uint8_t baudRate_;
};

class RokubiminiSerialResponseRegexCommSetup : public RokubiminiSerialResponseRegex
{
public:
  RokubiminiSerialResponseRegexCommSetup();
  bool matchInString(const std::string& str) override;

  inline const uint8_t& getTempComp()
  {
    return tempComp_;
  }
  inline const uint8_t& getDataFormat()
  {
    return dataFormat_;
  }
  inline const uint8_t& getBaudRate()
  {
    return baudRate_;
  }
  inline const uint8_t& getCalibration()
  {
    return calibration_;
  }
  inline void setBaudRate(uint8_t& baudRate)
  {
    baudRate_ = baudRate;
  }
private:
  uint8_t tempComp_;
  uint8_t dataFormat_;
  uint8_t baudRate_;
  uint8_t calibration_;
};

}  // namespace serial
}  // namespace rokubimini