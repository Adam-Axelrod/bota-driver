#pragma once

#include <any_measurements/Wrench.hpp>

namespace rokubimini {

// Todo clarification of bools
class Command {
public:
  using WrenchType = kindr::WrenchD;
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

protected:
  bool setAsZeroTare_{false};
  bool resetTareLoad_{false};
  WrenchType zeroTare_;

};


  
}
