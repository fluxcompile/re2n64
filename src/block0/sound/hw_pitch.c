#include "common/common.h"

uchar D_80135CD4[44] = {
  137, 206, 22, 127, 162, 201, 28, 100, 231, 245, 29, 103, 162, 198, 11, 110, 231, 151, 78, 36, 245, 150, 87, 50, 254,
  167, 120, 11, 199, 167, 120, 11, 199, 167, 120, 11, 0, 0, 0, 0, 0, 0, 0, 0
};

ulong hwFrq2Pitch(ulong n) {
  return (float)n * 4096.0f / synthMixFrq;
}

uchar *func_800A5D90(void) {
  return D_80135CD4;
}
