#include <bota_device_driver/BotaDeviceDriver.hpp>

int main(int argc, char** argv)
{
  bota_node::Nodewrap<bota_device_driver::BotaDeviceDriver> node(argc, argv, "bota_device_driver", 2, true);
  node.execute();
  return 0;
}
