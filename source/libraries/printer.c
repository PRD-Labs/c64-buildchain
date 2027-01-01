/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: commodore's matrix printers */
#library "libprint.n" 1
#include "printer.h"

#define LFN 4
#define BUFSIZE 80
#define PAGE 792        /* a page of 66 lines, in 1/72 inch */

u8 prbuf[BUFSIZE];
u8 prn = 0;             /* bytes in it */
u8 prdev = 4;
u8 prmod = 0;
u8 prsa = 0;            /* 0, or 7 for lower case */
u8 prbad = 0;
u8 prcol = 0;
u8 prw = 1;             /* columns of a character: 1 or 2 */
u16 prpos = 0;          /* on the page */

void prflush() {
  if (prn) {
    if (dwrite(LFN, prbuf, prn) != prn) prbad = 1;
    prn = 0;
  }
}
/* a byte as it is */
void prraw(u8 c) {
  prbuf[prn++] = c;
  if (prn == BUFSIZE) prflush();
}
void prdown(u8 n) {
  prpos += n;
  while (prpos >= PAGE) prpos -= PAGE;
  prcol = 0;
}
void prputc(u8 c) {
  prraw(c);
  if (c == 13) {
    prdown(12);
    prflush();
  }
  else if (c & 0x60) {
    prcol += prw;
    if (prcol >= 80) prdown(12);        /* the printer goes on by itself */
  }
}
void prtext(u8 *s) {
  while (*s) prputc(*s++);
}
void prputs(u8 *s) {
  prtext(s);
  prputc(13);
}
void prdec(u16 n) {
  u8 t[6];
  u8 i;
  i = 5;
  t[5] = 0;
  do {
    t[--i] = (u8)(n % 10) + '0';
    n = n / 10;
  } while (n);
  prtext(&t[i]);
}
void prtab(u8 column) {
  if (column > 79) column = 79;
  while (prcol < column) prputc(' ');
}
void prfeed(u8 lines) {
  while (lines--) prputc(13);
}
void prpage() {
  if (prcol) prputc(13);
  while (prpos) {
    prputc(13);
    if (prpos < 12) prpos = 0;          /* after dots it does not come out even */
  }
}
u8 prfile() {
  return dopenx(LFN, prdev, prsa, "");
}
u8 propen(u8 device, u8 model) {
  prdev = device;
  prmod = model;
  prsa = prn = prbad = prcol = 0;
  prw = 1;
  prpos = 0;
  if (prfile()) return 1;
  /* normal characters. it shows if there is anybody, too */
  prraw(15);
  prflush();
  if (prbad == 0) return 0;
  dclose(LFN);
  return 1;
}
void prclose() {
  prflush();
  dclose(LFN);
}
u8 prerror() {
  u8 e;
  e = prbad;
  prbad = 0;
  return e;
}
void prwide(u8 on) {
  prraw(on ? 14 : 15);
  prw = on ? 2 : 1;
}
void prreverse(u8 on) {
  prraw(on ? 18 : 146);
}
void prlower(u8 on) {
  prflush();
  dclose(LFN);
  prsa = on ? 7 : 0;
  if (prfile()) prbad = 1;
}

/* ---------------------------------------- dots */
u8 prdots(u16 x, u8 *columns, u16 n) {
  u8 c;
  u8 k;
  if (prmod == MPS802 || x >= 480 || n > 480 - x) return 1;
  prraw(8);
  prraw(27);                    /* the first dot */
  prraw(16);
  prraw((u8)(x >> 8));
  prraw((u8)x);
  while (n) {
    c = *columns;
    k = 0;
    while (n && k < 255 && *columns == c) {
      columns++;
      n--;
      k++;
    }
    c |= 128;
    if (k > 3) {
      prraw(26);
      prraw(k);
      prraw(c);
    }
    else while (k--) prraw(c);
  }
  prraw(13);
  prraw(prw == 2 ? 14 : 15);    /* out of it, back to what it was */
  prdown(8);
  prflush();
  return 0;
}
/* 7 rows of the picture from row y, as 320 columns */
void prcut(u8 *bitmap, u8 y, u8 *t) {
  u8 i;
  u8 x;
  u8 m;
  u8 *p;
  u8 *q;
  u8 b;
  u16 n;
  for (n = 0; n < 320; n++) t[n] = 0;
  for (i = 1; i < 128; i <<= 1) {
    if (y > 199) return;                /* below the last one */
    p = bitmap + (u16)((u16)(y >> 3) * 320) + (y & 7);
    q = t;
    for (x = 0; x < 40; x++) {
      b = *p;
      p += 8;
      if (b == 0) q += 8;
      else for (m = 128; m; m >>= 1) {
        if (b & m) *q |= i;
        q++;
      }
    }
    y++;
  }
}
u8 prbitmap(u8 *bitmap) {
  static u8 t[320];
  u8 y;
  if (prmod == MPS802) return 1;
  for (y = 0; y < 200; y += 7) {
    prcut(bitmap, y, t);
    prdots(80, t, 320);
    if (prbad) break;
  }
  return 0;
}

/* ---------------------------------------- the screen */
/* 1 if it shows lower case */
u8 prcase() {
  u8 v;
#asm
 ioin
 lda $d018
 sta {v}
 ioout
#endasm
  return v & 2;
}
void prscreen() {
  u8 *p;
  u8 y;
  u8 x;
  u8 n;
  u8 c;
  u8 r;
  u8 any;
  u8 old;
  old = prsa;
  prlower(prcase());
  p = (u8 *)((u16)*(u8 *)0x288 << 8);
  for (y = 0; y < 25; y++) {
    n = 40;
    while (n && p[(u8)(n - 1)] == 32) n--;
    any = 0;
    for (x = 0; x < n; x++) any |= p[x] & 128;
    r = 0;
    for (x = 0; x < n; x++) {
      c = p[x];
      if ((c & 128) != r) {
        r ^= 128;
        prreverse(r);
      }
      c &= 127;
      if (c < 32) c += 64;
      else if (c >= 96) c += 64;
      else if (c >= 64) c += 128;
      if (c == 34 && any) c = 39;
      prputc(c);
    }
    prputc(13);
    p += 40;
  }
  prlower(old);
}
