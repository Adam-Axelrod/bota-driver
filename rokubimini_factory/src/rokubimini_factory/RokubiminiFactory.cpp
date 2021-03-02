

#include <rokubimini_factory/RokubiminiFactory.hpp>
#include <rokubimini_serial/RokubiminiSerial.hpp>
#include <rokubimini_serial/RokubiminiSerialBusManager.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatBusManager.hpp>
#include <utility>

using namespace std;
using namespace rokubimini::ethercat;
using namespace rokubimini::serial;

namespace rokubimini
{

bool loadBusSetups(std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers, const NodeHandlePtr& nh)
{
  if (!createBusManagersFromParamServer(busManagers, nh))
  {
    ROS_ERROR("Could not load bus setups");
    return false;
  }
  return true;
}

bool createBusManagersFromParamServer(std::vector<unique_ptr<RokubiminiBusManager>>& busManagers,
                                      const NodeHandlePtr& nh)
{
  ROS_INFO("Loading bus setups");
  try
  {
    std::vector<std::string> keys;
    std::string bus_type;
    std::string bus_name;
    nh->getParamNames(keys);

    for (const auto& key : keys)
    {
      std::string type_string = "/type";
      // append only parameter names that have "/type"
      if (key.find(type_string) != std::string::npos)
      {
        nh->getParam(key, bus_type);
        std::string copy_key(key);
        std::string new_key = copy_key.erase(copy_key.find(type_string), type_string.length());
        bus_name = new_key.substr(new_key.find_last_of('/') + 1);
        ROS_INFO("Key is: %s and name is: %s", key.c_str(), bus_name.c_str());
        auto bus_manager = createBusManager(bus_name, busManagers, nh);
        ROS_INFO("New bus manager with name: %s", bus_manager->getName().c_str());
        busManagers.push_back(move(bus_manager));
      }
    }
    ROS_INFO("Number of bus managers: %zu", busManagers.size());
  }
  catch (const ros::Exception& exception)
  {
    ROS_ERROR_STREAM("Caught an exception while loading the setup: " << exception.what());
    return false;
  }
  return true;
}

std::unique_ptr<RokubiminiBusManager> createBusManager(const std::string& busName,
                                                       std::vector<unique_ptr<RokubiminiBusManager>>& busManagers,
                                                       const NodeHandlePtr& nh)
{
  busType bus_type;
  std::string bus_type_string = busName + "/type";
  std::unique_ptr<RokubiminiBusManager> bus_manager;
  ROS_DEBUG("Bus type string: %s", bus_type_string.c_str());
  if (nh->hasParam(bus_type_string))
  {
    bus_type = getBusType(bus_type_string, nh);
    switch (bus_type)
    {
      case ETHERCAT:
      {
        bus_manager = make_unique<RokubiminiEthercatBusManager>(busName, nh);
        if (!bus_manager->load())
        {
          ROS_ERROR("Ethercat Bus manager could not load successfully");
          return nullptr;
        }
        break;
      }
      case SERIAL:
      {
        bus_manager = make_unique<RokubiminiSerialBusManager>(busName, nh);
        if (!bus_manager->load())
        {
          ROS_ERROR("Serial Bus manager could not load successfully");
          return nullptr;
        }
        break;
      }
      default:
        ROS_ERROR("Bus type is not valid");
        bus_manager = nullptr;
        break;
    }
  }
  else
  {
    ROS_ERROR("Could not find the bus type of a bus setup");
    bus_manager = nullptr;
  }
  return bus_manager;
}

busType getBusType(const std::string& busType, const NodeHandlePtr& nh)
{
  std::string bus_type;
  nh->getParam(busType, bus_type);
  return busTypeNum.find(bus_type)->second;
}

}  // namespace rokubimini