#include "common/common.h"

void Esp_mseq_copy(ESP_WORK *pE, MSEQUENCE *pMs);
void Esp_pos_calc(void);
void Esp_light_set(ulong a, ulong b, ulong c);

void Esp_pos(ulong Flg);

void Esp_28(void);
ushort Swap16(short x);

void Esp_light_set(ulong a, ulong b, ulong c);

typedef struct {
  ATTACK_WORK a[2];
} ESP_AW2;

ESP_WORK Esp[96] = {
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  },
  {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0, {0, 0, 0}, 0, 0, 0, 0
  }
};
ulong D_800EEC28[2] = {
  0x00000000, 0x00000000
};

ulong Em_hit_ck_cylinder(SVECTOR *pV, ulong R, ulong H);

void Esp_mseq_copy(ESP_WORK *pD, MSEQUENCE *pS) {
  *(long *)&pD->Routine0 = *(long *)&pS->Routine0;
  pD->Transx = Swap16(pS->Transx);
  pD->Transy = Swap16(pS->Transy);
  *(long *)&pD->Add_x = *(long *)&pS->Add_x;
  pD->Speed_x = Swap16(pS->Speed_x);
  pD->Speed_y = Swap16(pS->Speed_y);
  pD->Speed_z = Swap16(pS->Speed_z);
  pD->Free3 = Swap16(pS->Free3);
  pD->Free4 = Swap16(pS->Free4);
  pD->Free5 = Swap16(pS->Free5);
}

void Esp_light_set(ulong r, ulong g, ulong b) {
  Game.Plight_pos.vx = pESP->Pos_x;
  Game.Plight_pos.vy = pESP->Pos_y;
  Game.Plight_pos.vz = pESP->Pos_z;
  Game.Plight_col[0] = r;
  Game.Plight_col[1] = g;
  Game.Plight_col[2] = b;
  Game.Plight_cnt = 0;
  Game.Plight_flg = PLIGHT_POS_SET | PLIGHT_ON;
}

void dummy(void) {
}

void Esp_01(void) {
  SSEQUENCE *pAnm;
  ESP_WORK *pE;

  pE = pESP;
  pE->Be_flg = pE->Free3;
  pE->Anm_cnt = pE->Free0;
  pE->Tpage |= pE->Free4;
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  pESP->Mov_cnt += pESP->Free2;
  Esp_mseq_copy(pESP, &pESP->pMoveseq[pESP->Mov_cnt]);
}

void Esp_02(void) {
  SSEQUENCE *pAnm;
  ESP_WORK *pE;

  pE = pESP;
  pE->Be_flg = pE->Free3;
  pE->Tpage |= pE->Free4;
  pESP->Anm_cnt = pESP->Free0 + Rnd() % (pESP->Free5 + 1);
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  pESP->Mov_cnt += pESP->Free2;
  Esp_mseq_copy(pESP, &pESP->pMoveseq[pESP->Mov_cnt]);
}

void Esp_03(void) {
  if (pESP->Free1) {
    pESP->Free1--;
    return;
  }
  pESP->Mov_cnt += pESP->Free2;
  Esp_mseq_copy(pESP, &pESP->pMoveseq[pESP->Mov_cnt]);
}

void Esp_04(void) {
  ESP_WORK *pE;

  pE = pESP;
  if (pESP->Free1) {
    pESP->Free1--;
  } else {
    Esp_01();
  }
}

void Esp_05(void) {
  VECTOR tvec;
  long ground;
  ESP_WORK *pE;

  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground && ground < pESP->Pos_y) {
    Esp_call3(ESP_BIT(ESP_SPLASH, 0x1, pESP->Mag), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
    pE = pESP;
    pE->Routine1 = 0;
    pE->Routine0 = 0;
    pE->Be_flg = 0;
    if (pESP->Id == 0x1d) {
      Esp_tblj[pESP->Free0]();
    }
  } else {
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, 8192, 0);
    if (ground < tvec.vy) {
      Esp_tblj[pESP->Free0]();
    } else if (Ground_in_flg) {
      if (ground != *(long *)&pESP->Free4) {
        Esp_tblj[pESP->Free0]();
      } else {
        Esp_tblj[pESP->Free1]();
      }
    } else {
      *(long *)&pESP->Free4 = ground;
    }
  }
}

void Esp_06(void) {
  ESP_WORK *pE;

  pE = pESP;
  if (pESP->Free0) {
    pESP->Free0--;
  } else {
    pESP->Routine1 = 0;
    pE->Routine0 = 0;
    pE->Be_flg = 0;
  }
}

void Esp_07(void) {
  ulong bits;
  VECTOR vec;

  pESP->Type += pESP->Free1;
  bits = pESP->Free5;
  vec.vx = pESP->Pos_x;
  vec.vy = pESP->Pos_y;
  vec.vz = pESP->Pos_z;
  bits = (bits << 16) + 1;
  if (pESP->Padd0) {
    Snd_se_stad(SE_BIT(SE_ENEM, 31, SE_3D), &vec);
  } else {
    Snd_se_stad(bits, &vec);
    Game.Plight_flg = PLIGHT_ON;
  }
  Esp_01();
}

void Esp_08(void) {
  SSEQUENCE *pAnm;
  ESP_WORK *pE;

  Esp_01();
  pESP->Transx += Rnd() % 5 << 9;
  pESP->Anm_cnt += Rnd() % 2;
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  pE = pESP;
  pE->Hot_x += (char)pE->Free0;
  pE->Hot_y += (char)pE->Free1;
  pE->Hot_z += (char)pE->Free2;
  pESP->Cdir_x = pESP->Free3 + Rnd() % 5 * 3;
  pESP->Cdir_y = pESP->Free4 + Rnd() % 5 * 3;
}

void Esp_09(void) {
  pESP->Transx += 0x100;
  Esp_14();
}

void Esp_0a(void) {
  SSEQUENCE *pAnm;
  ESP_WORK *pE;

  pE = pESP;
  pE->Anm_cnt = pE->Free3;
  pE->Be_flg = (ESPF_ON | ESPF_MOVE | ESPF_ANIM);
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  if (pESP->Type != 6) {
    pESP->Speed_z = Rnd() % 4 * 5;
    pESP->Speed_y -= Rnd() % 3 * 10;
  }
}

void Esp_0b(void) {
  ESP_WORK *pE;

  Esp_01();
  pESP->Add_x = pESP->Add_x * pESP->Mag / 3000;
  pESP->Add_y = pESP->Add_y * pESP->Mag / 3000;
  pESP->Add_z = pESP->Add_z * pESP->Mag / 3000;
  pE = pESP;
  pE->Speed_x = pE->Speed_x * pE->Mag / 3000;
  pE->Speed_y = pE->Speed_y * pE->Mag / 3000;
  pE->Speed_z = pE->Speed_z * pE->Mag / 3000;
}

void Esp_0c(void) {
  ESP_WORK *pEsp;
  ESP_WORK *pE;
  ESP_WORK *pE2;
  ESP_WORK *pE3;
  ulong D0;

  pE = pESP;
  if (pE->Free2) {
    if (pE->Padd0 < 10 && pE->Anm_cnt == pE->Free0) {
      pE->Padd0++;
      pE2 = pESP;
      if (pE2->Padd0 >= 6) {
        D0 = Esp_call3(ESP_BIT(pE2->Id, pE2->Type, pE2->Mag * 800 / 1000), pE2->DirY, pE2->pMat,
                       (SVECTOR *)&pE2->Hot_x) & 0xff;
        if (D0 < 255) {
          pEsp = &Esp[D0];
          pEsp->Id2 = pESP->Id2;
          pEsp->Padd0 = pESP->Padd0;
        }
      } else {
        D0 = Esp_call3(ESP_BIT(pE2->Id, pE2->Type, pE2->Mag), pE2->DirY, pE2->pMat, (SVECTOR *)&pE2->Hot_x) & 0xff;
        if (D0 < 255) {
          pEsp = &Esp[D0];
          pEsp->Id2 = pESP->Id2;
          pEsp->Padd0 = pESP->Padd0;
        }
      }
    }
    pE3 = pESP;
    if (pE3->Anm_cnt >= 19) {
      pE3->Add_y = 0;
      pE3->Mag = pE3->Mag * 980 / 1000;
    }
    if (pESP->Anm_cnt >= 21) {
      pESP->Speed_y = 0;
    }
  } else if (pE->Anm_cnt == pE->Free0) {
    D0 = Esp_call3(ESP_BIT(pE->Id, pE->Type, pE->Mag), pE->DirY, pE->pMat, (SVECTOR *)&pE->Hot_x) & 0xff;
    if (D0 < 255) {
      pEsp = &Esp[D0];
      pEsp->Id2 = pESP->Id2;
      pEsp->Padd0 = pESP->Padd0;
    }
  }
}

void Esp_0d(void) {
  ESP_WORK *pE;

  pE = pESP;
  pESP->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
  pE->Routine0 = 0;
}

