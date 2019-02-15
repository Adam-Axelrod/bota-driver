#pragma once

// std
#include <memory>
#include <vector>

// yaml tools
#include <yaml_tools/YamlNode.hpp>

// rokubimini
#include "rokubimini/configuration/Configuration.hpp"
#include "rokubimini/setup/Rokubimini.hpp"

namespace rokubimini {
namespace setup {

class Setup {
 public:
  Setup();
  virtual ~Setup() = default;
  void fromFile(const std::string& setupFile);
  virtual std::shared_ptr<Rokubimini> createRokubimini() const;

  std::vector<std::shared_ptr<Rokubimini>> rokubiminis_;
};

using SetupPtr = std::shared_ptr<Setup>;

}  // namespace setup
}  // namespace rokubimini
