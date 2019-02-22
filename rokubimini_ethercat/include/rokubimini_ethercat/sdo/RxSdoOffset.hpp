#pragma once

// std
#include <cstdint>

namespace rokubimini {
namespace ethercat {
namespace sdo {

// Not sure if needed
struct RxSdoOffset {
  float Force_Torque_Calibration_Offset_Fx_{0.0};
  float Force_Torque_Calibration_Offset_Fy_{0.0};
  float Force_Torque_Calibration_Offset_Fz_{0.0};
  float Force_Torque_Calibration_Offset_Tx_{0.0};
  float Force_Torque_Calibration_Offset_Ty_{0.0};
  float Force_Torque_Calibration_Offset_Tz_{0.0};
} __attribute__((packed));

}
}  // namespace ethercat
}  // namespace rokubimini
