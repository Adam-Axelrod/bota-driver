#ifndef __UTYPES_H__
#define __UTYPES_H__

#include <cc.h>

/* Inputs */
CC_PACKED_BEGIN
typedef struct
{
   CC_PACKED_BEGIN
   struct
   {
      uint8_t Status;
      uint32_t Warnings_Errors_Fatals;
      uint64_t Timestamp;
      float Force_x;
      float Force_y;
      float Force_z;
      float Torque_x;
      float Torque_y;
      float Torque_z;
      uint8_t Force_Torque_Saturated;
      float Acceleration_x;
      float Acceleration_y;
      float Acceleration_z;
      uint8_t Acceleration_Saturated;
      float Angular_Rate_x;
      float Angular_Rate_y;
      float Angular_Rate_z;
      uint8_t Angular_Rate_Saturated;
      float Temperature;
   } CC_PACKED Sensor_Data;
   CC_PACKED_END
   CC_PACKED_BEGIN
   struct
   {
      uint8_t Status;
      uint32_t Warnings_Errors_Fatals;
      uint64_t Timestamp;
      float Force_x;
      float Force_y;
      float Force_z;
      float Torque_x;
      float Torque_y;
      float Torque_z;
      uint8_t Force_Torque_Saturated;
      float Acceleration_x;
      float Acceleration_y;
      float Acceleration_z;
      uint8_t Acceleration_Saturated;
      float Angular_Rate_x;
      float Angular_Rate_y;
      float Angular_Rate_z;
      uint8_t Angular_Rate_Saturated;
      float Temperature;
      float Orientation_Estimate_x;
      float Orientation_Estimate_y;
      float Orientation_Estimate_z;
      float Force_x_in_World_Frame;
      float Force_y_in_World_Frame;
      float Force_z_in_World_Frame;
      float Torque_x_in_World_Frame;
      float Torque_y_in_World_Frame;
      float Torque_z_in_World_Frame;
   } CC_PACKED Sensor_Data_with_Orientation;
   CC_PACKED_END
   CC_PACKED_BEGIN
   struct
   {
      uint8_t Status;
      uint32_t Warnings_Errors_Fatals;
      uint64_t Timestamp;
      float Force_x;
      float Force_y;
      float Force_z;
      float Torque_x;
      float Torque_y;
      float Torque_z;
      uint8_t Force_Torque_Saturated;
      float Acceleration_x;
      float Acceleration_y;
      float Acceleration_z;
      uint8_t Acceleration_Saturated;
      float Angular_Rate_x;
      float Angular_Rate_y;
      float Angular_Rate_z;
      uint8_t Angular_Rate_Saturated;
      float Temperature;
      float Orientation_Estimate_x;
      float Orientation_Estimate_y;
      float Orientation_Estimate_z;
      float Force_x_in_World_Frame;
      float Force_y_in_World_Frame;
      float Force_z_in_World_Frame;
      float Torque_x_in_World_Frame;
      float Torque_y_in_World_Frame;
      float Torque_z_in_World_Frame;
      float External_Acceleration_x;
      float External_Acceleration_y;
      float External_Acceleration_z;
      uint8_t External_Acceleration_Saturated;
      float External_Angular_Rate_x;
      float External_Angular_Rate_y;
      float External_Angular_Rate_z;
      uint8_t External_Angular_Rate_Saturated;
      float External_Orientation_Estimate_x;
      float External_Orientation_Estimate_y;
      float External_Orientation_Estimate_z;
      float Relative_Orientation_x;
      float Relative_Orientation_y;
      float Relative_Orientation_z;
   } CC_PACKED Sensor_Data_with_External_IMU;
   CC_PACKED_END
} CC_PACKED _Rbuffer;
CC_PACKED_END

/* Outputs */
CC_PACKED_BEGIN
typedef struct
{
   uint8_t Set_as_Zero_TARE;
   float Set_Load[6];
   uint8_t Reset_TARE_Reset_Load;
} CC_PACKED _Wbuffer;
CC_PACKED_END

