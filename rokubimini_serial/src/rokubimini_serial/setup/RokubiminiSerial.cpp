// rokubimini
#include <rokubimini_serial/setup/RokubiminiSerial.hpp>

namespace rokubimini
{
namespace serial
{
namespace setup
{
void RokubiminiSerial::load(const std::string& rokubiminiName, NodeHandlePtr nh)
{
  Rokubimini::load(rokubiminiName, nh);
  std::string port_string = rokubiminiName + "/setup/port";
  if (nh->hasParam(port_string))
  {
    nh->getParam(port_string, serialPort_);
  }
  else
  {
    ROS_ERROR("Could not find serial port in Parameter Server: %s", port_string.c_str());
  }
}
}  // namespace setup
}  // namespace serial
}  // namespace rokubimini
