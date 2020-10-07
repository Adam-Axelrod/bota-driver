#include <bota_device_driver/BotaDeviceProduction.hpp>

int main(int argc, char** argv)
{
  any_node::Nodewrap<bota_device_driver::BotaDeviceProduction> node(argc, argv, "bota_device_production", 2, true);
  node.execute();
  return 0;
}
