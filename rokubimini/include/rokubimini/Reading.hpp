#pragma once

#include <any_measurements/Imu.hpp>
#include <any_measurements/Wrench.hpp>

#include <rokubimini/Statusword.hpp>

namespace rokubimini {

class Reading {
 public:
  using ImuType = any_measurements::Imu;
  using WrenchType = any_measurements::Wrench;

  Reading() = default;
  virtual ~Reading() = default;

  const ImuType& getImu() const { return imu_; }
  ImuType& getImu() { return imu_; }

  const WrenchType& getWrench() const { return wrench_; }
  WrenchType& getWrench() { return wrench_; }

  const ImuType& getExternalImu() const { return externalImu_; }
  ImuType& getExternalImu() { return externalImu_; }

  const Statusword& getStatusword() const { return statusword_; }

  void setStatusword(const Statusword& statusword) { statusword_ = statusword; }

  bool isForceTorqueSaturated() const { return isForceTorqueSaturated_; }
  void setForceTorqueSaturated(const bool isForceTorqueSaturated) { isForceTorqueSaturated_ = isForceTorqueSaturated; }

  float getTemperature() const { return temperature_; }
  void setTemperature(const float temperature) { temperature_ = temperature; }

 protected:
  ImuType imu_;
  WrenchType wrench_;
  ImuType externalImu_;
  bool isForceTorqueSaturated_{false};
  float temperature_;
  Statusword statusword_;
};

}  // namespace rokubimini
