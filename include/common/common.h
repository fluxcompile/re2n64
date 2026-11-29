#ifndef COMMON_COMMON_H
#define COMMON_COMMON_H

#include "common/types.h"
#include "common/items.h"
#include "common/globals.h"
#include "common/functions.h"

#define BSS __attribute__((section(".bss")))

static inline long Abs(long x) {
  return x < 0 ? -x : x;
}

static inline float Fabs_f(float x) {
  return (x < 0) ? -x : x;
}

#endif
