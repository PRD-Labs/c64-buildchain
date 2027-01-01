/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: light pens */
#library "libpen.n" n
#include "pen.h"

#define RASTER 0xd012
#define LPX 0xd013
#define LPY 0xd014
#define FLAGS 0xd019    /* bit 3: a light pen */

void peninit(struct pen *p) {
  p->dx = 12;           /* the screen starts at 24, x counts by two */
  p->dy = 50;
  p->rx = 0;
  p->ry = 0;
  p->x = 0;
  p->y = 0;
}
void penplace(struct pen *p) {
  u8 v;
  v = p->rx > p->dx ? p->rx - p->dx : 0;
  p->x = v > 159 ? 318 : v * 2;
  v = p->ry > p->dy ? p->ry - p->dy : 0;
  p->y = v > 199 ? 199 : v;
}
u8 penread(struct pen *p) {
  u8 s;
  u8 n;
  u8 old;
  u8 now;
  u8 f;
  s = portopen();
  *(u8 *)FLAGS = 8;             /* forget what was before */
  portclose(s);
  n = 0;
  old = 0;
  while (n < 5) {
    s = portopen();
    f = *(u8 *)FLAGS & 8;
    now = *(u8 *)RASTER;
    if (f) { p->rx = *(u8 *)LPX; p->ry = *(u8 *)LPY; }
    portclose(s);
    if (f) { penplace(p); return 1; }
    if (now < old) n++;         /* past line 255 or the end of a picture */
    old = now;
  }
  return 0;
}
void pencal(struct pen *p, u16 x, u8 y) {
  p->dx = p->rx - (u8)(x >> 1);
  p->dy = p->ry - y;
  penplace(p);
}