void Esp_0e(void) {
  ulong dirud;
  ulong dir_y;
  long pos_y;
  ulong kyori;
  ulong kosuu;
  SVECTOR tsvec;
  VECTOR tvec;
  ESP_WORK *pEsp;
  ENEMY_WORK *pEnem;
  ESP_WORK *pE;
  ATTACK_WORK Aw = {-200, 0, 100, 50};
  ulong D0;
  ulong r;

  switch (pESP->Free0) {
    case 0:
      pESP->Be_flg = pESP->Free3;
      Game.Plight_flg = PLIGHT_ON;
      tvec.vx = pESP->Pos_x;
      tvec.vy = pESP->Pos_y;
      tvec.vz = pESP->Pos_z;
      Snd_se_stad(SE_BIT(SE_ARMS, 16, SE_3D), &tvec);
      pEnem = *(ENEMY_WORK **)&G.Player.Sce_free2;
      Pos_em_at_ck((VECTOR *)&pEnem->Atd[0].X, pESP->DirY, &Aw, 0x3000e);
      dirud = 0;
      if (pEnem->Atd[0].Y > tvec.vy) {
        dirud = (pEnem->Atd[0].Y - tvec.vy) / 5;
      } else if (pEnem->Atd[0].Y < tvec.vy) {
        dirud = (tvec.vy - pEnem->Atd[0].Y) / 5;
      }
      tvec.vx = Abs(pEnem->Atd[0].X - pESP->Pos_x);
      tvec.vy = Abs(pEnem->Atd[0].Y - pESP->Pos_y);
      tvec.vz = Abs(pEnem->Atd[0].Z - pESP->Pos_z);
      kyori = SquareRoot0(tvec.vy * tvec.vy +
                          SquareRoot0(tvec.vx * tvec.vx + tvec.vz * tvec.vz) *
          SquareRoot0(tvec.vx * tvec.vx + tvec.vz * tvec.vz));
      dir_y = Snd_se_dir_ck(pESP->Pos_x, pESP->Pos_z, pEnem->Atd[0].X, pEnem->Atd[0].Z) - pESP->DirY;
      kosuu = kyori / 432;
      tsvec.vx = pESP->Hot_x;
      tsvec.vy = pESP->Hot_y;
      tsvec.vz = pESP->Hot_z;
      if (!kosuu) {
        kosuu = 1;
      }
      pos_y = (pEnem->Atd[0].Y - pESP->Pos_y) / kosuu;
      do {
        kosuu--;
        D0 = Esp_call3(ESP_BIT(ESP_SPARK, 0x1, 0x2600), (short)dir_y, (MATRIX *)pESP->m, &tsvec) & 0xff;
        if (D0 < 255) {
          pEsp = &Esp[D0];
          pEsp->Cdir_x = Rnd() % 30 * 10 - 150;
          pEsp->Cdir_y = Rnd() % 50 * 40 - 1000;
          r = Rnd() % 20 * 30 + 824;
          if (Rnd() & 2) {
            D0 = r + 2048 + dirud;
          } else {
            D0 = r + dirud;
          }
          pEsp->Cdir_z = D0;
        } else {
          kosuu = 0;
        }
        tsvec.vy += 432;
        tsvec.vx -= pos_y;
      } while (kosuu);
      Fade_set(256, 0, 7, 1);
      Fade_adjust(0, 8192, 0x8421, 0);
      break;
    case 1:
      Fade_adjust(0, 6144, 0x8421, 0);
      break;
    case 2:
      Fade_adjust(0, 5632, 0x8421, 0);
      break;
    case 3:
      Fade_off(0);
      break;
    case 4:
      Fade_set(256, 0, 7, 1);
      Fade_adjust(0, 5120, 0x8421, 0);
      break;
    case 5:
      Fade_adjust(0, 4608, 0x8421, 0);
      break;
    case 6:
      Fade_off(0);
      pE = pESP;
      pE->Routine1 = 0;
      pE->Routine0 = 0;
      pE->Be_flg = 0;
      break;
    case 7:
      break;
  }
  pESP->Free0++;
}

void Esp_0f(void) {
  long ground;
  long attack;
  VECTOR tvec;
  ATTACK_WORK Aw = {-1400, 0, 350, 250};

  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground && ground < pESP->Pos_y) {
    pESP->Pos_y += 500;
    Esp_call3(ESP_BIT(ESP_SPLASH, 0x5, 0x1c00), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
    Esp_tblj[pESP->Free0 + pESP->Padd0]();
    return;
  }
  pESP->Free2--;
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  Esp_light_set(160, 130, 60);
  ground = Sca_get_ground(&tvec, 2, 0x2000, 0);
  *(long *)&pESP->Free4 = ground - 10;
  tvec.vy += 1000;
  attack = Pos_em_at_ck(&tvec, pESP->DirY, &Aw, pESP->Padd0 + 0x30009);
  tvec.vy -= 2000;
  attack += Pos_em_at_ck(&tvec, pESP->DirY, &Aw, pESP->Padd0 + 0x30009);
  if (attack || !pESP->Free2) {
    pESP->Be_flg |= ESPF_IMPACT;
    G.Wep_hit_pos.vx = pESP->Pos_x;
    G.Wep_hit_pos.vy = pESP->Pos_y;
    G.Wep_hit_pos.vz = pESP->Pos_z;
    Esp_tblj[pESP->Free0 + pESP->Padd0]();
  } else if (Ground_in_flg) {
    pESP->Speed_x -= pESP->Add_x;
    pESP->Speed_y -= pESP->Add_y;
    pESP->Speed_z -= pESP->Add_z;
    pESP->Mov_x -= pESP->Speed_x;
    pESP->Mov_y -= pESP->Speed_y;
    pESP->Mov_z -= pESP->Speed_z;
    pESP->Speed_x -= pESP->Add_x;
    pESP->Speed_y -= pESP->Add_y;
    pESP->Speed_z -= pESP->Add_z;
    pESP->Mov_x -= pESP->Speed_x / 3;
    pESP->Mov_y -= pESP->Speed_y / 3;
    pESP->Mov_z -= pESP->Speed_z / 3;
    Esp_pos_calc();
    Esp_tblj[pESP->Free1 + pESP->Padd0]();
  }
}

void Esp_10(void) {
  VECTOR tvec;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  *(long *)&pESP->Free4 = Sca_get_ground(&tvec, 2, 8192, 0);
  pESP->Routine0 = pESP->Free2;
  pESP->Routine1 = 5;
}

void Esp_11(void) {
  VECTOR tvec;
  SVECTOR svec;
  SSEQUENCE *pAnm;

  pESP->Padd0 = (uchar)G.Player.Type - 9;
  pESP->Routine0 = 0x16;
  pESP->Routine1 = 15;
  pESP->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_SEMI | ESPF_LOCAL | ESPF_MOVE | ESPF_ANIM);
  pESP->Tpage |= 0x20;
  pESP->Anm_cnt = 18;
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  if ((G.Player.Type & 0x1f) == ITEM_G_LAUNCHER_GRENADE) {
    if (G.Player.Life > 100) {
      pESP->Free2 = Rnd() % 3 + 10;
    } else {
      pESP->Free2 = Rnd() % 3 + 10;
    }
  } else {
    pESP->Free2 = 15;
  }
  Esp_0f();
}

void Esp_12(void) {
  pESP->Transx += 0x100;
}

void Esp_13(void) {
  ESP_WORK *pE;

  if (pESP->Padd2) {
    if (pESP->Free5 >= 16 && pESP->Transx > 0x1000) {
      Esp_28();
    }
    pESP->Free5++;
  }
  pE = pESP;
  switch (pE->Padd0) {
    case 0:
      pE->Routine0 = 0;
      pE->Be_flg = 0;
      break;
    case 1:
      if (pE->Padd1) {
        pE->Padd1--;
        pE->Transx = pE->Transx * 990 / 1000;
        pE->Transy = pE->Transy * 980 / 1000;
      } else {
        pE->Padd0 = 0;
      }
      break;
    case 2:
      if (pE->Padd1) {
        pE->Padd1--;
        pE->Transx = pE->Transx * 1009 / 1000;
        pE->Transy = pE->Transy * 1002 / 1000;
      } else {
        pE->Padd0 = 1;
        pESP->Padd1 = Rnd() % 11 + 90;
      }
      break;
    case 3:
      if (pE->Padd1) {
        pE->Padd1--;
      } else {
        pE->Padd0 = 2;
        pESP->Padd1 = Rnd() % 8 + 30;
      }
      break;
  }
}

void Esp_14(void) {
  VECTOR tvec;
  ESP_WORK *pE;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  Sca_get_ground(&tvec, 2, 0x2000, 0);
  if (Ground_in_flg) {
    pE = pESP;
    pE->Routine0 = 0;
    pE->Be_flg = 0;
  }
}

