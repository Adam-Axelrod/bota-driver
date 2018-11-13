#ifndef SERIAL_NUMBER_
#define SERIAL_NUMBER_

#include <cstdint>

void load_calibration_matrix(float* CalMat) {

  float calmat[36] = {1.00, 1.00, 1.00, 1.00, 1.00, 1.00,
      1.00, 1.00, 1.00, 1.00, 1.00, 1.00,

      1.00, 1.00, 1.00, 1.00, 1.00, 1.00,

      1.00, 1.00, 1.00, 1.00, 1.00, 1.00,

      1.00, 1.00, 1.00, 1.00, 1.00, 1.00,

      1.00, 1.00, 1.00, 1.00, 1.00, 1.00,
  };
for (int i =0; i<36; i++){
  CalMat[i] = calmat[i];

}


}


#endif
