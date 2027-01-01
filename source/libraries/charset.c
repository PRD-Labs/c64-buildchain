/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: characters, tiles, scrolling */
#library "libchars.n" ch
#include "charset.h"

u8 chopen() {
  return gfxopen();
}
void chclose() {
  gfxclose();
}
void chsets(u8 first, u8 *data, u16 n) {
  gfxcopy(GFXCHARS + (u16)(first * 8), data, (u16)(n * 8));
}
void chset(u8 code, u8 *data) {
  chsets(code, data, 1);
}
void chget(u8 code, u8 *data) {
  gfxread(data, GFXCHARS + (u16)(code * 8), 8);
}
void chrom(u8 lower) {
  gfxrom(lower);
}
void chmulti(u8 on, u8 c1, u8 c2) {
  gfxbits = on ? gfxbits | 2 : gfxbits & 1;
  *(u8 *)0xd022 = c1;
  *(u8 *)0xd023 = c2;
  gfxmode();
}
void chtile(s8 x, s8 y, u8 *codes, u8 w, u8 h, u8 color) {
  u8 *s;
  u8 *c;
  u8 i;
  s8 k;
  while (h--) {
    if (y >= 0 && y < 25) {
      s = (u8 *)(GFXSCREEN + (u16)((u8)y * 40));
      c = s + 0x1000;
      k = x;
      for (i = 0; i < w; i++) {
        if (k >= 0 && k < 40) {
          s[(u8)k] = codes[i];
          c[(u8)k] = color;
        }
        k++;
      }
    }
    codes += w;
    y++;
  }
}
void chfine(u8 x, u8 y) {
  *(u8 *)0xd016 = (*(u8 *)0xd016 & 0xf8) | (x & 7);
  *(u8 *)0xd011 = (*(u8 *)0xd011 & 0x78) | ((y + 3) & 7);
}
void chnarrow(u8 on) {
  *(u8 *)0xd016 = on ? *(u8 *)0xd016 & 0xf7 : *(u8 *)0xd016 | 8;
  *(u8 *)0xd011 = on ? *(u8 *)0xd011 & 0x77 : (*(u8 *)0xd011 & 0x7f) | 8;
}
/* a row and its colors from one place to another. dir = 1 begins at the end. the
   loops do 39 or 40 characters: from is the first one */
void chrow(u16 from, u16 to, u8 n, u8 dir) {
#asm
 lda {from}
 sta chr1+1
 sta chr3+1
 sta chr5+1
 sta chr7+1
 lda {from}+1
 sta chr1+2
 sta chr5+2
 clc
 adc #$10 ;the colors are $1000 further
 sta chr3+2
 sta chr7+2
 lda {to}
 sta chr2+1
 sta chr4+1
 sta chr6+1
 sta chr8+1
 lda {to}+1
 sta chr2+2
 sta chr6+2
 clc
 adc #$10
 sta chr4+2
 sta chr8+2
 lda {dir}
 bne chr9
 ldx #0
chr1 lda $ffff,x
chr2 sta $ffff,x
chr3 lda $ffff,x
chr4 sta $ffff,x
 inx
 cpx {n}
 bne chr1
 beq chr0
chr9 ldx {n}
 dex
chr5 lda $ffff,x
chr6 sta $ffff,x
chr7 lda $ffff,x
chr8 sta $ffff,x
 dex
 bpl chr5
chr0
#endasm
}
void chblank(u16 at, u8 n, u8 step) {
  u8 *p;
  p = (u8 *)at;
  while (n--) {
    *p = 32;
    p += step;
  }
}
void chleft() {
  u16 p;
  for (p = GFXSCREEN; p < GFXSCREEN + 1000; p += 40) chrow(p + 1, p, 39, 0);
  chblank(GFXSCREEN + 39, 25, 40);
}
void chright() {
  u16 p;
  for (p = GFXSCREEN; p < GFXSCREEN + 1000; p += 40) chrow(p, p + 1, 39, 1);
  chblank(GFXSCREEN, 25, 40);
}
void chup() {
  u16 p;
  for (p = GFXSCREEN; p < GFXSCREEN + 960; p += 40) chrow(p + 40, p, 40, 0);
  chblank(GFXSCREEN + 960, 40, 1);
}
void chdown() {
  u16 p;
  for (p = GFXSCREEN + 960; p > GFXSCREEN; p -= 40) chrow(p - 40, p, 40, 0);
  chblank(GFXSCREEN, 40, 1);
}
