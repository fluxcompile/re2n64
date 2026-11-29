#include "common/common.h"

void RotTransPers1(SVECTOR *v0);

ushort Proj_h_x = 1;
ushort Proj_h_y = 1;
float Persp_z_scale = 1.0f;
float Persp_z_ofs = 1.0f;
ulong D_800EFC5C = 0x00000000;
MATRIX gte_matrix BSS = {{{0}}};
SVECTOR Gte_v0 BSS = {0};
short Gte_otz BSS = {0};
ushort D_80139A7A BSS = {0};
uchar D_80139A7C[0x4] BSS = {0};
short Gte_sxy[4] BSS = {0};
short Gte_sxy1[4] BSS = {0};
short Gte_sxy2[8] BSS = {0};

void SetRotMatrix(MATRIX *m) {
  short *pDst = &gte_matrix.m[0][0];
  long i = 2;

  do {
    short *pD = pDst;
    long j = 2;
    short *pS = (short *)m;

    do {
      *pD++ = *pS++;
    } while (j--);
    pDst += 3;
    m = (MATRIX *)((short *)m + 3);
  } while (i--);
}

void SetTransMatrix(MATRIX *m) {
  long *pD = gte_matrix.t;
  long i = 2;
  long *pS = m->t;

  do {
    *pD++ = *pS++;
  } while (i--);
}

void RotTransPers1(SVECTOR *v0) {
  SVECTOR r;
  long z;
  long sx;
  long sy;
  float f;
  float w;

  Gte_v0 = *v0;
  ApplyMatrixSV(&gte_matrix, &Gte_v0, &r);
  r.vx += gte_matrix.t[0];
  r.vy += gte_matrix.t[1];
  r.vz += gte_matrix.t[2];
  if (!r.vz) {
    r.vz++;
  }
  sx = r.vx * Proj_h_x / r.vz;
  sy = r.vy * Proj_h_y / r.vz;
  z = -r.vz;
  f = z;
  Gte_sxy[2] = r.vz;
  w = (f * Persp_z_scale + Persp_z_ofs) / -f;
  Gte_sxy[0] = sx + 160;
  Gte_sxy[1] = sy + 120;
  Gte_otz = (f < -250.0f) ? (long)(w * 16352.0f + 16352.0f) : -1;
}

void gte_ldv3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2) {
  SVECTOR r;
  MATRIX *m = &gte_matrix;

  Gte_v0 = *v2;
  ApplyMatrixSV(m, &Gte_v0, &r);
  r.vx += m->t[0];
  r.vy += m->t[1];
  r.vz += m->t[2];
  if (r.vz == 0) {
    r.vz++;
  }
  Gte_sxy2[0] = r.vx * Proj_h_x / r.vz + 160;
  Gte_sxy2[1] = r.vy * Proj_h_y / r.vz + 120;
  Gte_sxy2[2] = r.vz;
  Gte_v0 = *v1;
  ApplyMatrixSV(m, &Gte_v0, &r);
  r.vx += m->t[0];
  r.vy += m->t[1];
  r.vz += m->t[2];
  if (r.vz == 0) {
    r.vz++;
  }
  Gte_sxy1[0] = r.vx * Proj_h_x / r.vz + 160;
  Gte_sxy1[1] = r.vy * Proj_h_y / r.vz + 120;
  Gte_sxy1[2] = r.vz;
  Gte_v0 = *v0;
  ApplyMatrixSV(m, &Gte_v0, &r);
  r.vx += m->t[0];
  r.vy += m->t[1];
  r.vz += m->t[2];
  if (r.vz == 0) {
    r.vz++;
  }
  Gte_sxy[0] = r.vx * Proj_h_x / r.vz + 160;
  Gte_sxy[1] = r.vy * Proj_h_y / r.vz + 120;
  Gte_sxy[2] = r.vz;
}

void gte_stsv(short *p) {
  p[0] = Gte_sxy[0];
  p[1] = Gte_sxy[1];
  p[2] = Gte_sxy[2];
}

void View_dist_get(long *pOut) {
  short *pR = &Gte_v0.vx;
  GEOM *pV = &Geom;
  long dx = pR[0] - pV->View_p[0];
  long dy = pR[1] - pV->View_p[1];
  long dz = pR[2] - pV->View_p[2];

  *pOut = SquareRoot0(dx * dx + dy * dy + dz * dz);
}

void gte_stsxy(long *p) {
  *p = (Gte_sxy[0] << 16) | (ushort)Gte_sxy[1];
}

void gte_stlvnl(long *p) {
  p[0] = Gte_sxy[0];
  p[1] = Gte_sxy[1];
  p[2] = Gte_sxy[2];
}

void gte_stsxy3(long *a, long *b, long *c) {
  *a = (Gte_sxy[0] << 16) | (ushort)Gte_sxy[1];
  *b = (Gte_sxy1[0] << 16) | (ushort)Gte_sxy1[1];
  *c = (Gte_sxy2[0] << 16) | (ushort)Gte_sxy2[1];
}

long gte_stotz(void) {
  return Gte_otz;
}

long RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, long *sxy0, long *sxy1, long *sxy2, long *p, long *flag) {
  RotTransPers1(v0);
  gte_stsxy(sxy0);
  RotTransPers1(v1);
  gte_stsxy(sxy1);
  RotTransPers1(v2);
  gte_stsxy(sxy2);
  *p = Gte_otz;
  return Gte_otz;
}

long RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0, long *sxy1, long *sxy2, long *sxy3,
                   long *p, long *flag) {
  RotTransPers1(v0);
  gte_stsxy(sxy0);
  RotTransPers1(v1);
  gte_stsxy(sxy1);
  RotTransPers1(v2);
  gte_stsxy(sxy2);
  RotTransPers1(v3);
  gte_stsxy(sxy3);
  *p = Gte_otz;
  return Gte_otz;
}
