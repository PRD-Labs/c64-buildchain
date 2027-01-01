/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: hp-gl for the 1520.
   numbers are kept in 1/1000, as they can have a point */
#library "libhpgl.n" 3
#include "hpgl.h"

#define NONE 255
#define LABEL 40

u8 hpcolors[4] = {0, 1, 2, 3};
s16 hpp0[4] = {603, 521, 10603, 7721};
u16 hpskipped = 0;

/* reading */
u8 hpst = 0;            /* 0 commands, 1 label, 2 its end mark, 3 leave one out,
                           4 to 6 escape sequences */
u8 hpc1 = 0;            /* first letter of a command */
u8 hpk = NONE;          /* the command */
u8 hpend1 = 3;          /* end of a label */
u8 hpin = 0;            /* in a number: 1, after the point: 2 to 5 */
u8 hpneg = 0;
s32 hpval = 0;
s32 hpv[8];
u8 hpn = 0;
/* the plotter they think they have */
s32 hpx = 0;
s32 hpy = 0;
s32 hplx = 0;           /* where a line of text began */
s32 hply = 0;
u8 hppen = 0;
u8 hprel = 0;
s16 hpp[4];
u8 hpsc = 0;
s32 hps[4];
s32 hpcw = 0;           /* a character with its space */
u8 hpdir = 0;           /* 0 to the right, 1 up, 2 to the left, 3 down */
u8 hpcol = 0;
u8 hplab[LABEL + 1];
u8 hpln = 0;
/* ours */
s16 hpx0 = 0;
s16 hpy0 = 0;
s32 hpnum = 1;          /* steps = units * hpnum / hpden */
s32 hpden = 1;
u8 hpturn = 0;
s16 hplong = 0;         /* steps along the paper */
u8 hpused = 0;
u8 hpmeas = 0;
s16 hpm[4];

void hpreset() {
  u8 i;
  for (i = 0; i < 4; i++) hpp[i] = hpp0[i];
  hprel = hpsc = hpdir = 0;
  hpend1 = 3;
  hpcw = 113000;                /* 0.285 cm */
  if (hpmeas == 0) pldash(0);
}
void hpinit() {
  hpreset();
  hpst = hpc1 = hpin = hpn = hppen = hpln = 0;
  hpk = NONE;
  hpx = hpy = hplx = hply = 0;
}
void hpfit(s16 x1, s16 y1, s16 x2, s16 y2, u8 turn) {
  s32 along;
  s32 across;
  s32 t;
  along = (s32)x2 - x1;
  across = (s32)y2 - y1;
  if (along < 1) along = 1;
  if (across < 1) across = 1;
  hpx0 = x1;
  hpy0 = y1;
  hpturn = turn == 2 ? along > across : turn;
  if (hpturn == 0) { t = along; along = across; across = t; }
  /* there are 479 steps across, and we take up to 990 along the paper */
  if (across * 990 > along * 479) { hpnum = 479; hpden = across; }
  else { hpnum = 990; hpden = along; }
  hplong = (s16)(along * hpnum / hpden);
}
void hpopen() {
  hpmeas = hpused = 0;
  hpskipped = 0;
  hpcol = NONE;
  hpinit();
  hpfit(0, 0, 10900, 7650, 2);
}
/* new paper */
void hpnew() {
  if (hpused) plnew(-hplong - 8);
  hpused = 0;
}

/* ---------------------------------------- from their units to ours */
/* v * a / b, to the nearest */
s32 hpscale(s32 v, s32 a, s64 b) {
  s64 t;
  t = v * a;
  if (t < 0) t -= b / 2;
  else t += b / 2;
  t = t / b;
  if (t > 100000000) t = 100000000;
  if (t < -100000000) t = -100000000;
  return (s32)t;
}
/* a length, or with abs = 1 a place, along x (i = 0) or y (1) */
s32 hpunit(s32 v, u8 i, u8 abs) {
  s32 a;
  s32 b;
  if (hpsc == 0) return v;
  a = hps[(u8)(i * 2)];
  b = hps[(u8)(i * 2 + 1)] - a;
  if (b == 0) return 0;
  if (abs) v -= a;
  if (b < 0) { v = -v; b = -b; }
  v = hpscale(v, (s32)(((s32)hpp[(u8)(i + 2)] - hpp[i]) * 1000), b);
  if (abs) v += (s32)((s32)hpp[i] * 1000);
  return v;
}
s16 hpstep(s32 v, s16 from) {
  v = hpscale(v - (s32)((s32)from * 1000), hpnum, hpden * 1000);
  if (v > 32000) return 32000;
  if (v < -32000) return -32000;
  return (s16)v;
}
s16 hpsx(s32 x, s32 y) {
  return hpturn ? hpstep(y, hpy0) : hpstep(x, hpx0);
}
s16 hpsy(s32 x, s32 y) {
  return hpturn ? -hpstep(x, hpx0) : (s16)(hpstep(y, hpy0) - hplong);
}

