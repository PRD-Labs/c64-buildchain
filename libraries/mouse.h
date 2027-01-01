/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* the 1351 mouse and those like it, in its normal (proportional) mode */
#ifndef MOUSEH
#define MOUSEH
#include "ports.h"
#lib "libmouse.n"
#lib "libmouse.s"
struct mouse {
  u8 port;
  u8 oldx;              /* what it said the last time */
  u8 oldy;
  u16 x;                /* the place: 0 to maxx, 0 at the left */
  u16 y;                /* 0 to maxy, 0 at the top */
  u16 maxx;             /* mouseinit makes them 319 and 199 */
  u16 maxy;
  s8 dx;                /* the last movement. right and down are above 0 */
  s8 dy;
  u8 left;              /* the buttons, 1 = pressed */
  u8 right;
};
void mouseinit(struct mouse *m, u8 port);       /* starts in the middle */
/* call it often: a mouse only tells where it is modulo 64, so more than 31 steps
   between two calls go the wrong way. 1 if it moved or a button is pressed */
u8 mouseread(struct mouse *m);
#endif