void Esp_15(void) {
  if (pESP->Free0) {
    if (!(pESP->Free0 & 1) && pESP->Pos_x + pESP->Pos_y + pESP->Pos_z != 0) {
      Esp_call3(ESP_BIT(ESP_SMOKE, 0x9, pESP->Mag + 0xb00), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
    }
    pESP->Free0--;
  }
}

void Esp_16(void) {
  Esp_call3(ESP_BIT(ESP_SMOKE, 0xb, pESP->Mag * 150 / 100), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
}

void Esp_17(void) {
  Esp_call3(ESP_BIT(ESP_SMOKE, 0xa, 0x1800), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
}

static const ATTACK_WORK Esp_3d_Aw = {-800, 0, 400, 200};

void Esp_18(void) {
  VECTOR tvec;
  ATTACK_WORK Aw = Esp_3d_Aw;

  if (pESP->Pos_x > 32000 || pESP->Pos_z > 32000) {
    pESP->Be_flg = pESP->Routine0 = 0;
  }
  if (pESP->Pos_x < -32000 || pESP->Pos_z < -32000) {
    pESP->Be_flg = pESP->Routine0 = 0;
  }
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  Esp_light_set(160, 130, 60);
  if (Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x30011)) {
    G.Wep_hit_pos.vx = pESP->Pos_x;
    G.Wep_hit_pos.vy = pESP->Pos_y;
    G.Wep_hit_pos.vz = pESP->Pos_z;
    Esp_tblj[pESP->Free0]();
    return;
  }
  tvec.vy = Sca_get_ground(&tvec, 2, 0x2000, 0);
  *(long *)&pESP->Free4 = tvec.vy - 10;
  if (Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x20011)) {
    Esp_tblj[pESP->Free0]();
    return;
  }
  if (Ground_in_flg) {
    pESP->Speed_x -= pESP->Add_x;
    pESP->Speed_y -= pESP->Add_y;
    pESP->Speed_z -= pESP->Add_z;
    pESP->Mov_x -= pESP->Speed_x;
    pESP->Mov_y -= pESP->Speed_y;
    pESP->Mov_z -= pESP->Speed_z;
    pESP->Speed_x -= pESP->Add_x;
    pESP->Speed_y -= pESP->Add_y;
    pESP->Speed_z -= pESP->Add_z;
    pESP->Mov_x -= pESP->Speed_x / 3;
    pESP->Mov_y -= pESP->Speed_y / 3;
    pESP->Mov_z -= pESP->Speed_z / 3;
    Esp_pos_calc();
    Esp_tblj[pESP->Free1]();
  }
}

void Esp_19(void) {
  long ground;

  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground && ground < pESP->Pos_y) {
    pESP->Be_flg = pESP->Routine0 = 0;
  }
}

void Esp_1a(void) {
  pESP->Transx += pESP->Free3;
  pESP->Transy += pESP->Free4;
}

void Esp_1b(void) {
  VECTOR tvec;
  SSEQUENCE *pAnm;
  ESP_WORK *pE;

  pE = pESP;
  pE->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_SEMI | ESPF_MOVE | ESPF_ANIM);
  pE->Tpage |= 0x20;
  pESP->Anm_cnt = Rnd() % 3;
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  *(long *)&pESP->Free4 = Sca_get_ground(&tvec, 2, 8192, 0);
  pESP->Routine0 = 58;
  pESP->Routine1 = 28;
  pESP->Padd0 = 2;
  pESP->Padd1 = Rnd() % 3 + 8;
}

void Esp_1c(void) {
  VECTOR tvec;
  long ground;
  ESP_WORK *pE;

  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground) {
    pE = pESP;
    if (ground < pE->Pos_y) {
      pE->Routine0 = 0;
      pE->Be_flg = 0;
    }
  }
  pE = pESP;
  if (pE->Speed_x < 0) {
    pE->Add_x = 0;
    pE->Speed_x = 0;
  }
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y - 900;
  tvec.vz = pESP->Pos_z;
  ground = Sca_get_ground(&tvec, 2, 8192, 0);
  tvec.vy += 900;
  if (ground < tvec.vy) {
    Esp_tblj[pESP->Free0]();
  } else {
    if (Ground_in_flg) {
      if (ground != *(long *)&pESP->Free4) {
        Esp_tblj[pESP->Free0]();
      } else {
        Esp_tblj[pESP->Free1]();
      }
    }
    *(long *)&pESP->Free4 = ground;
  }
}

void Esp_1d(void) {
  VECTOR tvec;
  ESP_WORK *pE;
  ulong D0;

  pE = pESP;
  if (pE->Speed_x <= 0) {
    pE->Add_x = 0;
    pE->Speed_x = 0;
  } else if (pE->Speed_x >= 61 && !(pE->Free0 % 15)) {
    D0 = Esp_call3(ESP_BIT(ESP_FIRE, 0x4, pE->Mag * 4 / 5), pE->DirY, &GsIDMATRIX, (SVECTOR *)&pE->Pos_x) & 0xff;
    if (D0 < 255) {
      Esp[D0].Padd2 = 1;
    }
  }
  pESP->Free0++;
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y - 100;
  tvec.vz = pESP->Pos_z;
  Sca_get_ground(&tvec, 2, 0x2000, 0);
  if (Ground_in_flg) {
    Esp_tblj[pESP->Free1]();
  }
}

void Esp_1e(void) {
  Esp_02();
  if (pESP->Type == 4) {
    pESP->Padd0 = 2;
    pESP->Padd1 = Rnd() % 8 + 2;
  } else {
    pESP->Padd0 = 3;
    pESP->Padd1 = Rnd() % 6 * 50 + 700;
  }
}

void Esp_1f(void) {
  ulong D0;
  ulong D1;

  if (pESP->Padd1 >= 4) {
    if (pESP->Padd0) {
      if (pESP->Padd0 < 3) {
        D0 = Esp_call3(ESP_BIT(ESP_POISON2, 0x0, pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR *)&pESP->Hot_x) & 0xff;
        if (D0 < 255) {
          Esp[D0].Padd0 = pESP->Padd0 + 1;
        }
      }
    } else {
      D1 = Esp_call3(ESP_BIT(ESP_POISON2, 0x0, pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR *)&pESP->Hot_x) & 0xff;
      if (D1 < 255) {
        Esp[D1].Padd0 = 1;
        Esp[D1].Padd1 = 1;
      }
    }
    Esp_10();
    pESP->Routine1 = 53;
  } else {
    pESP->Padd1++;
  }
}

void Esp_20(void) {
  VECTOR tvec;
  ENEMY_WORK *pAem;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  pAem = (ENEMY_WORK *)Pos_pl_at_ck(&tvec, 800, 20);
  if (pAem) {
    if (pAem->Id < 16) {
      if (pESP->Type & 8) {
        G.Player.Poison_timer = 5400;
        G.Player.Poison_down = 30;
        G.Player.Damage_cnt |= DAMAGE_LOCK;
      }
      Rumble_pulse(8, 0);
      Rumble_ramp(14, 180, 60, 0);
    } else if (pESP->Type & 8) {
      G.Partner_poison |= 1;
    }
    Esp_tblj[pESP->Free0]();
  } else {
    if (pESP->Padd0 < 20) {
      pESP->Transx += pESP->Transx * 38 / 1000;
      pESP->Padd0++;
    } else {
      pESP->Transx += pESP->Transx * 0 / 1000;
    }
    pESP->Transy += pESP->Transy * 5 / 1000;
  }
}

void Esp_21(void) {
  SSEQUENCE *pAnm;
  ESP_WORK *pE;
  ESP_WORK *pE2;

  pE = pESP;
  if (pE->Free1) {
    pE->Free1--;
    pE2 = pESP;
    if (pE2->Anm_cnt == 18) {
      pE2->Anm_cnt = 11;
      pE2->Be_flg = ESPF_ON;
      pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
      pESP->Anm_time = pAnm->Time;
    }
  } else {
    pE->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_SEMI | ESPF_FOLLOW | ESPF_MOVE | ESPF_ANIM);
    pESP->Free1 = Rnd() % 30 + 60;
  }
}

void Esp_22(void) {
  short D0;
  ESP_WORK *pE;

  pE = pESP;
  if (pE->Free3) {
    if (pE->Speed_y < pE->Padd2) {
      pESP->Speed_x = (char)pESP->Padd1 * (Rnd() % 70 + 50);
      pESP->Speed_z = (char)pESP->Padd1 * (Rnd() % 50);
      D0 = Rnd() % 20 + 40;
      pESP->Free3 = 0;
      pESP->Speed_y = D0;
      pESP->Padd2 = D0 * -3 / 10;
      pESP->Padd1 = (char)((char)pESP->Padd1 * -1);
    }
  } else if (pE->Speed_y <= 0) {
    pE->Free3 = 1;
  }
}

void Esp_23(void) {
  ESP_WORK *pE;

  pE = pESP;
  pESP->Routine0 = 0;
  pE->Be_flg = 0;
}

void Esp_24(void) {
  short D0;

  pESP->Speed_x = (char)pESP->Padd1 * (Rnd() % 70 + 50);
  pESP->Speed_z = (char)pESP->Padd1 * (Rnd() % 50);
  D0 = Rnd() % 20 + 40;
  pESP->Speed_y = D0;
  pESP->Padd1 = (char)((char)pESP->Padd1 * -1);
  *(long *)&pESP->Pos_x = *(long *)&pESP->Old_x;
  pESP->Pos_z = pESP->Old_z;
  pESP->Padd2 = D0 * -3 / 10;
}

void Esp_25(void) {
  ESP_WORK *pE;
  ESP_WORK *pE2;
  SSEQUENCE *pAnm;

  *(ulong *)&pESP->Routine0 = 0;
  pE = pESP;
  pE->Add_y = 0;
  pE->Add_x = 0;
  pE2 = pESP;
  pE2->Anm_cnt = 6;
  pE2->Speed_y = 0;
  pE2->Speed_x = 0;
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  pESP->Be_flg &= (ESPF_ON | ESPF_DISP | ESPF_ANIM);
}

void Esp_26(void) {
  ESP_WORK *pE;

  pE = pESP;
  pESP->Add_x = 0;
  pE->Speed_x = 0;
  pE->Free1 = 0;
}

void Esp_27(void) {
  pESP->Routine0 = 84;
  pESP->Routine1 = 0;
  Esp_call3(ESP_BIT(ESP_GLASS, 0x0, pESP->Mag), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
}

static const ATTACK_WORK Esp_28_Aw = {-600, 0, 300, 150};

void Esp_28(void) {
  VECTOR tvec;
  ATTACK_WORK Aw = Esp_28_Aw;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y - 100;
  tvec.vz = pESP->Pos_z;
  if (Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x2002000a)) {
    Esp_32();
  }
}