/* ---------------------------------------- drawing */
void hpsee(s32 x, s32 y) {
  s16 a;
  s16 b;
  a = (s16)(x / 1000);
  b = (s16)(y / 1000);
  if (hpused == 0) { hpm[0] = hpm[2] = a; hpm[1] = hpm[3] = b; hpused = 1; }
  if (a < hpm[0]) hpm[0] = a;
  if (a > hpm[2]) hpm[2] = a;
  if (b < hpm[1]) hpm[1] = b;
  if (b > hpm[3]) hpm[3] = b;
}
void hpline(s32 x1, s32 y1, s32 x2, s32 y2) {
  if (hpmeas) {
    hpsee(x1, y1);
    hpsee(x2, y2);
    return;
  }
  hpused = 1;
  plline(hpsx(x1, y1), hpsy(x1, y1), hpsx(x2, y2), hpsy(x2, y2));
}
void hpgo(s32 x, s32 y) {
  if (hppen) hpline(hpx, hpy, x, y);
  hpx = hplx = x;
  hpy = hply = y;
}
/* dx, dy from the middle, turned by d degrees */
s32 hpround(s32 a, s16 f, s32 b, s16 g) {
  return (s32)((a * (s32)f + b * (s32)g) / 16384);
}
void hparc(s32 mx, s32 my, s32 dx, s32 dy, s16 degrees, s16 chord, u8 draw) {
  s16 d;
  s16 s;
  s16 c;
  s32 x;
  s32 y;
  s32 ox;
  s32 oy;
  if (chord < 1) chord = 5;
  if (chord > 45) chord = 45;
  if (degrees < 0) chord = -chord;
  d = 0;
  ox = mx + dx;
  oy = my + dy;
  while (d != degrees) {
    d += chord;
    if (chord > 0) { if (d > degrees) d = degrees; }
    else if (d < degrees) d = degrees;
    s = plsin(d);
    c = plsin(d + 90);
    x = mx + hpround(dx, c, dy, -s);
    y = my + hpround(dx, s, dy, c);
    if (draw) hpline(ox, oy, x, y);
    ox = x;
    oy = y;
  }
  hpval = ox;                   /* where it ended */
  hpv[7] = oy;
}
void hpbox(s32 x, s32 y) {
  hpline(hpx, hpy, x, hpy);
  hpline(x, hpy, x, y);
  hpline(x, y, hpx, y);
  hpline(hpx, y, hpx, hpy);
}

/* ---------------------------------------- text */
/* n characters and m lines on */
void hpmove(s32 n, s32 m) {
  /* a line is two characters high, down is negative */
  if (hpdir == 0) { hpx += n; hpy += m; }
  else if (hpdir == 1) { hpx -= m; hpy += n; }
  else if (hpdir == 2) { hpx -= n; hpy -= m; }
  else { hpx += m; hpy -= n; }
}
void hplabel() {
  s32 x;
  s32 y;
  s16 w;
  s16 a;
  s16 b;
  u8 size;
  u8 cell;
  u8 d;
  if (hpln == 0) return;
  hplab[hpln] = 0;
  x = hpx;
  y = hpy;
  hpmove((s32)(hpcw * hpln), 0);
  if (hpmeas) {
    hpsee(x, y);
    hpsee(hpx, hpy);
    hpln = 0;
    return;
  }
  hpused = 1;
  /* the largest that is not much wider than theirs */
  w = (s16)hpscale(hpcw, (s32)(hpnum * 5), hpden * 4000);
  size = 0;
  cell = 6;
  while (size < 3 && (s16)(cell * 2) <= w) { size++; cell += cell; }
  a = hpsx(x, y);
  b = hpsy(x, y);
  d = hpturn ? (hpdir + 3) & 3 : hpdir;
  w = (s16)(u16)(hpln * cell);
  /* the 1520 has only two directions. for the others: the same place, but from
     the other end */
  if (d == 1) { a -= cell; b += w; }
  if (d == 2) { a -= w; b -= cell; }
  plmove(a, b);
  pltext(hplab, size, d & 1);
  hpln = 0;
}
void hpchar(u8 c) {
  if (c == hpend1) { hplabel(); hpst = 0; hpk = NONE; return; }
  if (c == 13) {
    hplabel();
    /* back to where the line began, but on this line */
    if (hpdir & 1) hpy = hply;
    else hpx = hplx;
    return;
  }
  if (c == 10) { hplabel(); hpmove(0, (s32)(hpcw * -2)); return; }
  if (c < 32) return;
  if (c >= 'a' && c <= 'z') c += 128;           /* ascii has capitals there */
  else if (c >= 0x61 && c <= 0x7a) c -= 32;
  hplab[hpln++] = c;
  if (hpln == LABEL) hplabel();
}

