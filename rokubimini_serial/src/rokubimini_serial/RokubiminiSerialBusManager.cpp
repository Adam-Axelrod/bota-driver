
#include <rokubimini_serial/RokubiminiSerialBusManager.hpp>

namespace rokubimini
{
namespace serial
{
double RokubiminiSerialBusManager::loadTimeStep()
{
  double time_step;
  if (!nh_->getParam("time_step", time_step))
  {
    ROS_WARN("[%s] Could not find the 'time_step' parameter in Parameter Server. Setting it to 0.01", name_.c_str());
    time_step = 0.01;
  }
  return time_step;
}

bool RokubiminiSerialBusManager::createRokubimini(const std::string& rokubiminiName)
{
  auto rokubimini = std::make_shared<RokubiminiSerial>(rokubiminiName, nh_);
  rokubimini->load();
  rokubiminis_.emplace_back(rokubimini);
  if (!addRokubiminiToBus(rokubimini))
  {
    ROS_ERROR("[%s] Could not add rokubimini to bus", name_.c_str());
    return false;
  }
  return true;
}

bool RokubiminiSerialBusManager::loadBusParameters()
{
  std::string port_string = "port";
  if (nh_->hasParam(port_string))
  {
    nh_->getParam(port_string, serialPort_);
  }
  else
  {
    ROS_ERROR("Could not find serial port in Parameter Server: %s", port_string.c_str());
    return false;
  }

  std::string baud_rate_string = "baud_rate";
  if (nh_->hasParam(baud_rate_string))
  {
    int baud_rate;
    nh_->getParam(baud_rate_string, baud_rate);
    baudRate_ = static_cast<uint32_t>(baud_rate);
  }
  else
  {
    ROS_ERROR("Could not find baud rate in Parameter Server: %s", baud_rate_string.c_str());
    return false;
  }
  return true;
}

bool RokubiminiSerialBusManager::addRokubiminiToBus(const std::shared_ptr<RokubiminiSerial>& rokubimini) const
{
  auto impl_ptr = std::make_shared<RokubiminiSerialImpl>(rokubimini->getName(), serialPort_, baudRate_);

  rokubimini->setImplPointer(impl_ptr);
  return true;
}

bool RokubiminiSerialBusManager::startupCommunication()
{
  for (auto& rokubimini : rokubiminis_)
  {
    auto rokubimini_serial = std::dynamic_pointer_cast<RokubiminiSerial>(rokubimini);
    if (!rokubimini_serial->init())
    {
      ROS_ERROR("[%s] The Serial device could not initialize", rokubimini_serial->getName().c_str());
      return false;
    }
  }
  return true;
}

void RokubiminiSerialBusManager::setConfigMode()
{
  for (const auto& rokubimini : rokubiminis_)
  {
    auto rokubimini_serial = std::dynamic_pointer_cast<RokubiminiSerial>(rokubimini);
    if (!rokubimini_serial->setConfigMode())
    {
      ROS_ERROR("[%s] The Serial device could not switch to configuration mode", rokubimini_serial->getName().c_str());
    }
  }
}
void RokubiminiSerialBusManager::setRunMode()
{
  for (const auto& rokubimini : rokubiminis_)
  {
    auto rokubimini_serial = std::dynamic_pointer_cast<RokubiminiSerial>(rokubimini);
    if (!rokubimini_serial->setRunMode())
    {
      ROS_ERROR("[%s] The Serial device could not switch to run mode", rokubimini_serial->getName().c_str());
    }
  }
}
}  // namespace serial
}  // namespace rokubimini