void Esp_29(void) {
  Esp_call3(ESP_BIT(ESP_FLESH, pESP->Free0, 0x800), (short)(Rnd() << 4), pESP->pMat, (SVECTOR *)&pESP->Hot_x);
  Esp_call3(ESP_BIT(ESP_FLESH, pESP->Free0 + 1, 0x1000), (short)(Rnd() << 4), pESP->pMat, (SVECTOR *)&pESP->Hot_x);
  Esp_call3(ESP_BIT(ESP_FLESH, pESP->Free0 + 2, 0xc00), (short)(Rnd() << 4), pESP->pMat, (SVECTOR *)&pESP->Hot_x);
  pESP->Routine0 = 42;
}

void Esp_2a(void) {
  Esp_call3(ESP_BIT(ESP_FLESH, pESP->Free0 + 3, 0xc00), (short)(Rnd() << 4), pESP->pMat, (SVECTOR *)&pESP->Hot_x);
  Esp_call3(ESP_BIT(ESP_FLESH, pESP->Free0 + 4, 0xa00), (short)(Rnd() << 4), pESP->pMat, (SVECTOR *)&pESP->Hot_x);
  pESP->Routine0 = 0;
}

void Esp_2b(void) {
  ESP_WORK *pE;
  SSEQUENCE *pAnm;

  pESP->Routine0 = 0;
  pESP->Routine1 = 0;
  pE = pESP;
  pE->Anm_cnt = 30;
  pE->Pos_y = *(long *)&pE->Free4;
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  pESP->Be_flg &= ~ESPF_MOVE;
}

void Esp_2c(void) {
  VECTOR Pos;
  ulong Se;

  pESP->Free0 = 0x23;
  pESP->Speed_x = pESP->Speed_x * 60 / 100;
  pESP->Speed_y = pESP->Speed_y * -40 / 100;
  pESP->Speed_z = (Rnd() & 3) * 3;
  Se = pESP->Free3 << 16 | 1;
  Pos.vx = pESP->Pos_x;
  Pos.vy = pESP->Pos_y;
  Pos.vz = pESP->Pos_z;
  Snd_se_stad(Se, &Pos);
}

void Esp_2d(void) {
  ulong bits;
  VECTOR vec;

  pESP->Free1 = 35;
  pESP->Speed_x *= -1;
  pESP->Speed_z = Rnd() % 4 * 3;
  bits = pESP->Free3 << 16 | 1;
  vec.vx = pESP->Pos_x;
  vec.vy = pESP->Pos_y;
  vec.vz = pESP->Pos_z;
  Snd_se_stad(bits, &vec);
}

void Esp_2e(void) {
  ESP_WORK *pE;

  pE = pESP;
  pE->Speed_y = 0;
  pE->Add_y = 0;
  pE->Free0 = 0;
  pESP->Routine0 = 19;
  pESP->Routine1 = 29;
  pESP->Speed_x = 180;
  pESP->Add_x = -10 - Rnd() % 11;
  pESP->Padd1 = Rnd() % 8 + 38;
  pESP->Free3 &= ~1;
}

