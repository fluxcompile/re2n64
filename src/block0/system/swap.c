#include "common/common.h"

ulong Swap16(ulong x) {
  return ((x & 0xff) << 8) | ((x << 16) >> 24);
}

ulong Swap32(ulong x) {
  return (x << 24) | ((x & 0xff00) << 8) | ((x >> 8) & 0xff00) | (x >> 24);
}
