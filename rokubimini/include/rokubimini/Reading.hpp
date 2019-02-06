#pragma once


#include <any_measurements/Wrench.hpp>
#include <any_measurements/ImuWithCovariance.hpp>

namespace rokubimini {

class RokubiminiReading {
public:
  using ImuType = any_measurements::ImuWithCovariance;
  using WrenchType = any_measurements::Wrench;
  RokubiminiReading() = default;
  ~RokubiminiReading() = default;

  const ImuType& getImu() const { return imu_; }
  ImuType& getImu() { return imu_; }

  const WrenchType& getWrench() const { return wrench_; }
  WrenchType& getWrench() { return wrench_; }

protected:
  ImuType imu_;
  WrenchType wrench_;

};


  
}