void Esp_2f(void) {
  VECTOR tvec;
  ATTACK_WORK Aw[2] = {{-2000, 0, 1000, 500}, {-1000, 0, 500, 250}};
  long Ofs;
  long n;
  ESP_WORK *pE;
  ESP_WORK *pE2;

  switch (pESP->Free3) {
    case 0:
      pE = pESP;
      n = pE->Type - 12;
      tvec.vx = pE->Pos_x;
      tvec.vy = pE->Pos_y;
      tvec.vz = pE->Pos_z;
      pE->Be_flg = (ESPF_ON | ESPF_LOCAL);
      pE->Routine0 = 0;
      pESP->Routine1 = 47;
      Ofs = n * 0xa00;
      if (pESP->Type == 12) {
        Snd_se_stad(SE_BIT(SE_ARMS, 17, SE_3D), &tvec);
        Pos_em_at_ck(&tvec, pESP->DirY, &Aw[pESP->Type - 12], 0x10020009);
        tvec.vy += 900;
        Pos_em_at_ck(&tvec, pESP->DirY, &Aw[pESP->Type - 12], 0x10020009);
      } else {
        Snd_se_stad(SE_BIT(SE_ARMS, 20, SE_3D), &tvec);
      }
      if (pESP->Free2 == 255) {
        pESP->Pos_y -= 470;
      }
      Esp_call3(ESP_BIT(ESP_SMOKE, 0x1f, (ushort)Ofs + 0x1700), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      Esp_call3(ESP_BIT(ESP_EXPLOSION, 0xc, (ushort)Ofs + 0x1f00), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      Esp_call3(ESP_BIT(ESP_EXPLOSION, 0x1d, (ushort)Ofs + 0x1700), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      pESP->Free3 = 1;
      break;
    case 1:
      pESP->Free3 = 2;
      break;
    case 2:
      pESP->Free3 = 3;
      break;
    case 3:
      pESP->Free3 = 4;
      break;
    case 4:
      if (pESP->Free2 == 255) {
        pESP->Pos_y -= 600;
      }
      Esp_call3(ESP_BIT(ESP_EXPLOSION, 0x15, 0x2700), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      pE2 = pESP;
      pE2->Routine1 = 0;
      pE2->Routine0 = 0;
      pE2->Be_flg = 0;
      break;
  }
}

static const ESP_AW2 Esp_30_Aw = {{{-1200, 0, 600, 300}, {-600, 0, 300, 150}}};

void Esp_30(void) {
  VECTOR tvec;
  ESP_AW2 Aw = Esp_30_Aw;
  ESP_WORK *pE;
  ulong D0;

  pE = pESP;
  switch (pE->Free3) {
    case 0:
      tvec.vx = pE->t[0];
      tvec.vy = pE->t[1];
      tvec.vz = pE->t[2];
      pE->t[0] = pE->Pos_x;
      pE->t[1] = pE->Pos_y;
      pE->t[2] = pE->Pos_z;
      pE->Free3 = 1;
      pE->Be_flg = ESPF_ON;
      pE->Routine0 = 0;
      pESP->Routine1 = 48;
      Snd_se_stad(SE_BIT(SE_ARMS, 18, SE_3D), (VECTOR *)pESP->t);
      if (!(pESP->Be_flg & ESPF_IMPACT)) {
        Pos_em_at_ck((VECTOR *)pESP->t, pESP->DirY, &Aw.a[0], 0x2000a);
        tvec.vy += 1800;
        Pos_em_at_ck((VECTOR *)pESP->t, pESP->DirY, &Aw.a[0], 0x2000a);
        tvec.vy += 1800;
        Esp_call3(ESP_BIT(ESP_EXPLOSION, 0xc, 0x2800), 0, (MATRIX *)pESP->m, 0);
        Esp_call3(ESP_BIT(ESP_EXPLOSION, 0x1d, 0x2700), 0, (MATRIX *)pESP->m, 0);
        D0 = Esp_call3(ESP_BIT(ESP_FIRE, 0x5, Rnd() % 8 * 768 + 0x1c00), (short)(pESP->DirY + Rnd() % 40),
                       (MATRIX *)pESP->m, 0) & 0xff;
        if (D0 < 255) {
          Esp[D0].Speed_x += Rnd() % 25;
          Esp[D0].Add_y += Rnd() % 8;
          Esp[D0].Padd2 = 1;
        }
        D0 = Esp_call3(ESP_BIT(ESP_FIRE, 0x5, Rnd() % 8 * 768 + 0x1c00), (short)(pESP->DirY + Rnd() % 80 + 400),
                       (MATRIX *)pESP->m, 0) & 0xff;
        if (D0 < 255) {
          Esp[D0].Speed_x += Rnd() % 25;
          Esp[D0].Add_y += Rnd() % 8;
          Esp[D0].Padd2 = 1;
        }
        D0 = Esp_call3(ESP_BIT(ESP_FIRE, 0x5, Rnd() % 8 * 768 + 0x1c00), (short)(pESP->DirY + Rnd() % 80 - 400),
                       (MATRIX *)pESP->m, 0) & 0xff;
        if (D0 < 255) {
          Esp[D0].Speed_x += Rnd() % 25;
          Esp[D0].Add_y += Rnd() % 8;
          Esp[D0].Padd2 = 1;
        }
      } else {
        Pos_em_at_ck((VECTOR *)pESP->t, pESP->DirY, &Aw.a[1], 0x2000a);
        tvec.vy -= 1800;
        Pos_em_at_ck((VECTOR *)pESP->t, pESP->DirY, &Aw.a[1], 0x2000a);
        tvec.vy += 1800;
        Esp_call3(ESP_BIT(ESP_EXPLOSION, 0xc, 0x2800), 0, (MATRIX *)pESP->m, 0);
        Esp_call3(ESP_BIT(ESP_EXPLOSION, 0x1d, 0x2700), 0, (MATRIX *)pESP->m, 0);
      }
      pESP->t[0] = tvec.vx;
      pESP->t[1] = tvec.vy;
      pESP->t[2] = tvec.vz;
      break;
    case 1:
      pE->Routine1 = 0;
      pE->Routine0 = 0;
      pE->Be_flg = 0;
      break;
  }
}

void Esp_31(void) {
  VECTOR tvec;
  ESP_AW2 Aw = Esp_30_Aw;
  ESP_WORK *pE;
  ESP_WORK *pE2;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  switch (pESP->Free3) {
    case 0:
      pESP->Free3 = 1;
      pESP->Be_flg = (ESPF_ON | ESPF_LOCAL | ESPF_MOVE | ESPF_ANIM);
      pESP->Routine0 = 0;
      pESP->Routine1 = 49;
      Snd_se_stad(SE_BIT(SE_ARMS, 19, SE_3D), &tvec);
      if (!(pESP->Be_flg & ESPF_IMPACT)) {
        Pos_em_at_ck(&tvec, pESP->DirY, &Aw.a[0], 0x1002000b);
        tvec.vy += 1800;
        Pos_em_at_ck(&tvec, pESP->DirY, &Aw.a[0], 0x1002000b);
      } else {
        Pos_em_at_ck(&tvec, pESP->DirY, &Aw.a[1], 0x1002000b);
        tvec.vy += 1800;
        Pos_em_at_ck(&tvec, pESP->DirY, &Aw.a[1], 0x1002000b);
      }
      if (pESP->Free2 == 255) {
        pESP->Speed_y = 240;
        pESP->Speed_x = 0;
        pESP->Pos_y -= 470;
        pESP->Add_x = 0;
        pESP->Add_y = 0;
      } else {
        pESP->Speed_x = 0;
        pESP->Speed_y = 240;
        pESP->Add_x = -23;
        pESP->Add_y = 0;
      }
      Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x2000), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      Esp_call3(ESP_BIT(ESP_EXPLOSION, 0xc, 0x2000), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      Esp_call3(ESP_BIT(ESP_EXPLOSION, 0x1d, 0x1800), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      break;
    case 1:
      pESP->Free3 = 2;
      if (pESP->Free2 == 255) {
        pESP->Pos_y -= 600;
      }
      Esp_call3(ESP_BIT(ESP_SMOKE, 0x1f, 0x2000), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      if (pESP->Free2 == 255) {
        pESP->Pos_y -= 470;
      }
      break;
    case 2:
      pE = pESP;
      pE->Free3 = 3;
      if (pE->Free2 == 255) {
        pE->Pos_y -= 600;
      }
      Esp_call3(ESP_BIT(ESP_SMOKE, 0x14, 0x2000), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      break;
    case 3:
      pE = pESP;
      pE->Free3 = 4;
      if (pE->Free2 == 255) {
        pE->Pos_y -= 600;
      }
      Esp_call3(ESP_BIT(ESP_EXPLOSION, 0xd, 0x2800), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      break;
    case 4:
      if (pESP->Free2 == 255) {
        pESP->Pos_y -= 600;
      }
      Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x2000), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      pE2 = pESP;
      pE2->Routine1 = 0;
      pE2->Routine0 = 0;
      pE2->Be_flg = 0;
      break;
  }
}

void Esp_32(void) {
  ESP_WORK *pE;
  ESP_WORK *pE2;

  pESP->Free0 = 64;
  pE = pESP;
  pESP->Add_x = 0;
  pE->Free1 = 0;
  pE2 = pESP;
  pE->Speed_x = 0;
  pE2->Free3 &= ~0x2;
}

void Esp_33(void) {
  ESP_WORK *pE;
  VECTOR vec;

  vec.vx = pESP->Pos_x;
  vec.vy = pESP->Pos_y;
  vec.vz = pESP->Pos_z;
  Snd_se_stad(SE_BIT(SE_ENEM, 6, SE_3D), &vec);
  Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x1400), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
  pE = pESP;
  pESP->Add_y = 0;
  pE->Add_x = 0;
  pE = pESP;
  pESP->Speed_y = 0;
  pE->Speed_x = 0;
  *(ulong *)&pE->Routine0 = 0;
}

void Esp_34(void) {
  VECTOR tvec;
  ESP_WORK *pE;
  ESP_WORK *pE2;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  Snd_se_stad(SE_BIT(SE_ENEM, 4, SE_3D), &tvec);
  pESP->Anm_cnt = 13;
  pESP->Anm_time = 2;
  Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x2800), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
  pE = pESP;
  pE->Add_y = 0;
  pE->Add_x = 0;
  pE2 = pESP;
  pE2->Speed_y = 0;
  pE2->Speed_x = 0;
  pE2->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_SEMI | ESPF_ANIM);
  *(ulong *)&pE2->Routine0 = 0;
}

void Esp_35(void) {
  VECTOR tvec;
  long ground;
  ENEMY_WORK *pAem;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground && ground < pESP->Pos_y) {
    Esp_tblj[pESP->Free0]();
    return;
  }
  ground = Sca_get_ground(&tvec, 2, 8192, 0);
  pAem = (ENEMY_WORK *)Pos_pl_at_ck(&tvec, 500, 5);
  if (pAem) {
    if (pAem->Be_flg & BE_SE_ALT) {
      Snd_se_stad(SE_BIT(SE_ENEM, 22, SE_3D), &tvec);
    } else {
      Snd_se_stad(SE_BIT(SE_ENEM, 6, SE_3D), &tvec);
    }
    if (pAem->Id < 16) {
      Rumble_pulse(8, 0);
      Rumble_ramp(14, 180, 60, 0);
    }
  } else if (ground < tvec.vy) {
    Esp_tblj[pESP->Free0]();
  } else {
    if (Ground_in_flg) {
      if (ground != *(long *)&pESP->Free4) {
        Esp_tblj[pESP->Free0]();
      } else {
        Esp_tblj[pESP->Free1]();
      }
    }
    *(long *)&pESP->Free4 = ground;
  }
}

void Esp_36(void) {
  Esp_10();
  pESP->Routine1 = 56;
  pESP->Cdir_y = pESP->Free3;
}

void Esp_37(void) {
  if (pESP->Padd0 < 20) {
    pESP->Transx -= pESP->Transx * 50 / 1000;
    pESP->Transy += pESP->Transy * 90 / 1000;
    pESP->Padd0++;
  } else {
    pESP->Transx -= pESP->Transx * 5 / 1000;
    pESP->Transy += pESP->Transy * 10 / 1000;
  }
}

void Esp_38(void) {
  VECTOR tvec;
  long ground;
  ENEMY_WORK *pAem;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  pAem = (ENEMY_WORK *)Pos_pl_at_ck(&tvec, 600, 20);
  if (pAem) {
    if (pAem->Id < 16) {
      if (pESP->Type & 8) {
        G.Player.Poison_timer = 5400;
        G.Player.Poison_down = 30;
        G.Player.Damage_cnt |= DAMAGE_LOCK;
      }
      Rumble_pulse(8, 0);
      Rumble_ramp(14, 180, 60, 0);
    } else if (pESP->Type & 8) {
      G.Partner_poison |= 1;
    }
    Esp_tblj[pESP->Free0]();
    return;
  }
  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground && ground < pESP->Pos_y) {
    Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x2800), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
    Esp_tblj[pESP->Free0]();
    return;
  }
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y + 700;
  tvec.vz = pESP->Pos_z;
  ground = Sca_get_ground(&tvec, 2, 8192, 0);
  if (ground < tvec.vy) {
    Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x2800), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
    Esp_tblj[pESP->Free0]();
    return;
  }
  if (Ground_in_flg) {
    if (ground != *(long *)&pESP->Free4) {
      Esp_tblj[pESP->Free0]();
    } else {
      Esp_tblj[pESP->Free1]();
    }
  }
  *(long *)&pESP->Free4 = ground;
}

void Esp_39(void) {
  VECTOR tvec;
  long ground;
  ESP_WORK *pE;

  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground && ground < pESP->Pos_y) {
    pESP->Add_y = 0;
    pESP->Speed_y = 0;
    pESP->Pos_y = ground;
  }
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  ground = Sca_get_ground(&tvec, 2, 8192, 0);
  if (ground < tvec.vy) {
    pESP->Add_y = 0;
    pESP->Speed_y = 0;
  }
  pE = pESP;
  if (pE->Transy > 4096) {
    pE->Routine0 = 0;
    pESP->Routine1 = 57;
    pESP->Transx += pESP->Transx * 100 / 1000;
    pESP->Transy -= pESP->Transy * 300 / 1000;
  } else {
    pE->Transx = 4352;
    pE->Transy = 2560;
    pE->Mag += pE->Mag * 30 / 100;
    Esp_34();
  }
}

void Esp_3a(void) {
  ESP_WORK *pE;

  pE = pESP;
  switch (pE->Padd0) {
    case 0:
      pE->Routine0 = 0;
      pE->Be_flg = 0;
      break;
    case 1:
      if (pE->Padd1) {
        pE->Padd1--;
        pE->Transx = pE->Transx * 880 / 1000;
        pE->Transy = pE->Transy * 800 / 1000;
      } else {
        pE->Padd0 = 0;
      }
      break;
    case 2:
      if (pE->Padd1) {
        pE->Padd1--;
        pE->Transx = pE->Transx * 1010 / 1000;
        pE->Transy = pE->Transy * 1007 / 1000;
      } else {
        pE->Padd0 = 1;
        pESP->Padd1 = Rnd() % 2 + 2;
      }
      break;
  }
}

void Esp_3b(void) {
  Esp_02();
  pESP->Padd0 = 2;
  pESP->Padd1 = Rnd() % 4 + 10;
}

void Esp_3c(void) {
  pESP->Mag += 0x87;
}

void Esp_3d(void) {
  VECTOR tvec;
  ATTACK_WORK Aw = Esp_3d_Aw;
  ENEMY_WORK *pAem;

  if (pESP->Anm_cnt < 6) {
    return;
  }
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  pAem = (ENEMY_WORK *)Pos_pl_at_ck(&tvec, 500, 5);
  if (pAem) {
    Snd_se_stad(SE_BIT(SE_ENEM, 29, SE_3D), &tvec);
    Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x2000), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
    if (pAem->Id < 16) {
      Rumble_pulse(8, 0);
      Rumble_ramp(14, 180, 60, 0);
    }
  }
}

