#pragma once

#include <climits>
#include <string>

#include <yaml_tools/YamlNode.hpp>

namespace rokubimini {
namespace configuration{ 


class Configuration {
public:
  Configuration();
  Configuration(const Configuration& other);
  virtual ~Configuration() = default;

  Configuration& operator=(const Configuration& other);

  void fromFile(const std::string& path);

protected:
  // No idea what to put here
  double maxCommandAge_{std::numeric_limits<double>::infinity()};
  bool autoStageLastCommand_{true};
  bool setReadingToNanOnDisconnect_{true};

};

}

}