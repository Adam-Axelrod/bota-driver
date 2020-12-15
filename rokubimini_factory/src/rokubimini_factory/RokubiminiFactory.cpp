

#include <rokubimini/setup/Setup.hpp>

#include <rokubimini_factory/RokubiminiFactory.hpp>
#include <rokubimini_serial/RokubiminiSerial.hpp>
#include <rokubimini_serial/RokubiminiSerialBusManager.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatBusManager.hpp>
#include <utility>
// #include <yaml-cpp/yaml.h>

using namespace std;
using namespace rokubimini::ethercat;
using namespace rokubimini::serial;

namespace rokubimini
{
std::shared_ptr<rokubimini::setup::Rokubimini>
createRokubiminiSetupFromFile(const XmlRpc::XmlRpcValue& xmlRpcNode, const std::string& setupFile,
                              vector<unique_ptr<RokubiminiBusManager>>& busManagers, NodeHandlePtr nh)
{
  std::shared_ptr<rokubimini::setup::Rokubimini> rokubimini_setup;
  busType product_code;
  if (xmlRpcNode["product_code"].valid())
  {
    product_code = parseProductCodeFromXmlRpcNode(xmlRpcNode);
    switch (product_code)
    {
      case ETHERCAT:
      {
        auto ethercat_setup = make_shared<rokubimini::ethercat::setup::RokubiminiEthercat>();
        ethercat_setup->fromFile(xmlRpcNode, setupFile);
        ethercat_setup->setParamsInParamServer(nh);
        // check TODO in doxygen.
        bool bus_manager_found = false;
        for (auto& bus_manager : busManagers)
        {
          // To check if the busManager is a
          // RokubiminiEthercatBusManager, we use it's first
          // attached RokubiminiSetup's productCode.
          if (bus_manager->getRokubiminiSetups()[0]->productCode_ == ETHERCAT)
          {
            bus_manager->addRokubiminiSetupToList(ethercat_setup);
            bus_manager_found = true;
            break;
          };
        }
        if (!bus_manager_found)
        {
          auto bus_manager = make_unique<RokubiminiEthercatBusManager>();
          bus_manager->addRokubiminiSetupToList(ethercat_setup);
          busManagers.push_back(move(bus_manager));
        }
        rokubimini_setup = static_pointer_cast<rokubimini::setup::Rokubimini>(ethercat_setup);
        break;
      }
      case SERIAL:
      {
        auto serial_setup = make_shared<rokubimini::serial::setup::RokubiminiSerial>();
        serial_setup->fromFile(xmlRpcNode, setupFile);
        serial_setup->setParamsInParamServer(nh);
        // check TODO in doxygen.
        bool bus_manager_found = false;
        for (auto& bus_manager : busManagers)
        {
          // To check if the busManager is a
          // RokubiminiSerialBusManager, we use it's first
          // attached RokubiminiSetup's productCode.
          if (bus_manager->getRokubiminiSetups()[0]->productCode_ == SERIAL)
          {
            bus_manager->addRokubiminiSetupToList(serial_setup);
            bus_manager_found = true;
            break;
          };
        }
        if (!bus_manager_found)
        {
          auto bus_manager = make_unique<RokubiminiSerialBusManager>();
          bus_manager->addRokubiminiSetupToList(serial_setup);
          busManagers.push_back(move(bus_manager));
        }
        rokubimini_setup = static_pointer_cast<rokubimini::setup::Rokubimini>(serial_setup);
        break;
      }
      default:
        ROS_ERROR("Wrongly typed product code in a rokubimini setup!");
        rokubimini_setup = nullptr;
        break;
    }
  }
  else
  {
    ROS_ERROR("Could not find product code of one Rokubimini in the Bus Setup file!");
    rokubimini_setup = nullptr;
  }
  return rokubimini_setup;
}

busType parseProductCodeFromXmlRpcNode(const XmlRpc::XmlRpcValue& xmlRpcNode)
{
  auto product_code = static_cast<std::uint32_t>(static_cast<int>(xmlRpcNode["product_code"]));
  return (busType)product_code;
}

rokubimini::Rokubimini* createRokubiminiFactory(const std::shared_ptr<rokubimini::setup::Rokubimini>& rokubiminiSetup,
                                                NodeHandlePtr nh)
{
  rokubimini::Rokubimini* rokubimini = nullptr;
  auto product_code = rokubiminiSetup->productCode_;
  switch (product_code)
  {
    case ETHERCAT:
    {
      rokubimini = new RokubiminiEthercat();
      rokubimini->setNodeHandle(nh);
      break;
    }
    case SERIAL:
    {
      rokubimini = new RokubiminiSerial();
      rokubimini->setNodeHandle(nh);
      break;
    }
    default:
      ROS_ERROR("Wrongly typed product code in a rokubimini setup!");
      break;
  }
  return (rokubimini::Rokubimini*)rokubimini;
}
void loadBusSetupFromFile(const rokubimini::setup::SetupPtr& setup, const std::string& setupFile,
                          std::vector<unique_ptr<RokubiminiBusManager>>& busManagers, NodeHandlePtr nh)
{
  // YAML::Node yaml_node = YAML::LoadFile(setupFile);
  XmlRpc::XmlRpcValue rokubiminis;
  nh->getParam("rokubiminis", rokubiminis);
  ROS_ASSERT(rokubiminis.getType() == XmlRpc::XmlRpcValue::TypeArray);
  if (rokubiminis.valid())
  {
    // Clear the rokubiminis first.
    setup->rokubiminis_.clear();
    // const YAML::Node rokubiminis = yaml_node["rokubiminis"];

    for (int i = 0; i < rokubiminis.size(); i++)
    {
      ROS_ASSERT(rokubiminis[i].getType() == XmlRpc::XmlRpcValue::TypeStruct);
      auto rokubimini = createRokubiminiSetupFromFile(rokubiminis[i], setupFile, busManagers, nh);
      setup->rokubiminis_.push_back(rokubimini);
    }
    ROS_DEBUG("Number of bus managers: %zu", busManagers.size());
    ROS_DEBUG("Number of RokubiminiSetups: %zu", setup->rokubiminis_.size());
  }
}

bool checkAndLoadBusSetupFromFile(const rokubimini::setup::SetupPtr& setup, const std::string& setupFile,
                                  std::vector<unique_ptr<RokubiminiBusManager>>& busManagers, NodeHandlePtr nh)
{
  // If loadSetup() without argument is called, the setupFile is empty.
  // In this case, the default setup is used.
  if (!setupFile.empty())
  {
    ROS_INFO("Loading setup file");
    try
    {
      loadBusSetupFromFile(setup, setupFile, busManagers, nh);
      // setup->fromFile(setupFile);
    }
    catch (const ros::Exception& exception)
    {
      ROS_ERROR_STREAM("Caught an exception while loading the setup: " << exception.what());
      return false;
    }
  }
  return true;
}
rokubimini::setup::SetupPtr createSetup()
{
  return rokubimini::setup::SetupPtr(new rokubimini::setup::Setup());
}
rokubimini::setup::SetupPtr loadBusSetup(const std::string& configurationFile,
                                         vector<unique_ptr<RokubiminiBusManager>>& busManagers, NodeHandlePtr nh)
{
  auto setup = createSetup();
  if (!checkAndLoadBusSetupFromFile(setup, configurationFile, busManagers, nh))
  {
    ROS_ERROR("Could not load Bus Setup from file!");
    return nullptr;
  }
  return setup;
}

}  // namespace rokubimini