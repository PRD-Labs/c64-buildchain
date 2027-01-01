/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* a light pen. it works in port 1 only, and on a tube: the pen sees the beam go
   by, and the video chip notes where that was. so it needs some light: it sees
   nothing where the screen is black. x is good to 2 dots.
   space, some other keys and the button of joystick 1 use the same line, and
   look like a pen */
#ifndef PENH
#define PENH
#include "ports.h"
#lib "libpen.n"
#lib "libpen.s"
struct pen {
  u8 dx;                /* what the chip says at the upper left corner, */
  u8 dy;                /* see pencal */
  u8 rx;                /* what the chip said last */
  u8 ry;
  u16 x;                /* the place on the screen: 0 to 318 */
  u8 y;                 /* 0 to 199 */
};
void peninit(struct pen *p);
/* waits for the beam, 1/12 s at most. 1 = the pen saw light, 0 = not,
   and x and y are as before. the switch of the pen, if it has one, is on one of
   the lines of portread(1), which one depends on the pen */
u8 penread(struct pen *p);
/* every pen is late by a bit. hold it to a place you know, use penread, then say
   where it is: from then on that place is right */
void pencal(struct pen *p, u16 x, u8 y);
#endif
