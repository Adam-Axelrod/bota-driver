#pragma once

// std
#include <cstdint>

namespace rokubimini {
namespace ethercat {

// Not sure if needed
struct RxPdo {
  uint8_t setZeroTare_ = 0;
  float setLoad1_ = 0;
  float setLoad2_ = 0;
  float setLoad3_ = 0;
  float setLoad4_ = 0;
  float setLoad5_ = 0;
  float setLoad6_ = 0;
  uint8_t reset_ = 0;

} __attribute__((packed));

}  // namespace ethercat
}  // namespace rokubimini