void Esp_3e(void) {
  ulong kosuu;
  SVECTOR tsvec;
  VECTOR tvec;
  ESP_WORK *pEsp;
  ESP_WORK *pE;
  ulong D0;

  Game.Plight_flg = PLIGHT_ON;
  tsvec.vx = pESP->Hot_x;
  tsvec.vy = pESP->Hot_y;
  tsvec.vz = pESP->Hot_z;
  for (kosuu = 19; kosuu != 0; ) {
    kosuu--;
    D0 = Esp_call3(ESP_BIT(ESP_SPARK, 0x4, 0x2000), pESP->DirY, (MATRIX *)pESP->m, &tsvec) & 0xff;
    if (D0 < 255) {
      pEsp = &Esp[D0];
      pEsp->Cdir_y = Rnd() % 50 * 40 - 1000;
      pEsp->Cdir_z = (Rnd() & 2) ? 1024 : 3072;
    } else {
      kosuu = 0;
    }
    tsvec.vy += 432;
  }
  pE = pESP;
  pE->Routine1 = 0;
  pE->Routine0 = 0;
  pE->Be_flg = 0;
}

void Esp_3f(void) {
  VECTOR tvec;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  Sca_get_ground(&tvec, 2, 0x80, 1);
  if (Ground_in_flg) {
    pESP->Be_flg &= ~ESPF_DISP;
  }
}

void Esp_40(void) {
  ESP_WORK *pE;

  pE = pESP;
  pE->Add_y = 0;
  pE->Free0 = 0;
  pE->Speed_y = 0;
  pE->Pos_y = *(long *)&pE->Free4;
  pESP->Routine1 = 0;
  pESP->Free3 &= ~1;
}

void Esp_41(void) {
  SSEQUENCE *pAnm;
  ESP_WORK *pE;

  pE = pESP;
  if (pE->Free1) {
    pE->Free1--;
    if (!pESP->Free1) {
      pESP->Be_flg |= (ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
      pESP->Transy = pESP->Mag - Rnd() % 10 * 10;
      pESP->Transx = pESP->Transy;
    }
  } else if (pE->Anm_cnt == pE->Free0) {
    pE->Anm_cnt = pE->Free2;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pESP->Be_flg &= ~(ESPF_DISP | ESPF_MOVE | ESPF_ANIM);
    pESP->Free1 = Rnd() % 50 + 50;
  }
}

void Esp_42(void) {
  if (G.Player.Pos_y + G.Player.Atd[0].Ofs_y - 1000 < pESP->Pos_y) {
    Esp_tblj[pESP->Free0]();
    return;
  }
  if (pESP->Padd0 < 20) {
    pESP->Transx += pESP->Transx * 38 / 1000;
    pESP->Padd0++;
  } else {
    pESP->Transx += pESP->Transx * 0 / 1000;
  }
  pESP->Transy += pESP->Transy * 5 / 1000;
}

void Esp_43(void) {
  long ground;
  ESP_WORK *pE;
  long D0;

  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (pESP->Pos_y < ground) {
    pE = pESP;
    pE->Routine1 = 0;
    pE->Routine0 = 0;
    pE->Be_flg = 0;
    D0 = Esp_call3(ESP_BIT(ESP_BUBBLE, 0x1, pESP->Mag * 140 / 100), pESP->DirY, &GsIDMATRIX,
                   (SVECTOR *)&pESP->Pos_x) & 0xff;
    if (D0 < 255) {
      Esp[D0].Free0 = 3;
    }
  }
}

void Esp_44(void) {
  SSEQUENCE *pAnm;
  long D0;
  VECTOR v;
  ESP_WORK *pE;
  ESP_WORK *pE2;
  ESP_WORK *pE3;

  if (pESP->Anm_cnt == 10) {
    pESP->Anm_cnt = 6;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
  }
  if (Em_hit_ck_cylinder((SVECTOR *)&pESP->Pos_x, 150, 1 << (pESP->Pos_y / -1800))) {
    if (D0 == 2) {
      Rumble_ramp(4, 120, 20, 0);
    }
    pESP->Anm_cnt = 11;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pE = pESP;
    pE->Routine1 = 0;
    pE->Routine0 = 0;
    pE2 = pESP;
    pE->Transy = 0x1000;
    pE2->Speed_y = 0;
    pE2->Add_y = 0;
    Esp_call3(ESP_BIT(ESP_SPLASH, 0x0, pESP->Mag + ((Rnd() & 7) << 7)), pESP->DirY + 624 - Rnd() % 10 * 12, &GsIDMATRIX,
              (SVECTOR *)&pESP->Pos_x);
    Esp_call3(ESP_BIT(ESP_SPLASH, 0x0, pESP->Mag + ((Rnd() & 7) << 7)), pESP->DirY + 3472 + Rnd() % 10 * 12,
              &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
    return;
  }
  pESP->Transy += 120;
  D0 = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (D0 && D0 < pESP->Pos_y) {
    pESP->Anm_cnt = 11;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pE = pESP;
    pE->Routine1 = 0;
    pE->Routine0 = 0;
    pE2 = pESP;
    pE->Transy = 0x1000;
    pE2->Speed_y = 0;
    pE2->Add_y = 0;
  }
  v.vx = pESP->Pos_x;
  v.vy = pESP->Pos_y;
  v.vz = pESP->Pos_z;
  D0 = Sca_get_ground(&v, 2, 0x2000, 1);
  if (D0 < pESP->Pos_y) {
    pESP->Anm_cnt = 8;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pE3 = pESP;
    pE3->Routine1 = 0;
    pE3->Routine0 = 0;
    pE3 = pESP;
    pE3->Add_y = 0;
    pE = pESP;
    pE3->Speed_y = 0;
    pE->Pos_y = D0;
  }
}

void Esp_45(void) {
  uchar type;
  ESP_WORK *pE;

  type = pESP->Type & 0xf8;
  switch (pESP->Free0) {
    case 0:
      pESP->Be_flg = (ESPF_ON | ESPF_MOVE);
      pESP->Free0 = 1;
      pESP->Free1 = 90;
    case 1:
      if (pESP->Free1) {
        Esp_call3(ESP_BIT(ESP_BLOOD2, Rnd() % 3 + type, pESP->Mag), (short)(pESP->DirY + Rnd() % 30 * 400), pESP->pMat,
                  (SVECTOR *)&pESP->Hot_x);
        Esp_call3(ESP_BIT(ESP_BLOOD2, Rnd() % 3 + type, pESP->Mag), (short)(pESP->DirY + Rnd() % 30 * 400), pESP->pMat,
                  (SVECTOR *)&pESP->Hot_x);
        Esp_call3(ESP_BIT(ESP_BLOOD2, Rnd() % 3 + type, pESP->Mag), (short)(pESP->DirY + Rnd() % 30 * 400), pESP->pMat,
                  (SVECTOR *)&pESP->Hot_x);
        if (pESP->Free1 < 65) {
          pESP->Mag = pESP->Mag * 955 / 1000;
        }
        pESP->Free1--;
      } else {
        pE = pESP;
        pE->Routine1 = 0;
        pE->Routine0 = 0;
        pE->Be_flg = 0;
      }
      break;
  }
}

static const ATTACK_WORK Esp_46_Aw = {-1400, 0, 400, 200};

void Esp_46(void) {
  VECTOR tvec;
  long ground;
  long ck;
  SSEQUENCE *pAnm;
  ESP_WORK *pE;
  ATTACK_WORK Aw = Esp_46_Aw;

  Game.Plight_flg = PLIGHT_ON;
  pESP->Free0--;
  if (!pESP->Free0) {
    pESP->Add_y = -10;
  }
  if (pESP->Free1) {
    if (pESP->Free0 == 3) {
      Esp_call3(ESP_BIT(ESP_EXPLOSION, 0xc, 0x2000), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      if (ck == 2) {
        Esp_call3(ESP_BIT(ESP_FIRE, 0x6, Rnd() % 5 * 100 + 0x2100), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      }
    }
    return;
  }
  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  ck = 0;
  ground = Water_ck(pESP->Pos_x, pESP->Pos_x);
  if (ground && ground < pESP->Pos_y) {
    pESP->Mag = pESP->Mag * 65 / 100;
    Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x2000), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
    ck = 3;
  }
  if (Pos_em_at_ck(&tvec, pESP->DirY, &Aw, 0x20010)) {
    G.Wep_hit_pos.vx = pESP->Pos_x;
    G.Wep_hit_pos.vy = pESP->Pos_y;
    G.Wep_hit_pos.vz = pESP->Pos_z;
    ck = 2;
  }
  if (Sca_get_ground(&tvec, 2, 8192, 0) < tvec.vy) {
    ck = 1;
  }
  if (Ground_in_flg) {
    pESP->Mag = pESP->Mag * 70 / 100;
    ck = 1;
  }
  if (ck) {
    pE = pESP;
    pE->Add_x = 0;
    pE->Speed_x = 0;
    pESP->Add_y = 0;
    pESP->Anm_cnt = 12;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pESP->Speed_y = 20;
    pESP->Free0 = 6;
    pESP->Free1 = 1;
  }
}

void Esp_47(void) {
  long flg;
  long cnt0;
  long ground;
  long water;
  VECTOR tvec;
  ESP_WORK *pEsp;
  ulong no;

  Esp_01();
  pEsp = pESP;
  flg = 1;
  do {
    flg++;
    if (!(flg & 3)) {
      no = Esp_call3(ESP_BIT(ESP_SPLASH2, 0x2, pEsp->Mag), pEsp->DirY, &GsIDMATRIX, (SVECTOR *)&pEsp->Hot_x) & 0xff;
      if (no < 0xff) {
        pESP = &Esp[no];
        cnt0 = flg;
        do {
          cnt0--;
          Esp_pos(1);
          pESP->Free3 = 0;
        } while (cnt0);
        pESP->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_SEMI | ESPF_MOVE | ESPF_ANIM);
        pESP->Free3 = 6;
        pESP->Routine0 = 0;
        pESP->Routine1 = 0x44;
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        water = Water_ck(pESP->Pos_x, pESP->Pos_z);
        ground = Sca_get_ground(&tvec, 2, 0x2000, 1);
        if (water) {
          if (water < pESP->Pos_y) {
            pESP->Anm_cnt = 10;
            flg = 0;
            pESP->Transy = 0x1000;
            pESP->Routine0 = pESP->Routine1 = 0;
            pESP->Add_y = pESP->Speed_y = 0;
          }
        } else if (ground < pESP->Pos_y) {
          pESP->Anm_cnt = 10;
          flg = 0;
          pESP->Transy = 0x1000;
          pESP->Routine0 = pESP->Routine1 = 0;
          pESP->Add_y = pESP->Speed_y = 0;
        }
      } else {
        flg = 0;
      }
    }
  } while (flg);
  pESP = pEsp;
  pEsp->Routine0 = 0x55;
  pEsp->Be_flg = ESPF_ON;
  pESP->Routine1 = 0;
}

void Esp_48(void) {
  SSEQUENCE *pAnm;

  Esp_01();
  pESP->Transx += Rnd() % 5 << 9;
  pESP->Anm_cnt += Rnd() % 2;
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  pESP->Cdir_x = pESP->Free3 + Rnd() % 5 * 3;
  pESP->Cdir_y = pESP->Free4 + Rnd() % 5 * 3;
  pESP->Free0 = 4;
}

void Esp_49(void) {
  ESP_WORK *pE;

  if (pESP->Anm_cnt == pESP->Free0) {
    pESP->Add_y = -1;
    pESP->Add_x = -3;
    pE = pESP;
    pESP->Routine0 = 0;
    pE->Speed_x /= 2;
  }
}

void Esp_4a(void) {
  ulong cnt0;
  ulong bits;
  ESP_WORK *pE;

  bits = (pESP->Type & 0xf8) << 16;
  for (cnt0 = 10; cnt0 != 0; ) {
    cnt0--;
    Esp_call3(bits | 0x1a000000 | pESP->Mag, (short)(pESP->DirY + Rnd() % 30 * 400), pESP->pMat,
              (SVECTOR *)&pESP->Hot_x);
  }
  pE = pESP;
  pE->Routine1 = 0;
  pE->Routine0 = 0;
  pE->Be_flg = 0;
}

void Esp_4b(void) {
  ESP_WORK *pE;
  ESP_WORK *pEsp;
  uchar D0;

  if (Flg_ck(G.Common_flg, COM_WATERFALL_STOPPED)) {
    pE = pESP;
    if (++pE->Free4 > 90) {
      pE->Routine1 = 0;
      pE->Routine0 = 0;
      pE->Be_flg = 0;
    } else if (pE->Free3 % 5 == 0) {
      pE->Transx = pE->Transx * 80 / 100;
      D0 = Esp_call3(ESP_BIT(pE->Id, 0x1, pE->Mag), pE->DirY, pE->pMat, (SVECTOR *)&pE->Hot_x) & 0xff;
      if (D0 < 255) {
        pEsp = &Esp[D0];
        pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_SEMI | ESPF_FOLLOW | ESPF_MOVE | ESPF_ANIM);
        pEsp->Transx = pESP->Transx;
      }
    }
  } else {
    pE = pESP;
    pE->Be_flg = ESPF_ON;
    if (pE->Free3 % 5 == 0) {
      D0 = Esp_call3(ESP_BIT(pE->Id, 0x1, pE->Mag), pE->DirY, pE->pMat, (SVECTOR *)&pE->Hot_x) & 0xff;
      if (D0 < 255) {
        pEsp = &Esp[D0];
        pEsp->Be_flg = (ESPF_ON | ESPF_DISP | ESPF_SEMI | ESPF_FOLLOW | ESPF_MOVE | ESPF_ANIM);
      }
    }
  }
  pESP->Free3++;
}

void Esp_4c(void) {
  ENEMY_WORK *pAem;
  VECTOR tvec;

  tvec.vx = pESP->Pos_x;
  tvec.vy = pESP->Pos_y;
  tvec.vz = pESP->Pos_z;
  pAem = (ENEMY_WORK *)Pos_pl_at_ck(&tvec, 300, 5);
  if (pAem) {
    if (pAem->Id < 16) {
      G.Player.Poison_timer = 5400;
      G.Player.Poison_down = 30;
      Rumble_pulse(8, 0);
      Rumble_ramp(14, 180, 60, 0);
    } else {
      G.Partner_poison |= 1;
    }
    Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x2000), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
  }
}

