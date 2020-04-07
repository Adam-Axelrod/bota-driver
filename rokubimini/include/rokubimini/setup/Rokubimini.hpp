#pragma once

// std
#include <memory>
#include <string>

// yaml tools
#include <yaml_tools/YamlNode.hpp>

// rokubimini
#include "rokubimini/configuration/Configuration.hpp"

namespace rokubimini {
namespace setup {

class Rokubimini {
 public:
  Rokubimini() = default;
  virtual ~Rokubimini() = default;
  virtual void fromFile(const yaml_tools::YamlNode& yamlNode, const std::string& setupFile);

 public:
  std::string name_{"rokubimini"};
  std::uint32_t productCode_{0};
  configuration::Configuration configuration_;
};

}  // namespace setup
}  // namespace rokubimini