/* Parameters */
CC_PACKED_BEGIN
typedef struct
{
   float TARE_Load_Offset[6];
   float Force_Torque_Offset[6];
   float Acceleration_Offset[6];
   float Angular_Rate_Offset[6];
   uint8_t Acceleration_Range;
   uint8_t Angular_Rate_Range;
   uint32_t Force_Torque_Filter;
   uint8_t Acceleration_Filter;
   uint8_t Angular_Rate_Filter;
   CC_PACKED_BEGIN
   struct
   {
      uint8_t Force_Torque_Calibration_Matrix_Active;
      uint8_t Force_Torque_Temperature_Compensation_Active;
      uint8_t IMU_Active;
      uint8_t Coordinate_System_Configuration_Active;
      uint8_t Inertia_and_Gravity_Compensation_Active;
      uint8_t Orientation_Estimation_Active;
   } CC_PACKED Configuration;
   CC_PACKED_END
   uint8_t Sampling_Rate;
   float Coordinate_System_Configuration[6];
   float Inertia_Configuration[23];
   CC_PACKED_BEGIN
   struct
   {
      uint32_t Passphrase;
      float Force_Torque_Calibration_Matrix_0_0;
      float Force_Torque_Calibration_Matrix_0_1;
      float Force_Torque_Calibration_Matrix_0_2;
      float Force_Torque_Calibration_Matrix_0_3;
      float Force_Torque_Calibration_Matrix_0_4;
      float Force_Torque_Calibration_Matrix_0_5;
      float Force_Torque_Calibration_Matrix_1_0;
      float Force_Torque_Calibration_Matrix_1_1;
      float Force_Torque_Calibration_Matrix_1_2;
      float Force_Torque_Calibration_Matrix_1_3;
      float Force_Torque_Calibration_Matrix_1_4;
      float Force_Torque_Calibration_Matrix_1_5;
      float Force_Torque_Calibration_Matrix_2_0;
      float Force_Torque_Calibration_Matrix_2_1;
      float Force_Torque_Calibration_Matrix_2_2;
      float Force_Torque_Calibration_Matrix_2_3;
      float Force_Torque_Calibration_Matrix_2_4;
      float Force_Torque_Calibration_Matrix_2_5;
      float Force_Torque_Calibration_Matrix_3_0;
      float Force_Torque_Calibration_Matrix_3_1;
      float Force_Torque_Calibration_Matrix_3_2;
      float Force_Torque_Calibration_Matrix_3_3;
      float Force_Torque_Calibration_Matrix_3_4;
      float Force_Torque_Calibration_Matrix_3_5;
      float Force_Torque_Calibration_Matrix_4_0;
      float Force_Torque_Calibration_Matrix_4_1;
      float Force_Torque_Calibration_Matrix_4_2;
      float Force_Torque_Calibration_Matrix_4_3;
      float Force_Torque_Calibration_Matrix_4_4;
      float Force_Torque_Calibration_Matrix_4_5;
      float Force_Torque_Calibration_Matrix_5_0;
      float Force_Torque_Calibration_Matrix_5_1;
      float Force_Torque_Calibration_Matrix_5_2;
      float Force_Torque_Calibration_Matrix_5_3;
      float Force_Torque_Calibration_Matrix_5_4;
      float Force_Torque_Calibration_Matrix_5_5;
      float Force_Torque_Calibration_Temperature;
      float Force_Torque_Calibration_Offset_Fx;
      float Force_Torque_Calibration_Offset_Fy;
      float Force_Torque_Calibration_Offset_Fz;
      float Force_Torque_Calibration_Offset_Tx;
      float Force_Torque_Calibration_Offset_Ty;
      float Force_Torque_Calibration_Offset_Tz;
      uint8_t ADC_Range;
      float Thermistor_Calibration_0;
      float Thermistor_Calibration_1;
      float Force_Torque_Temperature_Gain_0;
      float Force_Torque_Temperature_Gain_1;
      float Force_Torque_Temperature_Gain_2;
      float Force_Torque_Temperature_Gain_3;
      float Force_Torque_Temperature_Gain_4;
      float Force_Torque_Temperature_Gain_5;
      float Acceleration_Calibration_Offset_x;
      float Acceleration_Calibration_Offset_y;
      float Acceleration_Calibration_Offset_z;
      float External_Acceleration_Calibration_Offset_x;
      float External_Acceleration_Calibration_Offset_y;
      float External_Acceleration_Calibration_Offset_z;
      float Angular_Rate_Calibration_Offset_x;
      float Angular_Rate_Calibration_Offset_y;
      float Angular_Rate_Calibration_Offset_z;
      float External_Angular_Rate_Calibration_Offset_x;
      float External_Angular_Rate_Calibration_Offset_y;
      float External_Angular_Rate_Calibration_Offset_z;
      float Sensor_Inertia_Mass;
      float Sensor_Inertia_Dx;
      float Sensor_Inertia_Dy;
      float Sensor_Inertia_Dz;
      float Sensor_Inertia_Ixx;
      float Sensor_Inertia_Iyy;
      float Sensor_Inertia_Izz;
      float Sensor_Inertia_Ixy;
      float Sensor_Inertia_Iyz;
      float Sensor_Inertia_Ixz;
      uint32_t Calibration_Date;
      uint8_t Serial_Number[12];
      uint8_t Firmware_Version[12];
   } CC_PACKED Calibration;
   CC_PACKED_END
   uint8_t Reset_to_Factory_Configuration;
} CC_PACKED _Cbuffer;
CC_PACKED_END

/* Manufacturer specific data */
CC_PACKED_BEGIN
typedef struct
{
} CC_PACKED _Mbuffer;
CC_PACKED_END

extern _Rbuffer Rb;
extern _Wbuffer Wb;
extern _Cbuffer Cb;
extern _Mbuffer Mb;

#endif /* __UTYPES_H__ */
