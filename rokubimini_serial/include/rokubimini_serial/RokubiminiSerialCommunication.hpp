
#pragma once
#include <regex>
#include <rokubimini/configuration/Configuration.hpp>
#include <rokubimini/calibration/SensorCalibration.hpp>
#include <rokubimini/configuration/SensorConfiguration.hpp>
#include <rokubimini/configuration/ForceTorqueFilter.hpp>

namespace rokubimini
{
namespace serial
{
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

protected:
  const std::regex stringRegex_;
  const std::string format_;
};

class RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommand() = default;
  virtual ~RokubiminiSerialCommand() = default;
  virtual bool formatCommand(std::string& formattedString) = 0;

protected:
  const std::string formatString_;
};

class RokubiminiSerialCommandCommSetup : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandCommSetup() = delete;
  RokubiminiSerialCommandCommSetup(const configuration::SensorConfiguration& sensorConfiguration,
                                   const uint8_t& dataFormat, const uint32_t& baudRate);

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "c,%u,%u,%u,%u";
  configuration::SensorConfiguration sensorConfiguration_;
  uint8_t dataFormat_;
  uint8_t baudRate_;
};

class RokubiminiSerialCommandFilter : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandFilter() = delete;
  RokubiminiSerialCommandFilter(const configuration::ForceTorqueFilter& filter);

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "f,%u,%u,%u,%u";
  configuration::ForceTorqueFilter filter_;
};

class RokubiminiSerialCommandOffset : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandOffset() = delete;
  RokubiminiSerialCommandOffset(const Eigen::Matrix<double, 6, 1>& forceTorqueOffset);

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "b,%6.3f,%6.3f,%6.3f,%6.3f,%6.3f,%6.3f";
  const Eigen::Matrix<double, 6, 1> forceTorqueOffset_;
};

class RokubiminiSerialCommandSensorCalibrationRow : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandSensorCalibrationRow() = delete;
  RokubiminiSerialCommandSensorCalibrationRow(const double& sensorCalibration1, const double& sensorCalibration2,
                                              const double& sensorCalibration3, const double& sensorCalibration4,
                                              const double& sensorCalibration5, const double& sensorCalibration6,
                                              const uint32_t& row);

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "m%u,%9.6f,%9.6f,%9.6f,%9.6f,%9.6f,%9.6f";
  double sensorCalibration1_;
  double sensorCalibration2_;
  double sensorCalibration3_;
  double sensorCalibration4_;
  double sensorCalibration5_;
  double sensorCalibration6_;
  uint32_t row_;
};

class RokubiminiSerialCommandHardReset : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandHardReset();

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "#";
};

class RokubiminiSerialCommandSoftReset : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandSoftReset();

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "I";
};

class RokubiminiSerialCommandConfig : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandConfig();

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "C";
};

class RokubiminiSerialCommandRun : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandRun();

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "R";
};

class RokubiminiSerialCommandSave : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandSave();

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "s";
};

class RokubiminiSerialCommandLoad : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandLoad();

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "l";
};

class RokubiminiSerialCommandPrint : public RokubiminiSerialCommand
{
public:
  RokubiminiSerialCommandPrint();

  bool formatCommand(std::string& formattedString) override;

private:
  const std::string formatString_ = "w";
};

class RokubiminiSerialResponseRegexCommSetup : public RokubiminiSerialResponseRegex
{
public:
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
  const std::regex stringRegex_ = std::regex("\\bc(,\\d){4}\\b");
  const std::string format_ = "c,%c,%c,%c,%c";
  uint8_t tempComp_;
  uint8_t dataFormat_;
  uint8_t baudRate_;
  uint8_t calibration_;
};

class RokubiminiSerialResponseRegexProductName : public RokubiminiSerialResponseRegex
{
public:
  bool matchInString(const std::string& str) override;

  inline const std::string& getFirstWord()
  {
    return firstWord_;
  }
  inline const std::string& getSecondWord()
  {
    return secondWord_;
  }
  inline const std::string& getThirdWord()
  {
    return thirdWord_;
  }
  inline const std::string& getFourthWord()
  {
    return fourthWord_;
  }

private:
  const std::regex stringRegex_ = std::regex("name: BFF-\\w{3}(-\\w{2}){3}");
  const std::string format_ = "name: BFF-%s-%s-%s";
  std::string firstWord_;
  std::string secondWord_;
  std::string thirdWord_;
  std::string fourthWord_;
};

class RokubiminiSerialResponseRegexAck : public RokubiminiSerialResponseRegex
{
public:
  bool matchInString(const std::string& str) override;

  inline const uint8_t& getFirstNumber()
  {
    return firstNumber_;
  }
  inline const std::string& getCommand()
  {
    return command_;
  }
  inline const uint8_t& getReturnCode()
  {
    return returnCode_;
  }

private:
  const std::regex stringRegex_ = std::regex("\\br,\\d,\\w,\\d\\b");
  const std::string format_ = "r,%c,%c,%c";
  uint8_t firstNumber_;
  std::string command_;
  std::uint8_t returnCode_;
};
}  // namespace serial
}  // namespace rokubimini