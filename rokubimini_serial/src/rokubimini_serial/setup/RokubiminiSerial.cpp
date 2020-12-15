// rokubimini
#include <rokubimini_serial/setup/RokubiminiSerial.hpp>

namespace rokubimini
{
namespace serial
{
namespace setup
{
void RokubiminiSerial::fromFile(const XmlRpc::XmlRpcValue& xmlRpcNode, const std::string& setupFile)
{
  Rokubimini::fromFile(xmlRpcNode, setupFile);
  if (xmlRpcNode["port"].valid())
  {
    serialPort_ = static_cast<std::string>(xmlRpcNode["port"]);
  }
  if (xmlRpcNode["baud_rate"].valid())
  {
    baudRate_ = static_cast<std::uint32_t>(static_cast<int>(xmlRpcNode["baud_rate"]));
  }
  // if (yamlNode.hasKey("version"))
  // {
  //   version_ = yamlNode["version"].as<std::string>();
  // }
  // if (yamlNode.hasKey("dev_pid"))
  // {
  //   devPid_ = yamlNode["dev_pid"].as<std::uint32_t>();
  // }
}
void RokubiminiSerial::setParamsInParamServer(NodeHandlePtr nh)
{
  Rokubimini::setParamsInParamServer(nh);
  nh->setParam(name_ + "/setup" + "/port", serialPort_);
  nh->setParam(name_ + "/setup" + "/baud_rate", static_cast<int>(baudRate_));
}
}  // namespace setup
}  // namespace serial
}  // namespace rokubimini
