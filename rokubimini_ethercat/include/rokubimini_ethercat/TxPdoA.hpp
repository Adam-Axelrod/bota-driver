#pragma once


// std
#include <cstdint>


namespace rokubimini {
namespace ethercat {

typedef union {
  uint32_t uinteger;
  float floating;
} uint_float_union;

// struct TxPdoA
// {
//   // TODO change uint32_t to float
//   uint8_t Status;
//   uint32_t Warnings_Errors_Fatals;
//   uint64_t Timestamp;
//   uint_float_union Force_x;
//   uint_float_union Force_y;
//   uint_float_union Force_z;
//   uint_float_union Torque_x;
//   uint_float_union Torque_y;
//   uint_float_union Torque_z;
//   uint8_t Force_Torque_Saturated;
//   uint_float_union Acceleration_x;
//   uint_float_union Acceleration_y;
//   uint_float_union Acceleration_z;
//   uint8_t Acceleration_Saturated;
//   uint_float_union Angular_Rate_x;
//   uint_float_union Angular_Rate_y;
//   uint_float_union Angular_Rate_z;
//   uint8_t Angular_Rate_Saturated;
//   uint_float_union Temperature;
// } __attribute__((packed));


struct TxPdoA {
  // TODO change uint32_t to float
  uint8_t status_;
  uint32_t warningsErrorsFatals_;
  uint64_t timeStamp_;
  float forceX_;
  float forceY_;
  float forceZ_;
  float torqueX_;
  float torqueY_;
  float torqueZ_;
  uint8_t forceTorqueSaturated_;
  float accelerationX_;
  float accelerationY_;
  float accelerationZ_;
  uint8_t accelerationSaturated_;
  float angularRateX_;
  float angularRateY_;
  float angularRateZ_;
  uint8_t angularRateSaturated_;
  float temperature_;
} __attribute__((packed));

// struct TxPdoA
// {
//   uint32_t statusword_ = 0;
//   uint16_t measuredTemperature_ = 0;
//   uint16_t measuredMotorVoltage_ = 0;
//   double measuredMotorPosition_ = 0.0;
//   double measuredGearPosition_ = 0.0;
//   double measuredJointPosition_ = 0.0;
//   float measuredMotorCurrent_ = 0.0;
//   float measuredMotorVelocity_ = 0.0;
//   float measuredGearVelocity_ = 0.0;
//   float measuredJointVelocity_ = 0.0;
//   float measuredJointAcceleration_ = 0.0;
//   float measuredJointTorque_ = 0.0;
// } __attribute__((packed));


}
} // rokubimini_ethercat
