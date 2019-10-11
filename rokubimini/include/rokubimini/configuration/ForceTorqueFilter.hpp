#pragma once

#include <cstdint>

#include <yaml_tools/YamlNode.hpp>

namespace rokubimini {
namespace configuration {

class ForceTorqueFilter {
 public:
  ForceTorqueFilter() = default;
  ForceTorqueFilter(const uint16_t sincFilterSize, const uint8_t chopEnable, const uint8_t skipEnable,
                    const uint8_t fastEnable);

  ~ForceTorqueFilter() = default;

  void fromFile(const yaml_tools::YamlNode& yamlNode);

  uint16_t getSincFilterSize() const { return sincFilterSize_; }
  void setSincFilterSize(const uint16_t sincFilterSize) { sincFilterSize_ = sincFilterSize; }

  uint8_t getChopEnable() const { return chopEnable_; }
  void setChopEnable(const uint8_t chopEnable) { chopEnable_ = chopEnable; }

  uint8_t getSkipEnable() const { return skipEnable_; }
  void setSkipEnable(const uint8_t skipEnable) { skipEnable_ = skipEnable; }

  uint8_t getFastEnable() const { return fastEnable_; }
  void setFastEnable(const uint8_t fastEnable) { fastEnable_ = fastEnable; }

  void print() const;

 private:
  uint16_t sincFilterSize_{64};
  uint8_t chopEnable_{0};
  uint8_t skipEnable_{1};
  uint8_t fastEnable_{0};
};

}  // namespace configuration
}  // namespace rokubimini