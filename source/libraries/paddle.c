/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: paddles */
#library "libpad.n" k
#include "paddle.h"

u8 paddle(u8 n) {
  u8 x;
  u8 y;
  potread(n > 2 ? 2 : 1, &x, &y);
  return n & 1 ? x : y;
}
/* the buttons are on the lines for left and right */
u8 padfire(u8 n) {
  u8 j;
  j = portread(n > 2 ? 2 : 1);
  return (j & (n & 1 ? 4 : 8)) == 0;
}
