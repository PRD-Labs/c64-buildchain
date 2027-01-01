/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the koala pad */
#library "libkoala.n" l
#include "koala.h"

u8 apart(u8 a, u8 b) {
  return a > b ? a - b : b - a;
}
void koalainit(struct koala *k, u8 port) {
  k->port = port;
  k->x0 = 6;
  k->x1 = 249;
  k->y0 = 6;
  k->y1 = 249;
  k->x = 0;
  k->y = 0;
  k->down = 0;
  k->left = 0;
  k->right = 0;
  k->sx = 0;
  k->sy = 0;
  potread(port, &k->restx, &k->resty);
}
/* where v is between a and b, as a number below size */
u16 between(u8 v, u8 a, u8 b, u16 size) {
  if (v <= a) return 0;
  if (v >= b) return size - 1;
  return (u16)((u16)(u8)(v - a) * size / (u8)(b - a));
}
u8 koalaread(struct koala *k) {
  u8 x;
  u8 y;
  u8 x2;
  u8 y2;
  u8 j;
  j = portread(k->port);
  k->left = (j & 4) == 0;
  k->right = (j & 8) == 0;
  potread(k->port, &x, &y);
  potread(k->port, &x2, &y2);
  /* a pen that comes or goes gives values from anywhere: only two
     readings that agree are good */
  k->down = 0;
  if (apart(x, x2) > 4 || apart(y, y2) > 4) return 0;
  if (apart(x, k->restx) < 5 && apart(y, k->resty) < 5) return 0;
  k->down = 1;
  k->x = x2;
  k->y = y2;
  k->sx = between(x2, k->x0, k->x1, 320);
  k->sy = (u8)between(y2, k->y0, k->y1, 200);
  return 1;
}
