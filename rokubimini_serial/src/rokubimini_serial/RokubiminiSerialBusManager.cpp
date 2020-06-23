
#include <rokubimini_serial/RokubiminiSerialBusManager.hpp>

namespace rokubimini
{
namespace serial
{
bool RokubiminiSerialBusManager::loadSetup(std::vector<std::shared_ptr<rokubimini::Rokubimini>>& rokubiminis)
{
  // Loop through all Rokubiminis and create their buses.
  for (const auto& rokubimini_setup : attachedRokubiminiSetups_)
  {
    const auto rokubimini_serial_setup = std::dynamic_pointer_cast<setup::RokubiminiSerial>(rokubimini_setup);

    const std::string port = rokubimini_serial_setup->serialPort_;
    if (port.empty())
    {
      MELO_ERROR_STREAM("Rokubimini '" << rokubimini_setup->name_ << "': The name of the port is empty.");
      return false;
    }

    for (const auto& rokubimini : rokubiminis)
    {
      if (rokubimini->getName() == rokubimini_serial_setup->name_)
      {
        auto rokubimini_serial = (RokubiminiSerial*)(rokubimini.get());
        if (!addRokubiminiToBus(rokubimini_serial, rokubimini_serial_setup))
        {
          return false;
        }
      }
    }
  }

  return true;
}

bool RokubiminiSerialBusManager::addRokubiminiToBus(
    RokubiminiSerial* rokubimini, const std::shared_ptr<setup::RokubiminiSerial>& rokubiminiSerialSetup) const
{
  auto impl_ptr = std::make_shared<RokubiminiSerialImpl>(
      rokubiminiSerialSetup->name_, rokubiminiSerialSetup->serialPort_, rokubiminiSerialSetup->baudRate_);

  rokubimini->setImplPointer(impl_ptr);
  return true;
}

}  // namespace serial
}  // namespace rokubimini