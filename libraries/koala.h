/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* the koala pad */
#ifndef KOALAH
#define KOALAH
#include "ports.h"
#lib "libkoala.n"
#lib "libkoala.s"
/* use koalainit once, while nothing touches the pad: it learns
   what the pad says then. x0 to y1 are the edges of the pad. they are a guess,
   set them if yours has others */
struct koala {
  u8 port;
  u8 restx;             /* what it says when it is not touched */
  u8 resty;
  u8 x0;                /* left, right, top, bottom */
  u8 x1;
  u8 y0;
  u8 y1;
  u8 x;                 /* from here on: the last reading. 0 to 255 */
  u8 y;
  u8 down;              /* 1 = touched. if it is 0, x to sy stay as they were */
  u8 left;              /* the two buttons, 1 = pressed */
  u8 right;
  u16 sx;               /* the place on the screen, 0 to 319 */
  u8 sy;                /* and 0 to 199 */
};
void koalainit(struct koala *k, u8 port);
u8 koalaread(struct koala *k);          /* returns down */
#endif