void Esp_4d(void) {
  SVECTOR svec;
  uchar type;
  ESP_WORK *pE;

  type = pESP->Type & 0xf8;
  svec.vx = pESP->Hot_x;
  svec.vy = pESP->Hot_y;
  svec.vz = pESP->Hot_z;
  Esp_call3(ESP_BIT(ESP_SPLASH, type, pESP->Mag * 60 / 100 + Rnd() % 8 * 128),
            (short)(pESP->DirY + 624 - Rnd() % 10 * 12), pESP->pMat, &svec);
  Esp_call3(ESP_BIT(ESP_SPLASH, type, pESP->Mag * 60 / 100 + Rnd() % 8 * 128),
            (short)(pESP->DirY + 3472 + Rnd() % 10 * 12), pESP->pMat, &svec);
  svec.vy += pESP->Mag * 2 / 30;
  Esp_call3(ESP_BIT(ESP_SPLASH, type, pESP->Mag * 80 / 100 + Rnd() % 8 * 128),
            (short)(pESP->DirY + 624 - Rnd() % 10 * 12), pESP->pMat, &svec);
  Esp_call3(ESP_BIT(ESP_SPLASH, type, pESP->Mag * 80 / 100 + Rnd() % 8 * 128),
            (short)(pESP->DirY + 3472 + Rnd() % 10 * 12), pESP->pMat, &svec);
  svec.vy += pESP->Mag * 2 / 30;
  Esp_call3(ESP_BIT(ESP_SPLASH, type, pESP->Mag + Rnd() % 8 * 128), (short)(pESP->DirY + 624 - Rnd() % 10 * 12),
            pESP->pMat, &svec);
  Esp_call3(ESP_BIT(ESP_SPLASH, type, pESP->Mag + Rnd() % 8 * 128), (short)(pESP->DirY + 3472 + Rnd() % 10 * 12),
            pESP->pMat, &svec);
  pE = pESP;
  pE->Routine1 = 0;
  pE->Routine0 = 0;
  pE->Be_flg = 0;
}

void Esp_4e(void) {
  ESP_WORK *pE;

  Esp_02();
  pESP->Add_x = pESP->Add_x * pESP->Mag / 3000;
  pESP->Add_y = pESP->Add_y * pESP->Mag / 3000;
  pESP->Add_z = pESP->Add_z * pESP->Mag / 3000;
  pE = pESP;
  pE->Speed_x = (pE->Speed_x * pE->Mag) / 3000;
  pE->Speed_y = (pE->Speed_y * pE->Mag) / 3000;
  pE->Speed_z = (pE->Speed_z * pE->Mag) / 3000;
}

void Esp_4f(void) {
  VECTOR tvec;
  SVECTOR tsvec;
  ENEMY_WORK *pAem;
  ESP_WORK *pE;

  if (pESP->Padd0 == 3) {
    pESP->Transx = pESP->Transx * 93 / 100;
    pESP->Transy = pESP->Transy * 98 / 100;
  } else {
    pESP->Transx = pESP->Transx * 103 / 100;
    tvec.vx = pESP->Old_x;
    tvec.vy = pESP->Old_y;
    tvec.vz = pESP->Old_z;
    pAem = (ENEMY_WORK *)Pos_pl_at_ck(&tvec, 600, 5);
    if (pAem) {
      if (!pESP->Padd0) {
        pESP->Padd0 |= 0x80;
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        Snd_se_stad(SE_BIT(SE_ENEM, 29, SE_3D), &tvec);
        tsvec.vx = tvec.vx - pAem->Pos_x;
        tsvec.vy = tvec.vy - pAem->Pos_y;
        tsvec.vz = tvec.vz - pAem->Pos_z;
        Esp_call3(ESP_BIT(ESP_SMOKE, 0xf, 0x1000), 0, (MATRIX *)pAem->M, &tsvec);
      }
      pE = pESP;
      pE->Routine1 = 0;
      pE->Routine0 = 0;
      pE->Be_flg = 0;
      if (pAem->Id < 16) {
        Rumble_pulse(8, 0);
        Rumble_ramp(14, 180, 60, 0);
      }
    }
  }
}