/* ---------------------------------------- commands */
s16 hpwhole(s32 v) {
  return (s16)(v / 1000);
}
/* the direction of text: the nearest of four */
void hpdirect() {
  s32 a;
  s32 b;
  hpdir = 0;
  if (hpn < 2) return;
  a = hpv[0] < 0 ? -hpv[0] : hpv[0];
  b = hpv[1] < 0 ? -hpv[1] : hpv[1];
  if (a >= b) hpdir = hpv[0] < 0 ? 2 : 0;
  else hpdir = hpv[1] < 0 ? 3 : 1;
}
/* a number is complete */
void hpnumber() {
  if (hpneg) hpval = -hpval;
  hpin = hpneg = 0;
  if (hpk == NONE) return;
  if (hpn < 7) hpv[hpn++] = hpval;
  if (hpk >= 2 && hpk <= 5 && hpn == 2) {
    hpn = 0;
    if (hprel) hpgo(hpx + hpunit(hpv[0], 0, 0), hpy + hpunit(hpv[1], 1, 0));
    else hpgo(hpunit(hpv[0], 0, 1), hpunit(hpv[1], 1, 1));
  }
}
/* the end of a command. the pairs of pa pr pu pd are done already */
void hpdone() {
  u8 i;
  u8 c;
  static u8 dash[7] = {0, 1, 3, 6, 8, 10, 12};
  s32 x;
  s32 y;
  if (hpk == NONE) return;
  if (hpin) hpnumber();
  switch (hpk) {
  case 0: hpreset(); break;                     /* df in */
  case 1: hpreset(); hppen = 0; hpgo(0, 0); break;
  case 6:                                       /* sp */
    c = hpn ? (u8)hpwhole(hpv[0]) : 0;
    if (c) {
      c = hpcolors[(u8)(c - 1) & 3];
      if (hpmeas == 0 && c != hpcol) { plcolor(c); hpcol = c; }
    }
    break;
  case 7:                                       /* lt */
    c = hpn ? (u8)hpwhole(hpv[0]) : 0;
    if (c > 6) c = 0;
    if (hpmeas == 0) pldash(dash[c]);
    break;
  case 8:                                       /* ci */
    if (hpn) hparc(hpx, hpy, hpunit(hpv[0], 0, 0), 0, 360, hpn > 1 ? hpwhole(hpv[1]) : 5, 1);
    break;
  case 9:                                       /* aa ar */
  case 10:
    if (hpn < 3) break;
    c = hpk == 9;
    x = hpunit(hpv[0], 0, c);
    y = hpunit(hpv[1], 1, c);
    if (c == 0) { x += hpx; y += hpy; }
    hparc(x, y, hpx - x, hpy - y, hpwhole(hpv[2]), hpn > 3 ? hpwhole(hpv[3]) : 5, hppen);
    hpx = hplx = hpval;
    hpy = hply = hpv[7];
    break;
  case 11:                                      /* ea ra er rr */
  case 12:
  case 13:
  case 14:
    if (hpn < 2) break;
    c = hpk & 1;
    x = hpunit(hpv[0], 0, c);
    y = hpunit(hpv[1], 1, c);
    if (c == 0) { x += hpx; y += hpy; }
    hpbox(x, y);
    break;
  case 15:                                      /* ip */
    for (i = 0; i < 4; i++) hpp[i] = i < hpn ? hpwhole(hpv[i]) : hpp0[i];
    break;
  case 16:                                      /* sc */
    hpsc = hpn > 3;
    if (hpsc) for (i = 0; i < 4; i++) hps[i] = hpv[i];
    break;
  case 17:                                      /* si: 400 units a cm, and half of
                                                   it for the space */
    hpcw = hpn ? (s32)(hpv[0] * 600) : 113000;
    break;
  case 18:                                      /* sr */
    hpcw = (s32)(((s32)hpp[2] - hpp[0]) * 15);
    hpcw = hpn ? (s32)(hpcw * hpv[0] / 1000) : (s32)(hpcw * 3 / 4);
    break;
  case 19:                                      /* di dr */
  case 20: hpdirect(); break;
  case 24:                                      /* pg af */
  case 25: if (hpmeas == 0) hpnew(); break;
  case 26:                                      /* cp */
    if (hpn > 1) hpmove((s32)(hpcw * hpv[0] / 1000), (s32)(hpcw * hpv[1] / 500));
    break;
  }
  hpk = NONE;
}
/* both letters are there */
void hpstart(u8 a, u8 b) {
  static u8 names[] = "dfinpaprpupdspltciaaareaerrarripscsisrdidrlbdtsmpgafcp";
  u8 i;
  hpn = 0;
  hpk = NONE;
  for (i = 0; names[i]; i += 2) {
    if (names[i] == a && names[(u8)(i + 1)] == b) hpk = i >> 1;
  }
  if (hpk == NONE) { hpskipped++; return; }
  if (hpk == 2) hprel = 0;
  if (hpk == 3) hprel = 1;
  if (hpk == 4) hppen = 0;
  if (hpk == 5) hppen = 1;
  if (hpk >= 21 && hpk <= 23) hpst = hpk - 20;  /* lb dt sm */
}
void hpdigit(u8 c) {
  u8 i;
  s16 f;
  if (hpin == 0) { hpin = 1; hpval = 0; }
  if (hpin == 1) {
    if (hpval < 2000000) hpval = (s32)(hpval * 10) + (s32)((s32)c * 1000);
    return;
  }
  if (hpin > 4) return;                         /* 3 of them are enough */
  f = (s16)(c * 100);
  for (i = hpin; i > 2; i--) f = f / 10;
  hpval += f;
  hpin++;
}
void hpput(u8 c) {
  c &= 127;
  switch (hpst) {
  case 1: hpchar(c); return;
  case 2: hpend1 = c; hpst = 0; hpk = NONE; return;
  case 3: hpst = 0; hpk = NONE; return;
  case 4: hpst = c == '.' ? 5 : 6; return;      /* after escape */
  case 5:                                       /* a letter. some have more, up to : */
    hpst = 0;
    if (c == '@' || c == 'h' || c == 'i' || c == 'm' || c == 'n' || c == 'p' || c == 't') hpst = 7;
    return;
  case 6: if (c >= '@' && c <= 'z') hpst = 0; return;
  case 7: if (c == ':') hpst = 0; return;
  }
  if (c == 27) { hpdone(); hpc1 = 0; hpst = 4; return; }
  if (c >= '0' && c <= '9') { hpdigit(c - '0'); return; }
  if (c == '.') {
    if (hpin == 0) hpval = 0;
    hpin = 2;
    return;
  }
  if (c >= 0x61 && c <= 0x7a) c -= 32;
  if (c >= 'a' && c <= 'z') {
    if (hpc1) { hpstart(hpc1, c); hpc1 = 0; }
    else { hpdone(); hpc1 = c; }
    return;
  }
  /* all else ends a number */
  if (hpin) hpnumber();
  if (c == '-') { hpneg = 1; return; }
  if (c == ';') hpdone();
  if (c != ' ' && c != '+') hpneg = 0;
}
void hpwrite(void *buf, u16 n) {
  u8 *p;
  p = buf;
  while (n--) hpput(*p++);
}
void hpclose() {
  if (hpst == 1) hplabel();
  hpdone();
  if (hpmeas == 0) hpnew();
  hpinit();
}
u8 hpmeasure(u8 on) {
  if (on) {
    hpused = 0;
    hpmeas = 1;
    hpinit();
    return 0;
  }
  hpclose();
  hpmeas = 0;
  on = hpused;
  hpused = 0;
  if (on == 0) return 1;
  hpfit(hpm[0], hpm[1], hpm[2], hpm[3], 2);
  return 0;
}
