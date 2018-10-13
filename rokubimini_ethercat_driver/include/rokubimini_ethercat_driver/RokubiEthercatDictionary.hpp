#ifndef __ROKUBI_ETHERCAT_DICTIONARY__
#define __ROKUBI_ETHERCAT_DICTIONARY__

#define IDX_CALIBRATION_DATA        0X2021
#define   SUBIDX_FORCE_UNIT           0X2F
#define   SUBIDX_TORQUE_UNIT          0X30
#define   SUBIDX_CNT_PER_FORCE        0X37
#define   SUBIDX_CNT_PER_TORQUE       0X38

#define IDX_DIAGNOSTIC_READINGS     0X2080
#define   SUBIDX_SUPPLY_VOLTAGE       0X01
#define   SUBIDX_TEMPERATURE          0X02
#define   SUBIDX_STATUS_MSG           0X03

// TxPDO

#define IDX_READINGS                0X6000
#define   SUBIDX_FX                   0X01
#define   SUBIDX_FY                   0X02
#define   SUBIDX_FZ                   0X03
#define   SUBIDX_TX                   0X04
#define   SUBIDX_TY                   0X05
#define   SUBIDX_TZ                   0X06

#define IDX_STATUS_CODE             0X6010
#define IDX_SAMPLE_COUNTER          0X6020
#define IDX_GAGE_READINGS           0X6030
#define IDX_CONTROL_CODES           0X7010
#define   SUBIDX_C1                   0X01
#define   SUBIDX_C2                   0X02


// RxPDO

#define IDX_SET_ZERO_TARE           0x7000
#define   SUBIDX_SET_ZERO_TARE        0x00
#define   SET_ZERO_TARE               0x01



// SDO

#define IDX_CONFIG                  0x8010
#define   SUBIDX_CAL_ACTIVE           0x01

#define IDX_DEVICE_SPECIFICS        0x8022
#define   SUBIDX_PASSPHRASE           0X01
#define   SUBIDX_CALMAT00             0X02
#define   SUBIDX_CALMAT01             0X03
#define   SUBIDX_CALMAT02             0X04
#define   SUBIDX_CALMAT03             0X05
#define   SUBIDX_CALMAT04             0X06
#define   SUBIDX_CALMAT05             0X07
#define   SUBIDX_CALMAT10             0X08
#define   SUBIDX_CALMAT11             0X09
#define   SUBIDX_CALMAT12             0X0A
#define   SUBIDX_CALMAT13             0X0B
#define   SUBIDX_CALMAT14             0X0C
#define   SUBIDX_CALMAT15             0X0D
#define   SUBIDX_CALMAT20             0X0E
#define   SUBIDX_CALMAT21             0X0F
#define   SUBIDX_CALMAT22             0X10
#define   SUBIDX_CALMAT23             0X11
#define   SUBIDX_CALMAT24             0X12
#define   SUBIDX_CALMAT25             0X13
#define   SUBIDX_CALMAT30             0X14
#define   SUBIDX_CALMAT31             0X15
#define   SUBIDX_CALMAT32             0X16
#define   SUBIDX_CALMAT33             0X17
#define   SUBIDX_CALMAT34             0X18
#define   SUBIDX_CALMAT35             0X19
#define   SUBIDX_CALMAT40             0X1A
#define   SUBIDX_CALMAT41             0X1B
#define   SUBIDX_CALMAT42             0X1C
#define   SUBIDX_CALMAT43             0X1D
#define   SUBIDX_CALMAT44             0X1E
#define   SUBIDX_CALMAT45             0X1F
#define   SUBIDX_CALMAT50             0X20
#define   SUBIDX_CALMAT51             0X21
#define   SUBIDX_CALMAT52             0X22
#define   SUBIDX_CALMAT53             0X23
#define   SUBIDX_CALMAT54             0X24
#define   SUBIDX_CALMAT55             0X25
#define   SUBIDX_OFFSET1              0X27


#define   SUBIDX_FIRMWARE_VERSION     0X4E


/* Inputs */

//struct Sensor_Data {
//  uint8_t Status;
//  uint32_t Warnings_Errors_Fatals;
//  uint64_t Timestamp;
//  float Force_x;
//  float Force_y;
//  float Force_z;
//  float Torque_x;
//  float Torque_y;
//  float Torque_z;
//  uint8_t Force_Torque_Saturated;
//  float Acceleration_x;
//  float Acceleration_y;
//  float Acceleration_z;
//  uint8_t Acceleration_Saturated;
//  float Angular_Rate_x;
//  float Angular_Rate_y;
//  float Angular_Rate_z;
//  uint8_t Angular_Rate_Saturated;
//  float Temperature;
//};

struct Sensor_Data_with_Orientation {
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
};

struct Sensor_Data_with_External_IMU {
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
};


/* Outputs */
typedef struct
{
   uint8_t Set_as_Zero_TARE;
   float Set_Load[6];
   uint8_t Reset_TARE_Reset_Load;
} Wbuffer;


/* Parameters */
struct _Cbuffer {
  float TARE_Load_Offset[6];
  float Force_Torque_Offset[6];
  float Acceleration_Offset[6];
  float Angular_Rate_Offset[6];
  uint8_t Acceleration_Range;
  uint8_t Angular_Rate_Range;
  uint32_t Force_Torque_Filter;
  uint8_t Acceleration_Filter;
  uint8_t Angular_Rate_Filter;
  uint8_t Sampling_Rate;
  float Coordinate_System_Configuration[6];
  float Inertia_Configuration[23];
  uint8_t Reset_to_Factory_Configuration;
};

struct Configuration {
  uint8_t Force_Torque_Calibration_Matrix_Active;
  uint8_t Force_Torque_Temperature_Compensation_Active;
  uint8_t IMU_Active;
  uint8_t Coordinate_System_Configuration_Active;
  uint8_t Inertia_and_Gravity_Compensation_Active;
  uint8_t Orientation_Estimation_Active;
};

struct Calibration {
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
};


#endif
