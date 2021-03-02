
#include <rokubimini_bus_manager/BusManager.hpp>

namespace rokubimini
{
bool RokubiminiBusManager::addRokubiminiToBus(std::shared_ptr<Rokubimini> rokubimini) const
{
  return true;
};
bool RokubiminiBusManager::load()
{
  if (!loadBusParameters())
  {
    ROS_ERROR("[%s] Could not load bus parameters", name_.c_str());
    return false;
  }
  if (!createRokubiminisFromParamServer())
  {
    ROS_ERROR("[%s] Could not create rokubiminis from parameter server", name_.c_str());
    return false;
  }
  return true;
}

bool RokubiminiBusManager::createRokubiminisFromParamServer()
{
  std::vector<std::string> keys;
  std::string rokubimini_name;
  nh_->getParamNames(keys);
  for (const auto& key : keys)
  {
    // append only parameter names with "/bus_name/rokubiminis" and have "/name"
    if (key.find("/" + name_ + "/rokubiminis") != std::string::npos && key.find("/name") != std::string::npos)
    {
      nh_->getParam(key, rokubimini_name);
      ROS_DEBUG("[%s] Key is: %s and name is: %s", name_.c_str(), key.c_str(), rokubimini_name.c_str());
      if (!createRokubimini(rokubimini_name))
      {
        ROS_ERROR("[%s] Could not create rokubimini", name_.c_str());
        return false;
      };
      ROS_DEBUG("[%s] Successfully created rokubimini with name: %s", name_.c_str(), rokubimini_name.c_str());
    }
  }
  return true;
}
}  // namespace rokubimini