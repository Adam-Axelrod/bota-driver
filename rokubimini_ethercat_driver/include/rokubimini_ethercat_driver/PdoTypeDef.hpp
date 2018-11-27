
#ifndef ROKUBI_PDO_TYPEDEF_HPP
#define ROKUBI_PDO_TYPEDEF_HPP

#include <cstdint>


/*
 * MACROS
 */

#define IDX_CALIBRATION_DATA        0X2021
#define   SUBIDX_FORCE_UNIT           0X2F
#define   SUBIDX_TORQUE_UNIT          0X30
#define   SUBIDX_CNT_PER_FORCE        0X37
#define   SUBIDX_CNT_PER_TORQUE       0X38

#define IDX_DIAGNOSTIC_READINGS     0X2080
#define   SUBIDX_SUPPLY_VOLTAGE       0X01
#define   SUBIDX_TEMPERATURE          0X02
#define   SUBIDX_STATUS_MSG           0X03


// TxPDO - MACROS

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


// RxPDO - MACROS

#define IDX_SET_ZERO_TARE           0x7000
#define   SUBIDX_SET_ZERO_TARE        0x00
#define   SET_ZERO_TARE               0x01


// SDO - MACROS

#define IDX_CONFIG                  0x8010
#define   SUBIDX_CAL_ACTIVE           0x01


#define IDX_SAMPLING_RATE           0x8011
#define   SUBIDX_SAMPLING_RATE        0x00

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

#define IDX_FORCE_TORQUE_FILTER       0x8006



namespace rokubimini_ethercat{

template <typename T>
struct object_t{
  uint16_t Index;
  uint8_t SubIndex;
  T Value;
};

typedef union {
  uint32_t uinteger;
  float floating;
} uint_float_union;



/*
 * Inputs TxPDO #whatwereadfromthesensor
 */

struct TxPdoRawData{

  TxPdoRawData():
    force_x(0),
    force_y(0),
    force_z(0),
    torque_x(0),
    torque_y(0),
    torque_z(0)
  {
    Status =0;
    Warnings_Errors_Fatals=0;
    Timestamp=0;
    Force_x.uinteger=0;
    Force_y.uinteger=0;
    Force_z.uinteger=0;
    Torque_x.uinteger=0;
    Torque_y.uinteger=0;
    Torque_z.uinteger=0;
    Force_Torque_Saturated=0;
    Acceleration_x.uinteger=0;
    Acceleration_y.uinteger=0;
    Acceleration_z.uinteger=0;
    Acceleration_Saturated=0;
    Angular_Rate_x.uinteger=0;
    Angular_Rate_y.uinteger=0;
    Angular_Rate_z.uinteger=0;
    Angular_Rate_Saturated=0;
    Temperature.uinteger=0;
  }

  ~TxPdoRawData() {}

  uint32_t force_x;
  uint32_t force_y;
  uint32_t force_z;
  uint32_t torque_x;
  uint32_t torque_y;
  uint32_t torque_z;

  uint8_t Status;
  uint32_t Warnings_Errors_Fatals;
  uint64_t Timestamp;
  uint_float_union Force_x;
  uint_float_union Force_y;
  uint_float_union Force_z;
  uint_float_union Torque_x;
  uint_float_union Torque_y;
  uint_float_union Torque_z;
  uint8_t Force_Torque_Saturated;
  uint_float_union Acceleration_x;
  uint_float_union Acceleration_y;
  uint_float_union Acceleration_z;
  uint8_t Acceleration_Saturated;
  uint_float_union Angular_Rate_x;
  uint_float_union Angular_Rate_y;
  uint_float_union Angular_Rate_z;
  uint8_t Angular_Rate_Saturated;
  uint_float_union Temperature;

};

struct TxPdoData{

  TxPdoData() {}
//    force_x_N(0.0),
//    force_y_N(0.0),
//    force_z_N(0.0),
//  {
//    status.all = 0;
//  }
  ~TxPdoData() {}

  uint_float_union force_x_N;
  uint_float_union force_y_N;
  uint_float_union force_z_N;
  uint_float_union torque_x_Nm;
  uint_float_union torque_y_Nm;
  uint_float_union torque_z_Nm;

  uint_float_union acceleration_x;
  uint_float_union acceleration_y;
  uint_float_union acceleration_z;

  uint_float_union angular_rate_x;
  uint_float_union angular_rate_y;
  uint_float_union angular_rate_z;

};

/*
 * Outputs RxPDO  #whatwesendtothesensor
 */
struct RxPdoRawData{

  RxPdoRawData(){

    Set_as_Zero_TARE = 0;

    Set_Load[0].uinteger= 0;
    Set_Load[1].uinteger= 0;
    Set_Load[2].uinteger= 0;
    Set_Load[3].uinteger= 0;
    Set_Load[4].uinteger= 0;
    Set_Load[5].uinteger= 0;

    Reset_TARE_Reset_Load = 0;

  }

  ~RxPdoRawData() {}

