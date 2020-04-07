#pragma once

// std
#include <cstdint>

// rokubimini
#include <rokubimini/setup/Rokubimini.hpp>

namespace rokubimini {
namespace serial {
namespace setup {

using Rokubimini = rokubimini::setup::Rokubimini;
class RokubiminiSerial : public Rokubimini {
 public:

  RokubiminiSerial() = default;
  ~RokubiminiSerial() override = default;

  void fromFile(const yaml_tools::YamlNode& yamlNode, const std::string& setupFile) override;
  
  std::string serialPort_{"/dev/ttyUSB0"};
  uint32_t baudRate_{0};
};
}  // namespace setup
}  // namespace serial
}  // namespace rokubimini
