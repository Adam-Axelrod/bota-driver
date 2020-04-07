#pragma once

// std
#include <memory>
#include <mutex>

// rokubimini
#include <rokubimini/setup/Rokubimini.hpp>
#include <rokubimini/setup/Setup.hpp>
#include <rokubimini_serial/setup/RokubiminiSerial.hpp>
#include <rokubimini_serial/RokubiminiSerial.hpp>

#include <rokubimini_bus_manager/BusManager.hpp>
namespace rokubimini
{
namespace serial
{

class RokubiminiManager;

class RokubiminiSerialBusManager : public RokubiminiBusManager
{
public:
  RokubiminiSerialBusManager() = default;
  ~RokubiminiSerialBusManager() = default;

  // using RokubiminiBusManager::loadSetup;
  bool loadSetup(std::vector<std::shared_ptr<rokubimini::Rokubimini>>  &rokubiminis) override;

  using RokubiminiBusManager::addRokubiminiToBus;
  bool addRokubiminiToBus(
      RokubiminiSerial*rokubimini,
      const std::shared_ptr<setup::RokubiminiSerial> rokubiminiSerialSetup) const;
};

using RokubiminiSerialBusManagerPtr = std::shared_ptr<RokubiminiSerialBusManager>;

} // namespace serial
} // namespace rokubimini