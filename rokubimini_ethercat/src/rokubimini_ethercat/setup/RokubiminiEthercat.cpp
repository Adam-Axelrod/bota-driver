// rokubimini
#include <rokubimini_ethercat/setup/RokubiminiEthercat.hpp>

#include <message_logger/message_logger.hpp>

namespace rokubimini
{
namespace ethercat
{
namespace setup
{
void RokubiminiEthercat::fromFile(const yaml_tools::YamlNode& yamlNode, const std::string& setupFile)
{
  Rokubimini::fromFile(yamlNode, setupFile);
  if (yamlNode.hasKey("ethercat_bus"))
  {
    ethercatBus_ = yamlNode["ethercat_bus"].as<std::string>();
  }
  if (yamlNode.hasKey("ethercat_address"))
  {
    const auto ethercatAddress = yamlNode["ethercat_address"].as<uint32_t>();
    if (ethercatAddress == 0)
    {
      throw message_logger::log::melo_fatal("The EtherCAT address is 0.");
    }
    ethercatAddress_ = ethercatAddress;
  }
  if (yamlNode.hasKey("ethercat_pdo_type"))
  {
    const std::string pdoType = yamlNode["ethercat_pdo_type"].as<std::string>();
    if (pdoType == "A")
    {
      ethercatPdoTypeEnum_ = PdoTypeEnum::A;
    }
    else if (pdoType == "B")
    {
      ethercatPdoTypeEnum_ = PdoTypeEnum::B;
    }
    else if (pdoType == "C")
    {
      ethercatPdoTypeEnum_ = PdoTypeEnum::C;
    }
    else if (pdoType == "Z")
    {
      ethercatPdoTypeEnum_ = PdoTypeEnum::Z;
    }
    else if (pdoType == "EXTIMU")
    {
      ethercatPdoTypeEnum_ = PdoTypeEnum::EXTIMU;
    }
    else
    {
      throw message_logger::log::melo_fatal("EtherCAT PDO Type '" + pdoType + "' could not be parsed.");
    }
  }
}

}  // namespace setup
}  // namespace ethercat
}  // namespace rokubimini
