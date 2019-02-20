#pragma once

#include <any_measurements/Imu.hpp>
#include <any_measurements/Wrench.hpp>

#include <rokubimini/Statusword.hpp>

namespace rokubimini {

class Reading {
 public:
  using ImuType = any_measurements::Imu;
  using WrenchType = any_measurements::Wrench;
  using Quaternion = kindr::RotationQuaternionD;

  Reading() = default;
  virtual ~Reading() = default;

  const ImuType& getImu() const { return imu_; }
  ImuType& getImu() { return imu_; }

  const WrenchType& getWrench() const { return wrench_; }
  WrenchType& getWrench() { return wrench_; }

  const Quaternion& getOrientation() const { return orientation_; }
  Quaternion& getOrientation() { return orientation_; }

  const ImuType& getExternalImu() const { return externalImu_; }
  ImuType& getExternalImu() { return externalImu_; }

  const Quaternion& getExternalOrientation() const { return externalOrientation_; }
  Quaternion& getExternalOrientation() { return externalOrientation_; }

  const Statusword& getStatusword() const { return statusword_; }

  void setStatusword(const Statusword& statusword) { statusword_ = statusword; }

  bool isForceTorqueSaturated() const { return isForceTorqueSaturated_; }
  void setForceTorqueSaturated(const bool isForceTorqueSaturated) { isForceTorqueSaturated_ = isForceTorqueSaturated; }

 protected:
  ImuType imu_;
  WrenchType wrench_;
  Quaternion orientation_;
  ImuType externalImu_;
  Quaternion externalOrientation_;
  bool isForceTorqueSaturated_{false};
  Statusword statusword_;
};

}  // namespace rokubimini
