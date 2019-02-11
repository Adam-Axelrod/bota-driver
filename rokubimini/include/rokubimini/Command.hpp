#pragma once

#include <any_measurements/Time.hpp>
#include <any_measurements/Wrench.hpp>

namespace rokubimini {

// Todo clarification of bools
class Command {
public:
  using WrenchType = any_measurements::Wrench;

  Command() = default;
  virtual ~Command() = default;

  bool isSetAsZeroTare() const {
    return setAsZeroTare_;
  }

  void setAsZeroTare(bool setAsZeroTare) {
    setAsZeroTare_ = setAsZeroTare;
  }

  bool isResetTareLoad() const {
    return resetTareLoad_;
  }

  void setResetTareLoad(bool resetTareLoad) {
    resetTareLoad_ = resetTareLoad;
  }

  const WrenchType& getZeroTare() const { return zeroTare_; }
  WrenchType& getZeroTare() { return zeroTare_; }

  void setStamp(const any_measurements::Time& stamp) {
    stamp_ = stamp;
  }

  const any_measurements::Time& getStamp() const {
    return stamp_;
  }

protected:
  any_measurements::Time stamp_;
  bool setAsZeroTare_{false};
  bool resetTareLoad_{false};
  WrenchType zeroTare_;

};


  
}
