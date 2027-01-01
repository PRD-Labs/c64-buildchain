/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the 1520 plotter */
#library "libplot.n" 2
#include "plotter.h"

#define LFN 6
#define XMAX 479
#define YMAX 998

u8 pldev = 6;
u8 plsa = 255;          /* the file is open for this one */
u8 plbad = 0;
u8 plcase = 0;
u8 plsz = 1;
u8 plrot = 0;
s16 plx = 0;            /* where the program is */
s16 ply = 0;
s16 plpx = 0;           /* where the pen is */
s16 plpy = 0;
u8 plbuf[20];
u8 plbn = 0;

/* a line to secondary address sa */
void plsend(u8 sa, u8 *p, u8 n) {
  if (sa != plsa) {
    if (plsa != 255) dclose(LFN);
    plsa = sa;
    if (dopenx(LFN, pldev, sa, "")) plbad = 1;
  }
  if (dwrite(LFN, p, n) != n) plbad = 1;
}
void plset(u8 sa, u8 v) {
  u8 t[3];
  u8 n;
  n = 0;
  if (v > 9) { t[n++] = '1'; v -= 10; }
  t[n++] = v + '0';
  t[n++] = 13;
  plsend(sa, t, n);
}
void plnum(s16 v) {
  u16 u;
  u16 d;
  u8 k;
  u8 any;
  plbuf[plbn++] = ',';
  if (v < 0) { plbuf[plbn++] = '-'; u = (u16)-v; }
  else u = (u16)v;
  any = 0;
  for (d = 100; d; d = d / 10) {
    k = (u8)(u / d);
    u = u % d;
    if (k || any || d == 1) { plbuf[plbn++] = k + '0'; any = 1; }
  }
}
/* m or d */
void plcmd(u8 c, s16 x, s16 y) {
  plbuf[0] = c;
  plbn = 1;
  plnum(x);
  plnum(y);
  plbuf[plbn++] = 13;
  plsend(1, plbuf, plbn);
  plpx = x;
  plpy = y;
}
u8 plopen(u8 device) {
  pldev = device;
  plsa = 255;
  plbad = plcase = plrot = 0;
  plsz = 1;
  plx = ply = plpx = plpy = 0;
  plsend(7, "\n", 1);
  if (plbad) { dclose(LFN); return 1; }
  return 0;
}
void plclose() {
  plset(2, 0);
  plsend(7, "\n", 1);
  dclose(LFN);
  plsa = 255;
}
u8 plerror() {
  u8 e;
  e = plbad;
  plbad = 0;
  return e;
}
void plcolor(u8 color) {
  plset(2, color & 3);
}
void pldash(u8 n) {
  plset(5, n & 15);
}

