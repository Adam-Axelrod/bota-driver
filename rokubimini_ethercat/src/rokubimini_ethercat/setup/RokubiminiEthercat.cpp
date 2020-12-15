// rokubimini
#include <rokubimini_ethercat/setup/RokubiminiEthercat.hpp>

namespace rokubimini
{
namespace ethercat
{
namespace setup
{
void RokubiminiEthercat::fromFile(const XmlRpc::XmlRpcValue& xmlRpcNode, const std::string& setupFile)
{
  Rokubimini::fromFile(xmlRpcNode, setupFile);
  if (xmlRpcNode["ethercat_bus"].valid())
  {
    ethercatBus_ = static_cast<std::string>(xmlRpcNode["ethercat_bus"]);
  }
  if (xmlRpcNode["ethercat_address"].valid())
  {
    const auto ethercat_address = static_cast<std::uint32_t>(static_cast<int>(xmlRpcNode["ethercat_address"]));
    if (ethercat_address == 0)
    {
      throw ros::Exception("The EtherCAT address is 0.");
    }
    ethercatAddress_ = ethercat_address;
  }
}
void RokubiminiEthercat::setParamsInParamServer(NodeHandlePtr nh)
{
  Rokubimini::setParamsInParamServer(nh);
  nh->setParam(name_ + "/setup" + "/ethercat_bus", ethercatBus_);
  nh->setParam(name_ + "/setup" + "/ethercat_address", static_cast<int>(ethercatAddress_));
}
}  // namespace setup
}  // namespace ethercat
}  // namespace rokubimini
