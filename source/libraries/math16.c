/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: math with 16 bits */
#library "libm16.n" e
#include "math16.h"

u16 min16(u16 a, u16 b) {
  return a < b ? a : b;
}
u16 max16(u16 a, u16 b) {
  return a < b ? b : a;
}
s16 smin16(s16 a, s16 b) {
  return a < b ? a : b;
}
s16 smax16(s16 a, s16 b) {
  return a < b ? b : a;
}
u16 abs16(s16 a) {
  if (a < 0) return (u16)-a;
  return (u16)a;
}
s8 sgn16(s16 a) {
  if (a < 0) return -1;
  return a != 0 ? 1 : 0;
}
/* digit by digit, in base 4 */
u8 sqrt16(u16 n) {
  u16 r;
  u16 b;
  r = 0;
  b = 0x4000;
  while (b > n) b >>= 2;
  while (b) {
    if (n >= r + b) {
      n -= r + b;
      r = (r >> 1) + b;
    }
    else r >>= 1;
    b >>= 2;
  }
  return (u8)r;
}
u16 gcd16(u16 a, u16 b) {
  u16 t;
  while (b) {
    t = a % b;
    a = b;
    b = t;
  }
  return a;
}
u16 pow16(u16 a, u8 n) {
  u16 r;
  r = 1;
  while (n) {
    if (n & 1) r = (u16)(r * a);
    n >>= 1;
    if (n) a = (u16)(a * a);
  }
  return r;
}
u16 divmod16(u16 a, u16 b, u16 *rest) {
  u16 q;
  q = a / b;
  *rest = a - (u16)(q * b);
  return q;
}
u16 muldiv16(u16 a, u16 b, u16 c) {
  return (u16)(a * b / c);
}
