/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: math with 32 bits */
#library "libm32.n" g
#include "math32.h"

u32 min32(u32 a, u32 b) {
  return a < b ? a : b;
}
u32 max32(u32 a, u32 b) {
  return a < b ? b : a;
}
s32 smin32(s32 a, s32 b) {
  return a < b ? a : b;
}
s32 smax32(s32 a, s32 b) {
  return a < b ? b : a;
}
u32 abs32(s32 a) {
  if (a < 0) return (u32)-a;
  return (u32)a;
}
s8 sgn32(s32 a) {
  if (a < 0) return -1;
  return a != 0 ? 1 : 0;
}
/* digit by digit, in base 4 */
u16 sqrt32(u32 n) {
  u32 r;
  u32 b;
  r = 0;
  b = 0x40000000;
  while (b > n) b >>= 2;
  while (b) {
    if (n >= r + b) {
      n -= r + b;
      r = (r >> 1) + b;
    }
    else r >>= 1;
    b >>= 2;
  }
  return (u16)r;
}
u32 gcd32(u32 a, u32 b) {
  u32 t;
  while (b) {
    t = a % b;
    a = b;
    b = t;
  }
  return a;
}
u32 pow32(u32 a, u8 n) {
  u32 r;
  r = 1;
  while (n) {
    if (n & 1) r = (u32)(r * a);
    n >>= 1;
    if (n) a = (u32)(a * a);
  }
  return r;
}
u32 divmod32(u32 a, u32 b, u32 *rest) {
  u32 q;
  q = a / b;
  *rest = a - (u32)(q * b);
  return q;
}
u32 muldiv32(u32 a, u32 b, u32 c) {
  return (u32)(a * b / c);
}
