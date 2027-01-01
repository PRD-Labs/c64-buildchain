/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: math with 8 bits */
#library "libm8.n" d
#include "math8.h"

u8 min8(u8 a, u8 b) {
  return a < b ? a : b;
}
u8 max8(u8 a, u8 b) {
  return a < b ? b : a;
}
s8 smin8(s8 a, s8 b) {
  return a < b ? a : b;
}
s8 smax8(s8 a, s8 b) {
  return a < b ? b : a;
}
u8 abs8(s8 a) {
  if (a < 0) return (u8)-a;
  return (u8)a;
}
s8 sgn8(s8 a) {
  if (a < 0) return -1;
  return a != 0 ? 1 : 0;
}
/* digit by digit, in base 4 */
u8 sqrt8(u8 n) {
  u8 r;
  u8 b;
  r = 0;
  b = 64;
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
u8 gcd8(u8 a, u8 b) {
  u8 t;
  while (b) {
    t = a % b;
    a = b;
    b = t;
  }
  return a;
}
u8 pow8(u8 a, u8 n) {
  u8 r;
  r = 1;
  while (n) {
    if (n & 1) r = (u8)(r * a);
    n >>= 1;
    if (n) a = (u8)(a * a);
  }
  return r;
}
u8 divmod8(u8 a, u8 b, u8 *rest) {
  u8 q;
  q = a / b;
  *rest = a - (u8)(q * b);
  return q;
}
u8 muldiv8(u8 a, u8 b, u8 c) {
  return (u8)(a * b / c);
}
