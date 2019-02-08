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

  const kindr::QuaternionD& getOrientation() const { return orientation_; }
  kindr::QuaternionD& getOrientation() { return orientation_; }  

  const ImuType& getExternalImu() const { return externalImu_; }
  ImuType& getExternalImu() { return externalImu_; }

  const kindr::QuaternionD& getExternalOrientation() const { return externalOrientation_; }
  kindr::QuaternionD& getExternalOrientation() { return externalOrientation_; }    

  const Statusword& getStatusword() const { return statusword_; }

  void setStatusword(const Statusword& statusword) {
    statusword_ = statusword;
  }

protected:
  ImuType imu_;
  WrenchType wrench_;
  kindr::QuaternionD orientation_;
  ImuType externalImu_;
  kindr::QuaternionD externalOrientation_;
  bool isForceTorqueSaturated_;
  Statusword statusword_;

};


  
}
