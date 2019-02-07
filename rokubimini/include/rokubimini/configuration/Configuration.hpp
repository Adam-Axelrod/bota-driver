#pragma once

#include <climits>
#include <string>
#include <mutex>

#include <yaml_tools/YamlNode.hpp>

namespace rokubimini {
namespace configuration{ 


class Configuration {
public:
  Configuration() = default;
  Configuration(const Configuration& other);
  virtual ~Configuration() = default;

  Configuration& operator=(const Configuration& other);

  void fromFile(const std::string& path);

  void setSetReadingToNanOnDisconnect(const bool setReadingToNanOnDisconnect);
  bool getSetReadingToNanOnDisconnect() const;

  void setMaxCommandAge(const double maxCommandAge);
  double getMaxCommandAge() const;

  void setAutoStageLastCommand(const bool keepSendingLastCommand);
  bool getAutoStageLastCommand() const;

protected:
  mutable std::recursive_mutex mutex_;
  // No idea what to put here
  double maxCommandAge_{std::numeric_limits<double>::infinity()};
  bool autoStageLastCommand_{true};
  bool setReadingToNanOnDisconnect_{true};

};

}

}