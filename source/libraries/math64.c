/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: math with 64 bits */
#library "libm64.n" h
#include "math64.h"

u64 min64(u64 a, u64 b) {
  return a < b ? a : b;
}
u64 max64(u64 a, u64 b) {
  return a < b ? b : a;
}
s64 smin64(s64 a, s64 b) {
  return a < b ? a : b;
}
s64 smax64(s64 a, s64 b) {
  return a < b ? b : a;
}
u64 abs64(s64 a) {
  if (a < 0) return (u64)-a;
  return (u64)a;
}
s8 sgn64(s64 a) {
  if (a < 0) return -1;
  return a != 0 ? 1 : 0;
}
/* digit by digit, in base 4 */
u32 sqrt64(u64 n) {
  u64 r;
  u64 b;
  r = 0;
  b = 0x4000000000000000;
  while (b > n) b >>= 2;
  while (b) {
    if (n >= r + b) {
      n -= r + b;
      r = (r >> 1) + b;
    }
    else r >>= 1;
    b >>= 2;
  }
  return (u32)r;
}
u64 gcd64(u64 a, u64 b) {
  u64 t;
  while (b) {
    t = a % b;
    a = b;
    b = t;
  }
  return a;
}
u64 pow64(u64 a, u8 n) {
  u64 r;
  r = 1;
  while (n) {
    if (n & 1) r = (u64)(r * a);
    n >>= 1;
    if (n) a = (u64)(a * a);
  }
  return r;
}
u64 divmod64(u64 a, u64 b, u64 *rest) {
  u64 q;
  q = a / b;
  *rest = a - (u64)(q * b);
  return q;
}
