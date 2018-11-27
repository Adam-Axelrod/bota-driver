#ifndef SERIAL_NUMBER_
#define SERIAL_NUMBER_

#include <cstdint>

void load_calibration_matrix(float* CalMat) {

  float calmat[36] = {0.000, 0.00, 0.00, 0.007, 0.001, 0.001,
      0.00, 0.00, 0.00, 0.001, 0.001, 0.007,

      0.001, 0.001, 0.001, 0.00, 0.00, 0.00,

      0.001, 0.001, 0.00, 0.00, 0.001, 0.00,

      0.00, 0.001, 0.001, 0.00, 0.00, 0.00,

      0.00, 0.00, 0.00, 0.001, 0.001, 0.001,
  };
for (int i =0; i<36; i++){
  CalMat[i] = calmat[i];

}


}


#endif
