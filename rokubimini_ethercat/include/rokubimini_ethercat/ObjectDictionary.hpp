#pragma once

// std
#include <cstdint>

/*!
 * Object dictionary:
 *   ID = index (16 bit)
 *   SID = sub-index (8 bit)
 *   BIT = bit index
 *   VAL = pre-defined values
 */


#define OD_TX_PDO_ID_VAL_A (uint16_t(0x6000))
#define OD_TX_PDO_ID_VAL_B (uint16_t(0x6001))
#define OD_TX_PDO_ID_VAL_C (uint16_t(0x6002))

#define OD_RX_PDO_ID_VAL_A (uint16_t(0x7000))
#define OD_RX_PDO_ID_VAL_B (uint16_t(0x7001))
#define OD_RX_PDO_ID_VAL_C (uint16_t(0x7002))

#define OD_TARE_LOAD_OFFSET_ID (uint16_t(0x8000))
#define OD_FORCE_TORQUE_OFFSET_ID (uint16_t(0x8001))
#define OD_ACCELERATION_OFFSET_ID (uint16_t(0x8002))
#define OD_ANGULAR_RATE_OFFSET_ID (uint16_t(0x8003))
#define OD_ACCELERATION_RANGE_ID (uint16_t(0x8004))
#define OD_ANGULAR_RATE_RANGE_ID (uint16_t(0x8005))
#define OD_FORCE_TORQUE_FILTER_ID (uint16_t(0x8006))
#define OD_ACCELERATION_FILTER_ID (uint16_t(0x8007))
#define OD_ANGULAR_RATE_FILTER_ID (uint16_t(0x8008))
#define OD_CONFIGURATION_ID (uint16_t(0x8010))
#define OD_SAMPLING_RATE_ID (uint16_t(0x8011))
#define OD_COORDINATE_SYSTEM_CONFIGURATION_ID (uint16_t(0x8012))
#define OD_INERTIA_CONFIGURATION_ID (uint16_t(0x8013))
#define OD_CALIBRATION_ID (uint16_t(0x8022))
#define OD_RESET_TO_FACTORY_CONFIG_ID (uint16_t(0x802F))

#define OD_SENSOR_CONFIGURATION_ID (uint16_t(0x8010))
#define OD_SENSOR_CONFIGURATION_SID_CALIBRATION_MATRIX (uint8_t(0x01))
#define OD_SENSOR_CONFIGURATION_SID_TEMPERATURE_COMPENSATION (uint8_t(0x02))
#define OD_SENSOR_CONFIGURATION_SID_IMU_ACTIVE (uint8_t(0x03))
#define OD_SENSOR_CONFIGURATION_SID_COORD_SYSTEM_CONFIGURATION (uint8_t(0x04))
#define OD_SENSOR_CONFIGURATION_SID_INERTIA_COMPENSATION (uint8_t(0x05))
#define OD_SENSOR_CONFIGURATION_SID_ORIENTATION_ESTIMATION (uint8_t(0x06))