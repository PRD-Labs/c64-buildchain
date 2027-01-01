/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the 1351 mouse */
#library "libmouse.n" m
#include "mouse.h"

/* the movement from old to new. bits 1 to 6 count, bit 0 is noise */
s8 moved(u8 *old, u8 new) {
  u8 d;
  new = (new >> 1) & 63;
  d = (u8)(new - *old) & 63;
  *old = new;
  return d < 32 ? (s8)d : (s8)(d - 64);
}
/* at + d, from 0 to max */
u16 stay(u16 at, s8 d, u16 max) {
  u16 n;
  if (d < 0) {
    n = (u16)-(s16)d;
    return n > at ? 0 : at - n;
  }
  n = (u16)d;
  return max - at < n ? max : at + n;
}
void mouseinit(struct mouse *m, u8 port) {
  m->port = port;
  m->maxx = 319;
  m->maxy = 199;
  m->x = 160;
  m->y = 100;
  m->oldx = 0;
  m->oldy = 0;
  m->left = 0;
  m->right = 0;
  mouseread(m);                 /* what it says now is no movement */
  m->x = 160;
  m->y = 100;
  m->dx = 0;
  m->dy = 0;
}
u8 mouseread(struct mouse *m) {
  u8 x;
  u8 y;
  u8 j;
  potread(m->port, &x, &y);
  m->dx = moved(&m->oldx, x);
  m->dy = -moved(&m->oldy, y);          /* the mouse counts up when it goes up */
  m->x = stay(m->x, m->dx, m->maxx);
  m->y = stay(m->y, m->dy, m->maxy);
  j = portread(m->port);
  m->left = (j & 16) == 0;
  m->right = (j & 1) == 0;
  return m->dx != 0 || m->dy != 0 || m->left || m->right;
}
