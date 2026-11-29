float sinf(float x);

float cosf(float x);

float Fm_rsqrt(float x);

void MtxF3_set_rot_axis(float m[3][3], float *axis, float a);

void MtxF_mul(float d[4][3], float s[4][3]);

extern long Mtx_scale_shift;

static inline void VecF_set(float *v, float x, float y, float z) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
}

static inline float VecF_dot(float *v) {
  return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

void MtxF_mul(float d[4][3], float s[4][3]) {
  float rx;
  float ry;
  float rz;

  rx = d[0][0] * s[0][0];
  ry = d[0][0] * s[0][1];
  rz = d[0][0] * s[0][2];
  rx += d[0][1] * s[1][0];
  ry += d[0][1] * s[1][1];
  rz += d[0][1] * s[1][2];
  rx += d[0][2] * s[2][0];
  ry += d[0][2] * s[2][1];
  rz += d[0][2] * s[2][2];
  d[0][0] = rx;
  d[0][1] = ry;
  rx = d[1][0] * s[0][0];
  d[0][2] = rz;
  ry = d[1][0] * s[0][1];
  rz = d[1][0] * s[0][2];
  rx += d[1][1] * s[1][0];
  ry += d[1][1] * s[1][1];
  rz += d[1][1] * s[1][2];
  rx += d[1][2] * s[2][0];
  ry += d[1][2] * s[2][1];
  rz += d[1][2] * s[2][2];
  d[1][0] = rx;
  d[1][1] = ry;
  rx = d[2][0] * s[0][0];
  d[1][2] = rz;
  ry = d[2][0] * s[0][1];
  rz = d[2][0] * s[0][2];
  rx += d[2][1] * s[1][0];
  ry += d[2][1] * s[1][1];
  rz += d[2][1] * s[1][2];
  rx += d[2][2] * s[2][0];
  ry += d[2][2] * s[2][1];
  rz += d[2][2] * s[2][2];
  d[2][0] = rx;
  d[2][1] = ry;
  rx = d[3][0] * s[0][0];
  d[2][2] = rz;
  ry = d[3][0] * s[0][1];
  rz = d[3][0] * s[0][2];
  rx += d[3][1] * s[1][0];
  ry += d[3][1] * s[1][1];
  rz += d[3][1] * s[1][2];
  rx += d[3][2] * s[2][0];
  ry += d[3][2] * s[2][1];
  rz += d[3][2] * s[2][2];
  rx += s[3][0];
  ry += s[3][1];
  d[3][0] = rx;
  rz += s[3][2];
  d[3][1] = ry;
  d[3][2] = rz;
}

void MtxF_mul_to(float a[4][3], float b[4][3], float d[4][3]) {
  float rx;
  float ry;
  float rz;

  rx = a[0][0] * b[0][0];
  ry = a[0][0] * b[0][1];
  rz = a[0][0] * b[0][2];
  rx += a[0][1] * b[1][0];
  ry += a[0][1] * b[1][1];
  rz += a[0][1] * b[1][2];
  rx += a[0][2] * b[2][0];
  ry += a[0][2] * b[2][1];
  rz += a[0][2] * b[2][2];
  d[0][0] = rx;
  d[0][1] = ry;
  rx = a[1][0] * b[0][0];
  d[0][2] = rz;
  ry = a[1][0] * b[0][1];
  rz = a[1][0] * b[0][2];
  rx += a[1][1] * b[1][0];
  ry += a[1][1] * b[1][1];
  rz += a[1][1] * b[1][2];
  rx += a[1][2] * b[2][0];
  ry += a[1][2] * b[2][1];
  rz += a[1][2] * b[2][2];
  d[1][0] = rx;
  d[1][1] = ry;
  rx = a[2][0] * b[0][0];
  d[1][2] = rz;
  ry = a[2][0] * b[0][1];
  rz = a[2][0] * b[0][2];
  rx += a[2][1] * b[1][0];
  ry += a[2][1] * b[1][1];
  rz += a[2][1] * b[1][2];
  rx += a[2][2] * b[2][0];
  ry += a[2][2] * b[2][1];
  rz += a[2][2] * b[2][2];
  d[2][0] = rx;
  d[2][1] = ry;
  rx = a[3][0] * b[0][0];
  d[2][2] = rz;
  ry = a[3][0] * b[0][1];
  rz = a[3][0] * b[0][2];
  rx += a[3][1] * b[1][0];
  ry += a[3][1] * b[1][1];
  rz += a[3][1] * b[1][2];
  rx += a[3][2] * b[2][0];
  ry += a[3][2] * b[2][1];
  rz += a[3][2] * b[2][2];
  rx += b[3][0];
  ry += b[3][1];
  d[3][0] = rx;
  rz += b[3][2];
  d[3][1] = ry;
  d[3][2] = rz;
}

void MtxF_invert_ortho(float d[4][3], float s[4][3]) {
  float x;
  float y;
  float z;
  float t;
  float r;

  x = s[3][0];
  y = s[3][1];
  z = s[3][2];
  t = s[0][0];
  d[0][0] = t;
  r = t * x;
  t = s[0][1];
  d[1][0] = t;
  r += t * y;
  t = s[0][2];
  d[2][0] = t;
  r += t * z;
  d[3][0] = -r;
  t = s[1][0];
  d[0][1] = t;
  r = t * x;
  t = s[1][1];
  d[1][1] = t;
  r += t * y;
  t = s[1][2];
  d[2][1] = t;
  r += t * z;
  d[3][1] = -r;
  t = s[2][0];
  d[0][2] = t;
  r = t * x;
  t = s[2][1];
  d[1][2] = t;
  r += t * y;
  t = s[2][2];
  d[2][2] = t;
  r += t * z;
  d[3][2] = -r;
}

void MtxF3_mul(float a[3][3], float b[3][3]) {
  float rx;
  float ry;
  float rz;

  rx = a[0][0] * b[0][0];
  ry = a[0][0] * b[0][1];
  rz = a[0][0] * b[0][2];
  rx += a[0][1] * b[1][0];
  ry += a[0][1] * b[1][1];
  rz += a[0][1] * b[1][2];
  rx += a[0][2] * b[2][0];
  ry += a[0][2] * b[2][1];
  rz += a[0][2] * b[2][2];
  a[0][0] = rx;
  a[0][1] = ry;
  rx = a[1][0] * b[0][0];
  a[0][2] = rz;
  ry = a[1][0] * b[0][1];
  rz = a[1][0] * b[0][2];
  rx += a[1][1] * b[1][0];
  ry += a[1][1] * b[1][1];
  rz += a[1][1] * b[1][2];
  rx += a[1][2] * b[2][0];
  ry += a[1][2] * b[2][1];
  rz += a[1][2] * b[2][2];
  a[1][0] = rx;
  a[1][1] = ry;
  rx = a[2][0] * b[0][0];
  a[1][2] = rz;
  ry = a[2][0] * b[0][1];
  rz = a[2][0] * b[0][2];
  rx += a[2][1] * b[1][0];
  ry += a[2][1] * b[1][1];
  rz += a[2][1] * b[1][2];
  rx += a[2][2] * b[2][0];
  ry += a[2][2] * b[2][1];
  rz += a[2][2] * b[2][2];
  a[2][0] = rx;
  a[2][1] = ry;
  a[2][2] = rz;
}

void MtxF_invert(float d[4][3], float s[4][3]) {
  float x;
  float y;
  float z;
  float t;
  float r;
  float k;
  float a;
  float b;

  r = s[0][0] * s[0][0] + s[0][1] * s[0][1] + s[0][2] * s[0][2];
  if (r > 1.001 || r < 0.999f) {
    k = 1.0f / r;
    a = s[0][0] * k;
    b = s[0][1] * k;
    r = a * s[3][0];
    d[0][0] = a;
    a = s[0][2] * k;
    r += b * s[3][1];
    d[1][0] = b;
    b = s[1][0] * k;
    r += a * s[3][2];
    d[2][0] = a;
    d[3][0] = -r;
    a = s[1][1] * k;
    r = b * s[3][0];
    d[0][1] = b;
    b = s[1][2] * k;
    r += a * s[3][1];
    d[1][1] = a;
    a = s[2][0] * k;
    r += b * s[3][2];
    d[2][1] = b;
    d[3][1] = -r;
    b = s[2][1] * k;
    r = a * s[3][0];
    d[0][2] = a;
    a = s[2][2] * k;
    r += b * s[3][1];
    d[1][2] = b;
    r += a * s[3][2];
    d[2][2] = a;
    d[3][2] = -r;
  } else {
    x = s[3][0];
    y = s[3][1];
    z = s[3][2];
    t = s[0][0];
    r = t * x;
    d[0][0] = t;
    t = s[0][1];
    d[1][0] = t;
    r += t * y;
    t = s[0][2];
    d[2][0] = t;
    r += t * z;
    d[3][0] = -r;
    t = s[1][0];
    d[0][1] = t;
    r = t * x;
    t = s[1][1];
    d[1][1] = t;
    r += t * y;
    t = s[1][2];
    d[2][1] = t;
    r += t * z;
    d[3][1] = -r;
    t = s[2][0];
    d[0][2] = t;
    r = t * x;
    t = s[2][1];
    d[1][2] = t;
    r += t * y;
    t = s[2][2];
    d[2][2] = t;
    r += t * z;
    d[3][2] = -r;
  }
}

void MtxF3_set_rot_axis(float m[3][3], float *axis, float a) {
  float x;
  float y;
  float z;
  float n;
  float r;
  float c;
  float k;

  n = VecF_dot(axis);
  if (n < 1e-11f) {
    VecF_set(m[0], 1.0f, 0.0f, 0.0f);
    VecF_set(m[1], 0.0f, 1.0f, 0.0f);
    VecF_set(m[2], 0.0f, 0.0f, 1.0f);
    return;
  }
  x = axis[0];
  y = axis[1];
  z = axis[2];
  if (n > 1.000001f || n < 0.99999f) {
    r = Fm_rsqrt(n);
    x *= r;
    y *= r;
    z *= r;
  }
  c = cosf(a);
  k = 1.0f - c;
  if (x == 0.0f) {
    float p;
    float s;
    float t;
    p = k * y;
    m[0][0] = c;
    m[1][1] = p * y + c;
    m[2][2] = k * z * z + c;
    s = sinf(a);
    m[0][1] = s * z;
    m[1][0] = -s * z;
    m[0][2] = -s * y;
    m[2][0] = s * y;
    t = p * z;
    m[1][2] = t;
    m[2][1] = t;
  } else if (y == 0.0f) {
    float p;
    float s;
    float t;
    p = k * x;
    m[1][1] = c;
    m[0][0] = p * x + c;
    m[2][2] = k * z * z + c;
    s = sinf(a);
    m[0][1] = s * z;
    m[1][0] = -s * z;
    t = p * z;
    m[0][2] = t;
    m[2][0] = t;
    m[1][2] = s * x;
    m[2][1] = -s * x;
  } else if (z == 0.0f) {
    float p;
    float s;
    float t;
    p = k * x;
    m[2][2] = c;
    m[0][0] = p * x + c;
    m[1][1] = k * y * y + c;
    s = sinf(a);
    t = p * y;
    m[0][1] = t;
    m[1][0] = t;
    m[0][2] = -s * y;
    m[2][0] = s * y;
    m[1][2] = s * x;
    m[2][1] = -s * x;
  } else {
    float p;
    float q;
    float s;
    p = k * x;
    q = k * y;
    m[0][0] = p * x + c;
    m[1][1] = q * y + c;
    m[2][2] = k * z * z + c;
    s = sinf(a);
    m[0][1] = p * y + s * z;
    m[1][0] = p * y - s * z;
    m[0][2] = p * z - s * y;
    m[2][0] = p * z + s * y;
    m[1][2] = q * z + s * x;
    m[2][1] = q * z - s * x;
  }
}

void MtxF3_rot_x(float m[3][3], float r) {
  float s;
  float c;
  float t;

  s = sinf(r);
  c = cosf(r);
  t = m[0][1];
  m[0][1] = t * c - m[0][2] * s;
  m[0][2] = t * s + m[0][2] * c;
  t = m[1][1];
  m[1][1] = t * c - m[1][2] * s;
  m[1][2] = t * s + m[1][2] * c;
  t = m[2][1];
  m[2][1] = t * c - m[2][2] * s;
  m[2][2] = t * s + m[2][2] * c;
}

void MtxF3_rot_y(float m[3][3], float r) {
  float s;
  float c;
  float t;

  s = sinf(r);
  c = cosf(r);
  t = m[0][0];
  m[0][0] = t * c + m[0][2] * s;
  m[0][2] = -t * s + m[0][2] * c;
  t = m[1][0];
  m[1][0] = t * c + m[1][2] * s;
  m[1][2] = -t * s + m[1][2] * c;
  t = m[2][0];
  m[2][0] = t * c + m[2][2] * s;
  m[2][2] = -t * s + m[2][2] * c;
}

void MtxF3_rot_z(float m[3][3], float r) {
  float s;
  float c;
  float t;

  s = sinf(r);
  c = cosf(r);
  t = m[0][0];
  m[0][0] = t * c - m[0][1] * s;
  m[0][1] = t * s + m[0][1] * c;
  t = m[1][0];
  m[1][0] = t * c - m[1][1] * s;
  m[1][1] = t * s + m[1][1] * c;
  t = m[2][0];
  m[2][0] = t * c - m[2][1] * s;
  m[2][1] = t * s + m[2][1] * c;
}

void MtxF3_rot_axis(float m[3][3], float *axis, float a) {
  float Tmp[4][3];
  float (*p)[3];

  p = Tmp;
  MtxF3_set_rot_axis(p, axis, a);
  MtxF3_mul(m, p);
}

void MtxF3_set_rot_x(float m[3][3], float a) {
  float s;
  float c;

  s = sinf(a);
  c = cosf(a);
  VecF_set(m[0], 1.0f, 0.0f, 0.0f);
  VecF_set(m[1], 0.0f, c, s);
  VecF_set(m[2], 0.0f, -s, c);
}

void MtxF3_set_rot_y(float m[3][3], float a) {
  float s;
  float c;

  s = sinf(a);
  c = cosf(a);
  VecF_set(m[0], c, 0.0f, -s);
  VecF_set(m[1], 0.0f, 1.0f, 0.0f);
  VecF_set(m[2], s, 0.0f, c);
}

void MtxF3_set_rot_z(float m[3][3], float a) {
  float s;
  float c;

  s = sinf(a);
  c = cosf(a);
  VecF_set(m[0], c, s, 0.0f);
  VecF_set(m[1], -s, c, 0.0f);
  VecF_set(m[2], 0.0f, 0.0f, 1.0f);
}

void MtxF_rot_x(float m[4][3], float r) {
  float s;
  float c;
  float t;

  s = sinf(r);
  c = cosf(r);
  t = m[0][1];
  m[0][1] = t * c - m[0][2] * s;
  m[0][2] = t * s + m[0][2] * c;
  t = m[1][1];
  m[1][1] = t * c - m[1][2] * s;
  m[1][2] = t * s + m[1][2] * c;
  t = m[2][1];
  m[2][1] = t * c - m[2][2] * s;
  m[2][2] = t * s + m[2][2] * c;
  t = m[3][1];
  m[3][1] = t * c - m[3][2] * s;
  m[3][2] = t * s + m[3][2] * c;
}

void MtxF_rot_y(float m[4][3], float r) {
  float s;
  float c;
  float t;

  s = sinf(r);
  c = cosf(r);
  t = m[0][0];
  m[0][0] = t * c + m[0][2] * s;
  m[0][2] = -t * s + m[0][2] * c;
  t = m[1][0];
  m[1][0] = t * c + m[1][2] * s;
  m[1][2] = -t * s + m[1][2] * c;
  t = m[2][0];
  m[2][0] = t * c + m[2][2] * s;
  m[2][2] = -t * s + m[2][2] * c;
  t = m[3][0];
  m[3][0] = t * c + m[3][2] * s;
  m[3][2] = -t * s + m[3][2] * c;
}

void MtxF_rot_z(float m[4][3], float r) {
  float s;
  float c;
  float t;

  s = sinf(r);
  c = cosf(r);
  t = m[0][0];
  m[0][0] = t * c - m[0][1] * s;
  m[0][1] = t * s + m[0][1] * c;
  t = m[1][0];
  m[1][0] = t * c - m[1][1] * s;
  m[1][1] = t * s + m[1][1] * c;
  t = m[2][0];
  m[2][0] = t * c - m[2][1] * s;
  m[2][1] = t * s + m[2][1] * c;
  t = m[3][0];
  m[3][0] = t * c - m[3][1] * s;
  m[3][1] = t * s + m[3][1] * c;
}

void MtxF_rot_axis(float m[4][3], float *axis, float a) {
  float Tmp[4][3];
  float (*p)[3];

  p = Tmp;
  Tmp[3][0] = 0.0f;
  Tmp[3][1] = 0.0f;
  Tmp[3][2] = 0.0f;
  MtxF3_set_rot_axis(p, axis, a);
  MtxF_mul(m, p);
}

void MtxF3_set_rot_euler(float m[3][3], float *r) {
  float sx;
  float cx;
  float sy;
  float cy;
  float sz;
  float cz;

  sx = sinf(r[0]);
  cx = cosf(r[0]);
  sy = sinf(r[1]);
  cy = cosf(r[1]);
  sz = sinf(r[2]);
  cz = cosf(r[2]);
  VecF_set(m[0], cy * cz, cy * sz, -sy);
  VecF_set(m[1], sx * sy * cz - cx * sz, sx * sy * sz + cx * cz, sx * cy);
  VecF_set(m[2], cx * sy * cz + sx * sz, cx * sy * sz - sx * cz, cx * cy);
}

void MtxF_apply(float m[4][3], float v[3]) {
  float x;
  float y;
  float z;
  float rx;
  float ry;
  float rz;

  x = v[0];
  y = v[1];
  z = v[2];
  rx = x * m[0][0];
  ry = x * m[0][1];
  rz = x * m[0][2];
  rx += y * m[1][0];
  ry += y * m[1][1];
  rz += y * m[1][2];
  rx += z * m[2][0];
  ry += z * m[2][1];
  rz += z * m[2][2];
  rx += m[3][0];
  ry += m[3][1];
  rz += m[3][2];
  v[0] = rx;
  v[1] = ry;
  v[2] = rz;
}

void MtxF3_apply(float m[3][3], float v[3]) {
  float x;
  float y;
  float z;
  float rx;
  float ry;
  float rz;

  x = v[0];
  y = v[1];
  z = v[2];
  rx = x * m[0][0];
  ry = x * m[0][1];
  rz = x * m[0][2];
  rx += y * m[1][0];
  ry += y * m[1][1];
  rz += y * m[1][2];
  rx += z * m[2][0];
  ry += z * m[2][1];
  rz += z * m[2][2];
  v[0] = rx;
  v[1] = ry;
  v[2] = rz;
}

void MtxF_to_mtx_shift(float m[4][3], long *d, long t) {
  long a;
  long b;
  float s = 1.0f / (1 << Mtx_scale_shift);

  a = m[0][0] * s * 65536.0f;
  b = m[0][1] * s * 65536.0f;
  d[0] = (a & 0xffff0000) | ((b >> 16) & 0xffff);
  d[8] = ((a << 16) & 0xffff0000) | (b & 0xffff);
  a = m[0][2] * s * 65536.0f;
  d[1] = a & 0xffff0000;
  d[9] = (a << 16) & 0xffff0000;
  a = m[1][0] * s * 65536.0f;
  b = m[1][1] * s * 65536.0f;
  d[2] = (a & 0xffff0000) | ((b >> 16) & 0xffff);
  d[10] = ((a << 16) & 0xffff0000) | (b & 0xffff);
  a = m[1][2] * s * 65536.0f;
  d[3] = a & 0xffff0000;
  d[11] = (a << 16) & 0xffff0000;
  a = m[2][0] * s * 65536.0f;
  b = m[2][1] * s * 65536.0f;
  d[4] = (a & 0xffff0000) | ((b >> 16) & 0xffff);
  d[12] = ((a << 16) & 0xffff0000) | (b & 0xffff);
  a = m[2][2] * s * 65536.0f;
  d[5] = a & 0xffff0000;
  d[13] = (a << 16) & 0xffff0000;
  if (t) {
    a = m[3][0] * s * 65536.0f;
    b = m[3][1] * s * 65536.0f;
    d[6] = (a & 0xffff0000) | ((b >> 16) & 0xffff);
    d[14] = ((a << 16) & 0xffff0000) | (b & 0xffff);
    a = m[3][2] * s * 65536.0f;
    d[7] = (a & 0xffff0000) | 1;
    d[15] = (a << 16) & 0xffff0000;
  }
}

void MtxF_to_mtx(float m[4][3], long *d, long t) {
  long a;
  long b;

  a = m[0][0] * 65536.0f;
  b = m[0][1] * 65536.0f;
  d[0] = (a & 0xffff0000) | ((b >> 16) & 0xffff);
  d[8] = ((a << 16) & 0xffff0000) | (b & 0xffff);
  a = m[0][2] * 65536.0f;
  d[1] = a & 0xffff0000;
  d[9] = (a << 16) & 0xffff0000;
  a = m[1][0] * 65536.0f;
  b = m[1][1] * 65536.0f;
  d[2] = (a & 0xffff0000) | ((b >> 16) & 0xffff);
  d[10] = ((a << 16) & 0xffff0000) | (b & 0xffff);
  a = m[1][2] * 65536.0f;
  d[3] = a & 0xffff0000;
  d[11] = (a << 16) & 0xffff0000;
  a = m[2][0] * 65536.0f;
  b = m[2][1] * 65536.0f;
  d[4] = (a & 0xffff0000) | ((b >> 16) & 0xffff);
  d[12] = ((a << 16) & 0xffff0000) | (b & 0xffff);
  a = m[2][2] * 65536.0f;
  d[5] = a & 0xffff0000;
  d[13] = (a << 16) & 0xffff0000;
  if (t) {
    a = m[3][0] * 65536.0f;
    b = m[3][1] * 65536.0f;
    d[6] = (a & 0xffff0000) | ((b >> 16) & 0xffff);
    d[14] = ((a << 16) & 0xffff0000) | (b & 0xffff);
    a = m[3][2] * 65536.0f;
    d[7] = (a & 0xffff0000) | 1;
    d[15] = (a << 16) & 0xffff0000;
  }
}