void Esp_50(void) {
  VECTOR tvec;
  VECTOR tsvec;
  SSEQUENCE *pAnm;
  ESP_WORK *pE;
  ESP_WORK *pE2;
  ESP_WORK *pE3;

  pE = pESP;
  pE->Anm_cnt = 10;
  pE->Transx = 0x1000;
  pE->Transy = 0x1000;
  pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
  pESP->Anm_time = pAnm->Time;
  pE2 = pESP;
  pE2->Add_x = 0;
  pE2->Speed_x = 0;
  pE3 = pESP;
  pE3->Add_y = 0;
  pE3->Speed_y = 0;
  pESP->Routine1 = 0;
  switch (pESP->Padd0 & 0x7f) {
    case 0:
      pESP->Padd0 = 3;
      pESP->Cdir_z = 0;
      if (!(pESP->Padd0 & 0x80)) {
        tvec.vx = pESP->Pos_x;
        tvec.vy = pESP->Pos_y;
        tvec.vz = pESP->Pos_z;
        tsvec.vx = pESP->Mov_x;
        tsvec.vy = pESP->Mov_y;
        tsvec.vz = pESP->Mov_z;
        Snd_se_stad(SE_BIT(SE_ENEM, 29, SE_3D), &tvec);
        Esp_call3(ESP_BIT(ESP_EXPLOSION, 0x9, 0x1800), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
      }
      break;
    case 1:
      pESP->Padd0 = 3;
      pESP->Cdir_x = 1024;
      pESP->Cdir_y = 2048;
      pESP->Cdir_z = 0;
      break;
    case 2:
      pESP->Padd0 = 3;
      pESP->Cdir_x = 3072;
      pESP->Cdir_y = 2048;
      pESP->Cdir_z = 0;
      break;
  }
}

void Esp_51(void) {
  ESP_WORK *pEsp;
  ESP_WORK *pE;
  ESP_WORK *pE2;
  ulong D0;

  Esp_01();
  pE = pESP;
  pE->Cdir_y = 2048;
  pE->Cdir_z = 130;
  D0 = Esp_call3(ESP_BIT(pE->Id, pE->Type, pE->Mag), pE->DirY, pE->pMat, (SVECTOR *)&pE->Hot_x) & 0xff;
  if (D0 < 255) {
    pEsp = &Esp[D0];
    pEsp->Routine0 = 1;
    pEsp->Padd0 = 1;
    pEsp->Cdir_x = 1024;
    pEsp->Cdir_y = 1896;
    pEsp->Cdir_z = 4036;
  }
  pE2 = pESP;
  D0 = Esp_call3(ESP_BIT(pE2->Id, pE2->Type, pE2->Mag), pE2->DirY, pE2->pMat, (SVECTOR *)&pE2->Hot_x) & 0xff;
  if (D0 < 255) {
    pEsp = &Esp[D0];
    pEsp->Routine0 = 1;
    pEsp->Padd0 = 2;
    pEsp->Cdir_x = 3072;
    pEsp->Cdir_y = 2200;
    pEsp->Cdir_z = 4036;
  }
}

void Esp_52(void) {
  uchar type;
  ESP_WORK *pE;

  type = pESP->Type & 0xf8;
  switch (pESP->Free0) {
    case 0:
      pESP->Be_flg = (ESPF_ON | ESPF_MOVE);
      pESP->Free0 = 1;
      pESP->Free3 = pESP->Hot_y;
      Esp_call3(ESP_BIT(ESP_SPLASH, type | 1, pESP->Mag * 180 / 100), (short)(pESP->DirY + Rnd() % 30 * 400),
                pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      pESP->Hot_y -= pESP->Mag * 300 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type | 1, pESP->Mag * 150 / 100), (short)(pESP->DirY + Rnd() % 30 * 400),
                pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      pESP->Hot_y -= pESP->Mag * 290 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type | 1, pESP->Mag * 120 / 100), (short)(pESP->DirY + Rnd() % 30 * 400),
                pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      break;
    case 1:
      pESP->Free0 = 2;
      pESP->Hot_y -= pESP->Mag * 260 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type | 1, pESP->Mag * 115 / 100), (short)(pESP->DirY + Rnd() % 30 * 400),
                pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      pESP->Hot_y -= pESP->Mag * 230 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type | 1, pESP->Mag), (short)(pESP->DirY + Rnd() % 30 * 400), pESP->pMat,
                (SVECTOR *)&pESP->Hot_x);
      break;
    case 2:
      pESP->Free0 = 3;
      pESP->Hot_y -= pESP->Mag * 190 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type | 1, pESP->Mag * 90 / 100), (short)(pESP->DirY + Rnd() % 30 * 400), pESP->pMat,
                (SVECTOR *)&pESP->Hot_x);
      break;
    case 3:
      pESP->Free0 = 4;
      pESP->Hot_y += pESP->Mag * 190 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type | 1, pESP->Mag * 90 / 100), (short)(pESP->DirY + Rnd() % 30 * 400), pESP->pMat,
                (SVECTOR *)&pESP->Hot_x);
      pESP->Hot_y += pESP->Mag * 230 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type | 1, pESP->Mag * 105 / 100), (short)(pESP->DirY + Rnd() % 30 * 400),
                pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      break;
    case 4:
      pESP->Hot_y += pESP->Mag * 260 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type + 1, pESP->Mag * 110 / 100), (short)(pESP->DirY + Rnd() % 30 * 400),
                pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      pESP->Hot_y += pESP->Mag * 290 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type + 1, pESP->Mag * 140 / 100), (short)(pESP->DirY + Rnd() % 30 * 400),
                pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      pESP->Hot_y += pESP->Mag * 300 / 4096;
      Esp_call3(ESP_BIT(ESP_SPLASH, type + 1, pESP->Mag * 170 / 100), (short)(pESP->DirY + Rnd() % 30 * 400),
                pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      Esp_call3(ESP_BIT(ESP_SPLASH, type + 4, pESP->Mag), pESP->DirY, pESP->pMat, (SVECTOR *)&pESP->Hot_x);
      pE = pESP;
      pE->Routine1 = 0;
      pE->Routine0 = 0;
      pE->Be_flg = 0;
      break;
  }
}

void Esp_53(void) {
  ESP_WORK *pE;
  long ground;

  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground && ground < pESP->Pos_y) {
    Esp_call3(ESP_BIT(ESP_SPLASH, 0x5, pESP->Mag), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
  }
  pE = pESP;
  pESP->Routine1 = 0;
  pE->Routine0 = 0;
  pE->Be_flg = 0;
}

void Esp_54(void) {
  ESP_WORK *pE;

  pE = pESP;
  pE->Routine1 = 0;
  pE->Routine0 = 0;
  pE->Be_flg = 0;
  Esp_call3(ESP_BIT(ESP_GLASS, 0x0, pESP->Mag), 0, &GsIDMATRIX, (SVECTOR *)&pESP->Pos_x);
}

void Esp_55(void) {
  if (!(pESP->Free3 & 3)) {
    Esp_call3(ESP_BIT(ESP_SPLASH2, 0x2, pESP->Mag), pESP->DirY, &GsIDMATRIX, (SVECTOR *)&pESP->Hot_x);
  }
  pESP->Free3++;
}

void Esp_56(void) {
  ESP_WORK *p;

  switch (pESP->Free0) {
    case 0:
      Esp_call3(ESP_BIT(ESP_SHELL, 0x6, pESP->Mag), pESP->DirY + (uchar)(Rnd() % 30) * 400, pESP->pMat,
                (SVECTOR *)&pESP->Hot_x);
      break;
    case 1:
    case 3:
      Esp_call3(ESP_BIT(ESP_SHELL, 0x6, pESP->Mag), pESP->DirY + (uchar)(Rnd() % 30) * 400, pESP->pMat,
                (SVECTOR *)&pESP->Hot_x);
      Esp_call3(ESP_BIT(ESP_SHELL, 0x6, pESP->Mag), pESP->DirY + (uchar)(Rnd() % 30) * 400, pESP->pMat,
                (SVECTOR *)&pESP->Hot_x);
      break;
    case 2:
    case 4:
    case 5:
      break;
    case 6:
      Esp_call3(ESP_BIT(ESP_SHELL, 0x6, pESP->Mag), pESP->DirY + (uchar)(Rnd() % 30) * 400, pESP->pMat,
                (SVECTOR *)&pESP->Hot_x);
      p = pESP;
      p->Routine1 = 0;
      p->Routine0 = 0;
      p->Be_flg = 0;
      break;
  }
  pESP->Free0++;
}

void Esp_57(void) {
  VECTOR tvec;
  long ground;
  SSEQUENCE *pAnm;

  ground = Water_ck(pESP->Pos_x, pESP->Pos_z);
  if (ground && ground < pESP->Pos_y) {
    pESP->Anm_cnt = 8;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pESP->Routine0 = pESP->Routine1 = 0;
    pESP->Add_y = pESP->Speed_y = 0;
    pESP->Pos_y = ground;
  } else {
    tvec.vx = pESP->Pos_x;
    tvec.vy = pESP->Pos_y;
    tvec.vz = pESP->Pos_z;
    ground = Sca_get_ground(&tvec, 2, 0x2000, 1);
    if (ground >= pESP->Pos_y) {
      return;
    }
    pESP->Anm_cnt = 8;
    pAnm = &pESP->pAnmseq[pESP->Anm_cnt];
    pESP->Anm_time = pAnm->Time;
    pESP->Routine0 = pESP->Routine1 = 0;
    pESP->Add_y = pESP->Speed_y = 0;
    pESP->Pos_y = ground;
  }
}

void Esp_58(void) {
}

void Esp_59(void) {
}

void Esp_5a(void) {
}

void Esp_5b(void) {
}

void Esp_5c(void) {
}

void Esp_5d(void) {
}

void Esp_5e(void) {
}

void Esp_5f(void) {
}