  uint8_t Set_as_Zero_TARE;
  uint_float_union Set_Load[6];
  uint8_t Reset_TARE_Reset_Load;


};

typedef RxPdoRawData RxPdoData;


/*
 * SDO  #whatwesendtothesensor
 */
struct SdoData{



  SdoData(){


    for (int i =0; i<36; i++){
      Force_Torque_Calibration_Matrix[i].Index = IDX_DEVICE_SPECIFICS;
    }


    Passphrase.Index = IDX_DEVICE_SPECIFICS;
    Passphrase.SubIndex = SUBIDX_PASSPHRASE;

    Sampling_Rate.Index = IDX_SAMPLING_RATE;
    Sampling_Rate.SubIndex = SUBIDX_SAMPLING_RATE;

    Force_Torque_Calibration_Matrix[0].SubIndex = SUBIDX_CALMAT00;
    Force_Torque_Calibration_Matrix[1].SubIndex = SUBIDX_CALMAT01;
    Force_Torque_Calibration_Matrix[2].SubIndex = SUBIDX_CALMAT02;
    Force_Torque_Calibration_Matrix[3].SubIndex = SUBIDX_CALMAT03;
    Force_Torque_Calibration_Matrix[4].SubIndex = SUBIDX_CALMAT04;
    Force_Torque_Calibration_Matrix[5].SubIndex = SUBIDX_CALMAT05;
    Force_Torque_Calibration_Matrix[6].SubIndex = SUBIDX_CALMAT10;
    Force_Torque_Calibration_Matrix[7].SubIndex = SUBIDX_CALMAT11;
    Force_Torque_Calibration_Matrix[8].SubIndex = SUBIDX_CALMAT12;
    Force_Torque_Calibration_Matrix[9].SubIndex = SUBIDX_CALMAT13;
    Force_Torque_Calibration_Matrix[10].SubIndex = SUBIDX_CALMAT14;
    Force_Torque_Calibration_Matrix[11].SubIndex = SUBIDX_CALMAT15;
    Force_Torque_Calibration_Matrix[12].SubIndex = SUBIDX_CALMAT20;
    Force_Torque_Calibration_Matrix[13].SubIndex = SUBIDX_CALMAT21;
    Force_Torque_Calibration_Matrix[14].SubIndex = SUBIDX_CALMAT22;
    Force_Torque_Calibration_Matrix[15].SubIndex = SUBIDX_CALMAT23;
    Force_Torque_Calibration_Matrix[16].SubIndex = SUBIDX_CALMAT24;
    Force_Torque_Calibration_Matrix[17].SubIndex = SUBIDX_CALMAT25;
    Force_Torque_Calibration_Matrix[18].SubIndex = SUBIDX_CALMAT30;
    Force_Torque_Calibration_Matrix[19].SubIndex = SUBIDX_CALMAT31;
    Force_Torque_Calibration_Matrix[20].SubIndex = SUBIDX_CALMAT32;
    Force_Torque_Calibration_Matrix[21].SubIndex = SUBIDX_CALMAT33;
    Force_Torque_Calibration_Matrix[22].SubIndex = SUBIDX_CALMAT34;
    Force_Torque_Calibration_Matrix[23].SubIndex = SUBIDX_CALMAT35;
    Force_Torque_Calibration_Matrix[24].SubIndex = SUBIDX_CALMAT40;
    Force_Torque_Calibration_Matrix[25].SubIndex = SUBIDX_CALMAT41;
    Force_Torque_Calibration_Matrix[26].SubIndex = SUBIDX_CALMAT42;
    Force_Torque_Calibration_Matrix[27].SubIndex = SUBIDX_CALMAT43;
    Force_Torque_Calibration_Matrix[28].SubIndex = SUBIDX_CALMAT44;
    Force_Torque_Calibration_Matrix[29].SubIndex = SUBIDX_CALMAT45;
    Force_Torque_Calibration_Matrix[30].SubIndex = SUBIDX_CALMAT50;
    Force_Torque_Calibration_Matrix[31].SubIndex = SUBIDX_CALMAT51;
    Force_Torque_Calibration_Matrix[32].SubIndex = SUBIDX_CALMAT52;
    Force_Torque_Calibration_Matrix[33].SubIndex = SUBIDX_CALMAT53;
    Force_Torque_Calibration_Matrix[34].SubIndex = SUBIDX_CALMAT54;
    Force_Torque_Calibration_Matrix[35].SubIndex = SUBIDX_CALMAT55;

    force_torque_calibration_matrix_active.Index = IDX_CONFIG;
    force_torque_calibration_matrix_active.SubIndex =  SUBIDX_CAL_ACTIVE;
  }

  ~SdoData() {}

  object_t<uint8_t> Sampling_Rate;
  object_t<uint32_t> Passphrase;
  object_t<float> Force_Torque_Calibration_Matrix[36];
  object_t<uint8_t> force_torque_calibration_matrix_active;

};


}

#endif