/* ---------------------------------------- lines */
/* where is it: 1 left, 2 right, 4 below, 8 above */
u8 plout(s16 x, s16 y) {
  u8 c;
  c = 0;
  if (x < 0) c = 1;
  else if (x > XMAX) c = 2;
  if (y < -YMAX) c |= 4;
  else if (y > YMAX) c |= 8;
  return c;
}
/* a + b * c / d */
s16 plpart(s16 a, s32 b, s32 c, s32 d) {
  return (s16)(a + (s32)(b * c / d));
}
void plline(s16 x1, s16 y1, s16 x2, s16 y2) {
  u8 a;
  u8 b;
  u8 c;
  s16 x;
  s16 y;
  s16 lim;
  s32 dx;
  s32 dy;
  s16 x0;
  s16 y0;
  u8 i;
  plx = x2;
  ply = y2;
  a = plout(x1, y1);
  b = plout(x2, y2);
  dx = (s32)x2 - x1;
  dy = (s32)y2 - y1;
  x0 = x1;                              /* always from here, or it adds up */
  y0 = y1;
  i = 0;
  while (a | b) {
    if (a & b || ++i > 8) return;       /* nothing of it can be seen */
    c = a ? a : b;
    /* to the edge */
    if (c & 12) {
      lim = c & 8 ? YMAX : -YMAX;
      x = plpart(x0, dx, (s32)lim - y0, dy);
      y = lim;
    }
    else {
      lim = c & 2 ? XMAX : 0;
      y = plpart(y0, dy, (s32)lim - x0, dx);
      x = lim;
    }
    if (a) { x1 = x; y1 = y; a = plout(x, y); }
    else { x2 = x; y2 = y; b = plout(x, y); }
  }
  if (x1 != plpx || y1 != plpy) plcmd('m', x1, y1);
  plcmd('d', x2, y2);
}
void plmove(s16 x, s16 y) {
  plx = x;
  ply = y;
}
void pldraw(s16 x, s16 y) {
  plline(plx, ply, x, y);
}
void plbox(s16 x1, s16 y1, s16 x2, s16 y2) {
  plline(x1, y1, x2, y1);
  pldraw(x2, y2);
  pldraw(x1, y2);
  pldraw(x1, y1);
}
s16 plsin(s16 degrees) {
  static u16 t[91] = {
    0, 286, 572, 857, 1143, 1428, 1713, 1997, 2280, 2563, 2845, 3126,
    3406, 3686, 3964, 4240, 4516, 4790, 5063, 5334, 5604, 5872, 6138, 6402,
    6664, 6924, 7182, 7438, 7692, 7943, 8192, 8438, 8682, 8923, 9162, 9397,
    9630, 9860, 10087, 10311, 10531, 10749, 10963, 11174, 11381, 11585, 11786, 11982,
    12176, 12365, 12551, 12733, 12911, 13085, 13255, 13421, 13583, 13741, 13894, 14044,
    14189, 14330, 14466, 14598, 14726, 14849, 14968, 15082, 15191, 15296, 15396, 15491,
    15582, 15668, 15749, 15826, 15897, 15964, 16026, 16083, 16135, 16182, 16225, 16262,
    16294, 16322, 16344, 16362, 16374, 16382, 16384};
  u8 neg;
  s16 v;
  degrees = degrees % 360;
  if (degrees < 0) degrees += 360;
  neg = 0;
  if (degrees >= 180) { neg = 1; degrees -= 180; }
  if (degrees > 90) degrees = 180 - degrees;
  v = (s16)t[degrees];
  return neg ? -v : v;
}
/* r * f / 16384 */
s16 plmul(u16 r, s16 f) {
  return (s16)(((s32)r * f + 8192) >> 14);
}
void plarc(s16 x, s16 y, u16 r, s16 from, s16 degrees) {
  s16 step;
  s16 left;
  step = r > 100 ? 5 : r > 20 ? 10 : 15;
  left = degrees;
  if (left < 0) { step = -step; left = -left; }
  plmove(x + plmul(r, plsin(from + 90)), y + plmul(r, plsin(from)));
  while (left > 0) {
    if (step < 0) { if (left < -step) step = -left; left += step; }
    else { if (left < step) step = left; left -= step; }
    from += step;
    pldraw(x + plmul(r, plsin(from + 90)), y + plmul(r, plsin(from)));
  }
}
void plcircle(s16 x, s16 y, u16 r) {
  plarc(x, y, r, 0, 360);
}
void plnew(s16 y) {
  plcmd('m', 0, y);
  plsend(0, "\n", 1);                   /* that makes it the origin */
  plx = ply = plpx = plpy = 0;
}

/* ---------------------------------------- text */
void pltext(u8 *s, u8 size, u8 turned) {
  u8 n;
  if (plout(plx, ply) || *s == 0) return;
  if (plcase == 0) { plset(6, 1); plcase = 1; }
  if (size != plsz) { plset(3, size); plsz = size; }
  if (turned != plrot) { plset(4, turned); plrot = turned; }
  /* always, as the reset of the size could have moved it */
  plcmd('m', plx, ply);
  while (*s) {
    n = 0;
    while (s[n] && n < 200) n++;
    plsend(0, s, n);
    s += n;
  }
  plpx = -1;                            /* we do not know where it is now */
}
