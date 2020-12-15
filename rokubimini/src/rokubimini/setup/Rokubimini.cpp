#include <rokubimini/setup/Rokubimini.hpp>

namespace rokubimini
{
namespace setup
{
void Rokubimini::fromFile(const XmlRpc::XmlRpcValue& xmlRpcNode, const std::string& setupFile)
{
  if (xmlRpcNode["name"].valid())
  {
    name_ = static_cast<std::string>(xmlRpcNode["name"]);
  }
  if (xmlRpcNode["product_code"].valid())
  {
    productCode_ = static_cast<std::uint32_t>(static_cast<int>(xmlRpcNode["product_code"]));
  }
  if (xmlRpcNode["configuration_file"].valid())
  {
    std::string configuration_file = xmlRpcNode["configuration_file"];
    if (configuration_file.empty())
    {
      throw ros::Exception("The path to the configuration file is empty.");
    }
    else if (configuration_file.front() == '/')
    {
      // Path to the configuration file is absolute, we can use it as is.
    }
    else if (configuration_file.front() == '~')
    {
      // Path to the configuration file is absolute, we need to replace '~' with the home directory.
      const char* home_directory = getenv("HOME");
      if (home_directory == nullptr)
      {
        throw ros::Exception("Environment variable 'HOME' could not be evaluated.");
      }
      configuration_file.erase(configuration_file.begin());
      configuration_file = home_directory + configuration_file;
    }
    else
    {
      // Path to the configuration file is relative, we need to append it to the path of the setup file.
      configuration_file = setupFile.substr(0, setupFile.find_last_of('/') + 1) + configuration_file;
    }

    configuration_.fromFile(configuration_file);
  }
}

void Rokubimini::setParamsInParamServer(NodeHandlePtr nh)
{
  nh->setParam(name_ + "/setup" + "/product_code", static_cast<int>(productCode_));
}

}  // namespace setup
}  // namespace rokubimini