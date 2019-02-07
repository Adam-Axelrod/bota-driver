#pragma once


#include <any_measurements/Wrench.hpp>
#include <any_measurements/ImuWithCovariance.hpp>

#include <rokubimini/Statusword.hpp>

namespace rokubimini {

class Reading {
public:
  using ImuType = any_measurements::ImuWithCovariance;
  using WrenchType = any_measurements::Wrench;
  Reading() = default;
  virtual ~Reading() = default;

  const ImuType& getImu() const { return imu_; }
  ImuType& getImu() { return imu_; }

  const WrenchType& getWrench() const { return wrench_; }
  WrenchType& getWrench() { return wrench_; }

  const Statusword& getStatusword() const { return statusword_; }

  void setStatusword(const Statusword& statusword) {
    statusword_ = statusword;
  }

protected:
  ImuType imu_;
  WrenchType wrench_;
  bool isForceTorqueSaturated_;
  Statusword statusword_;

};


  
}
