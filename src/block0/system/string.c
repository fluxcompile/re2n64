#include "common/common.h"

ulong str_len(char *s);
void *memcpy(void *pDst, const void *pSrc, ulong n);

void memset(uchar *p, uchar c, long n) {
  while (n--) {
    *p++ = c;
  }
}

uchar *strncpy(uchar *pDst, uchar *pSrc, ulong n) {
  uchar *p = pDst;
  ulong i;

  for (i = 0; i < n; i++) {
    *p = *pSrc;
    if (*pSrc) {
      pSrc++;
    }
    p++;
  }
  return pDst;
}

void *memcpy_end(char *pDst, void *pSrc, ulong n) {
  memcpy(pDst, pSrc, n);
  return pDst + n;
}

char *strdup(char *s) {
  long Len;
  long i;
  char *p;

  if (!s) {
    return 0;
  }
  Len = str_len(s);
  p = malloc(Len + 1);
  for (i = 0; i <= Len; i++) {
    p[i] = s[i];
  }
  return p;
}

long strcmp(uchar *a, uchar *b) {
  long d;

  d = *a - *b;
  if (d) {
    goto Ret;
  }
  while (*a && *b) {
    d = *a++ - *b++;
    if (d) {
      goto Ret;
    }
  }
  if (d) {
    goto Ret;
  }
  if (*a) {
    return *a;
  }
  if (*b) {
    return -*b;
  }
  return 0;
Ret:
  return d;
}

ulong str_len(char *s) {
  ulong n;

  if (s == 0) {
    return 0;
  }
  for (n = 0; *(uchar *)s++; n++) {
  }
  return n;
}

char *strcpy(char *pDst, char *pSrc) {
  char *r;
  uchar c = *pSrc;

  r = pDst;
  if (c) {
    do {
      pSrc++;
      *pDst++ = c;
      c = *pSrc;
    } while (c);
  }
  *pDst = 0;
  return r;
}
