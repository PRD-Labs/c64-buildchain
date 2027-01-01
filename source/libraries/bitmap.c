/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: pictures */
#library "libbit.n" bm
#include "bitmap.h"

u8 bmmulti = 0;
s16 bmright = 319;      /* the last x */
u8 bmpat = 255;         /* the color, for all dots of a byte */
u8 bminv = 0;           /* 1 = turn them over */
u8 bmleft = 0;          /* which way the steps go */
u8 bmup = 0;

u8 bmopen(u8 multi) {
  if (gfxopen()) return 1;
  bmmulti = multi != 0;
  bmright = multi ? 159 : 319;
  bmcls(1, 0);
  gfxbits = multi ? 3 : 1;
  gfxmode();
  return 0;
}
void bmclose() {
  gfxclose();
}
/* the routines for all of it. they are used with $01 = $34. */
void bmasm() {
#asm
 jmp bmax
; where the dot at bmxx, a is: rp = the byte, x = the dot in it
bmwhere tay
 and #7
 sta rp
 tya
 lsr
 lsr
 lsr
 tay
 lda {bmmulti}
 bne bmwh1
 lda bmxx
 and #$f8
 ora rp
 clc
 adc bmrlo,y
 sta rp
 lda bmxx+1
 adc bmrhi,y
 sta rp+1
 lda bmxx
 and #7
 tax
 rts
bmwh1 lda bmxx ;half as many, each twice as broad
 and #$7c
 asl
 ora rp
 clc
 adc bmrlo,y
 sta rp
 lda bmrhi,y
 adc #0
 ldy bmxx ;128 and more: another 256 to the right
 bpl bmwh2
 clc
 adc #1
bmwh2 sta rp+1
 lda bmxx
 and #3
 ora #8
 tax
 rts
; the dot x at rp gets the color
bmput ldy #0
 lda {bminv}
 bne bmpu1
 lda (rp),y
 eor {bmpat}
 and bmmask,x
 eor (rp),y
 sta (rp),y
 rts
bmpu1 lda (rp),y
 eor bmmask,x
 sta (rp),y
 rts
; a step to the side
bmsx lda {bmleft}
 bne bmsx3
 inx
 cpx #8
 beq bmsx1
 cpx #12
 bne bmsx2
 ldx #8 ;the first of 4 broad ones
 .byte $2c
bmsx1 ldx #0
bmsx0 lda rp
 clc
 adc #8
 sta rp
 bcc bmsx2
 inc rp+1
bmsx2 rts
bmsx3 cpx #8
 beq bmsx4
 dex
 bpl bmsx2
 ldx #7
 bne bmsx5
bmsx4 ldx #11
bmsx5 lda rp
 sec
 sbc #8
 sta rp
 bcs bmsx2
 dec rp+1
 rts
; a step up or down
bmsy lda {bmup}
 bne bmsy2
 inc rp
 beq bmsy0
 lda rp
 and #7
 bne bmsx2
 beq bmsy1
bmsy0 inc rp+1
bmsy1 lda rp ;the next row of fields: 320 - 8
 clc
 adc #$38
 sta rp
 lda rp+1
 adc #1
 sta rp+1
 rts
bmsy2 lda rp
 and #7
 bne bmsy3
 lda rp
 sec
 sbc #$39
 sta rp
 lda rp+1
 sbc #1
 sta rp+1
 rts
bmsy3 dec rp
 rts
; the next byte to the side
bmsx6 lda {bmleft}
 beq bmsx0
 bne bmsx5
bmstep .byte 0
bmxx .word 0
bmmask .byte 128,64,32,16,8,4,2,1,192,48,12,3
bmrlo .byte 0,64,128,192,0,64,128,192,0,64,128,192,0,64,128,192,0,64,128,192,0,64,128,192,0
bmrhi .byte 224,225,226,227,229,230,231,232,234,235,236,237,239,240,241,242,244,245,246,247,249,250,251,252,254
bmax
#endasm
}
void bmset(u8 c) {
  bmasm();
  bminv = 0;
  if (bmmulti) bmpat = (u8)((c & 3) * 0x55);
  else {
    bmpat = c ? 255 : 0;
    bminv = c == 2;
  }
}

/* ---------------------------------------- colors */
void bmcls(u8 fore, u8 back) {
  gfxfill(GFXBITMAP, 0, 8000);
  gfxfill(GFXSCREEN, (fore << 4) | (back & 15), 1000);
}
void bmcolors(u8 background, u8 third) {
  u16 p;
  *(u8 *)0xd021 = background;
  for (p = 0xd800; p < 0xdbe8; p++) *(u8 *)p = third;
}
void bmcell(u8 x, u8 y, u8 w, u8 h, u8 fore, u8 back, u8 third) {
  u8 *p;
  u8 *q;
  u8 i;
  if (x > 39 || y > 24) return;
  if (w > 40 - x) w = 40 - x;
  if (h > 25 - y) h = 25 - y;
  p = (u8 *)(GFXSCREEN + (u16)(y * 40) + x);
  q = p + 0x1000;
  while (h--) {
    for (i = 0; i < w; i++) {
      p[i] = (fore << 4) | (back & 15);
      if (bmmulti) q[i] = third;
    }
    p += 40;
    q += 40;
  }
}

/* ---------------------------------------- dots */
void bmdot(s16 x, s16 y, u8 c) {
  if (x < 0 || x > bmright || y < 0 || y > 199) return;
  bmset(c);
#asm
 lda #$34
 sta $01
 lda {x}
 sta bmxx
 lda {x}+1
 sta bmxx+1
 lda {y}
 jsr bmwhere
 jsr bmput
 lda #$36
 sta $01
#endasm
}
u8 bmget(s16 x, s16 y) {
  u8 v;
  if (x < 0 || x > bmright || y < 0 || y > 199) return 0;
  bmasm();
#asm
 lda #$34
 sta $01
 lda {x}
 sta bmxx
 lda {x}+1
 sta bmxx+1
 lda {y}
 jsr bmwhere
 ldy #0
 lda (rp),y
 and bmmask,x
 sta {v}
 lda #$36
 sta $01
#endasm
  if (v == 0) return 0;
  if (bmmulti == 0) return 1;
  while ((v & 3) == 0) v >>= 2;
  return v;
}

/* ---------------------------------------- lines */
/* where is it: 1 left, 2 right, 4 above, 8 below */
u8 bmout(s16 x, s16 y) {
  u8 c;
  c = 0;
  if (x < 0) c = 1;
  else if (x > bmright) c = 2;
  if (y < 0) c |= 4;
  else if (y > 199) c |= 8;
  return c;
}
s16 bmpart(s16 a, s32 b, s32 c, s32 d) {
  return (s16)(a + (s32)(b * c / d));
}
/* n + 1 dots from x, y. for each one along the longer side err goes down by
   minor, and below 0 there is a step along the other one */
void bmdraw(s16 x, u8 y, u16 n, u16 minor, u8 steep) {
  s16 err;
  err = (s16)(n >> 1);
#asm
 lda #$34
 sta $01
 lda {x}
 sta bmxx
 lda {x}+1
 sta bmxx+1
 lda {y}
 jsr bmwhere
 lda {n}
 sta bmdn
 lda {n}+1
 sta bmdn+1
bmdr1 jsr bmput
 lda bmdn
 ora bmdn+1
 beq bmdr9
 lda bmdn
 bne bmdr2
 dec bmdn+1
bmdr2 dec bmdn
 lda {err}
 sec
 sbc {minor}
 sta {err}
 lda {err}+1
 sbc {minor}+1
 sta {err}+1
 bpl bmdr4
 lda {err}
 clc
 adc {n}
 sta {err}
 lda {err}+1
 adc {n}+1
 sta {err}+1
 lda {steep}
 beq bmdr3
 jsr bmsx
 jsr bmsy
 jmp bmdr1
bmdr3 jsr bmsy
 jsr bmsx
 jmp bmdr1
bmdr4 lda {steep}
 bne bmdr5
 jsr bmsx
 jmp bmdr1
bmdr5 jsr bmsy
 jmp bmdr1
bmdn .word 0
bmdr9 lda #$36
 sta $01
#endasm
}
void bmline(s16 x1, s16 y1, s16 x2, s16 y2, u8 c) {
  u8 a;
  u8 b;
  u8 k;
  u8 i;
  s16 x;
  s16 y;
  s16 lim;
  s32 dx;
  s32 dy;
  s16 x0;
  s16 y0;
  a = bmout(x1, y1);
  b = bmout(x2, y2);
  if (a | b) {
    dx = (s32)x2 - x1;
    dy = (s32)y2 - y1;
    x0 = x1;
    y0 = y1;
    i = 0;
    while (a | b) {
      if (a & b || ++i > 8) return;
      k = a ? a : b;
      if (k & 12) {
        lim = k & 8 ? 199 : 0;
        x = bmpart(x0, dx, (s32)lim - y0, dy);
        y = lim;
      }
      else {
        lim = k & 2 ? bmright : 0;
        y = bmpart(y0, dy, (s32)lim - x0, dx);
        x = lim;
      }
      if (a) { x1 = x; y1 = y; a = bmout(x, y); }
      else { x2 = x; y2 = y; b = bmout(x, y); }
    }
  }
  bmset(c);
  x = x2 - x1;
  y = y2 - y1;
  a = x < 0;
  b = y < 0;
  if (a) x = -x;
  if (b) y = -y;
  bmleft = a;
  bmup = b;
  if (x >= y) bmdraw(x1, (u8)y1, (u16)x, (u16)y, 0);
  else bmdraw(x1, (u8)y1, (u16)y, (u16)x, 1);
}
void bmbox(s16 x1, s16 y1, s16 x2, s16 y2, u8 c) {
  s16 t;
  if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
  /* no dot twice, or color 2 would not work */
  bmline(x1, y1, x2, y1, c);
  if (y1 == y2) return;
  bmline(x1, y2, x2, y2, c);
  if (++y1 > --y2) return;
  bmline(x1, y1, x1, y2, c);
  if (x1 != x2) bmline(x2, y1, x2, y2, c);
}

/* ---------------------------------------- full ones */
/* a row of dots, x1 to x2 with x1 not above x2. what is off the screen is left
   out */
void bmrow(s16 x1, s16 x2, s16 y) {
#asm
 lda {y}+1
 bne bmro0
 lda {y}
 cmp #200
 bcs bmro0
 lda {x2}+1
 bmi bmro0
 lda {bmright} ;x2 beyond the right edge?
 cmp {x2}
 lda {bmright}+1
 sbc {x2}+1
 bcs bmro1
 lda {bmright}
 sta {x2}
 lda {bmright}+1
 sta {x2}+1
bmro1 lda {x1}+1
 bpl bmro2
 lda #0
 sta {x1}
 sta {x1}+1
bmro2 lda {x2}
 cmp {x1}
 lda {x2}+1
 sbc {x1}+1
 bcs bmro3
bmro0 jmp bmsp9
bmro3 lda #$34
 sta $01
 lda {x2}
 sta bmxx
 lda {x2}+1
 sta bmxx+1
 lda {y}
 jsr bmwhere
 lda bmrm,x
 sta bmsr
 lda rp
 sta bmse
 lda rp+1
 sta bmse+1
 lda {x1}
 sta bmxx
 lda {x1}+1
 sta bmxx+1
 lda {y}
 jsr bmwhere
 ldy bmlm,x
 lda bmse ;how many bytes further is the end? /8
 sec
 sbc rp
 sta bmse
 lda bmse+1
 sbc rp+1
 lsr
 lda bmse
 ror
 lsr
 lsr
 tax
 tya
 cpx #0
 bne bmsp1
 and bmsr ;all in one
 jsr bmmix
 jmp bmsp8
bmsp1 jsr bmmix
bmsp2 lda rp
 clc
 adc #8
 sta rp
 bcc bmsp3
 inc rp+1
bmsp3 dex
 beq bmsp5
 lda {bminv}
 bne bmsp4
 lda {bmpat}
 sta (rp),y
 jmp bmsp2
bmsp4 lda (rp),y
 eor #255
 sta (rp),y
 jmp bmsp2
bmsp5 lda bmsr
 jsr bmmix
bmsp8 lda #$36
 sta $01
 jmp bmsp9
; the dots of mask a
bmmix sta bmsm
 ldy #0
 lda {bminv}
 bne bmmi1
 lda (rp),y
 eor {bmpat}
 and bmsm
 eor (rp),y
 sta (rp),y
 rts
bmmi1 lda (rp),y
 eor bmsm
 sta (rp),y
 rts
bmsr .byte 0
bmsm .byte 0
bmse .word 0
bmlm .byte 255,127,63,31,15,7,3,1,255,63,15,3
bmrm .byte 128,192,224,240,248,252,254,255,192,240,252,255
bmsp9
#endasm
}
void bmfill(s16 x1, s16 y1, s16 x2, s16 y2, u8 c) {
  s16 t;
  if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
  if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
  if (y1 < 0) y1 = 0;
  if (y2 > 199) y2 = 199;
  bmset(c);
  while (y1 <= y2) { bmrow(x1, x2, y1); y1++; }
}
/* half of a broad dot, for circles */
s16 bmhalf(s16 x) {
  return bmmulti ? x >> 1 : x;
}
/* one row of a ring: h dots from the middle, and i is the inner end */
void bmring(s16 x, s16 y, s16 h, s16 i) {
  bmrow(x + i, x + h, y);
  bmrow(x - h, x - i, y);
}
void bmround(s16 x, s16 y, u8 r, u8 full) {
  s16 a;
  s16 b;
  s16 d;
  s16 h;
  s16 i;
  s16 last;
  /* row by row from the middle. a is the largest for which a * a + b * b is not
     more than r * r + r. d is by how much it is */
  a = r;
  d = -(s16)r;
  last = bmhalf(a);
  for (b = 1; b <= (s16)r + 1; b++) {
    /* the row before: how far in does it go? to where this one ends */
    d += b + b - 1;
    while (d > 0 && a) {
      d -= a + a - 1;
      a--;
    }
    h = bmhalf(a);
    i = full || b > (s16)r ? 0 : h + 1;
    if (i > last) i = last;
    if (i == 0) {
      bmrow(x - last, x + last, y + b - 1);
      if (b > 1) bmrow(x - last, x + last, y - b + 1);
    }
    else {
      bmring(x, y + b - 1, last, i);
      if (b > 1) bmring(x, y - b + 1, last, i);
    }
    last = h;
  }
}
void bmcircle(s16 x, s16 y, u8 r, u8 c) {
  bmset(c);
  bmround(x, y, r, 0);
}
void bmdisc(s16 x, s16 y, u8 r, u8 c) {
  bmset(c);
  bmround(x, y, r, 1);
}

/* ---------------------------------------- filling */
/* how many dots from x on have the color bmold (same = 1), or not (0)? max at
   most. goes to the left if bmleft is 1 */
u8 bmold = 0;
u16 bmlen(u16 x, u8 y, u8 same, u16 max) {
  u16 n;
  n = 0;
#asm
 lda #$34
 sta $01
 lda {x}
 sta bmxx
 lda {x}+1
 sta bmxx+1
 lda {y}
 jsr bmwhere
 lda #8
 ldy {bmmulti}
 beq bmle0
 lda #4
bmle0 sta bmstep
bmle1 lda {n}
 cmp {max}
 bne bmle2
 lda {n}+1
 cmp {max}+1
 beq bmle9
bmle2 ldy #0
; a whole byte at once, if we are at its beginning and it is all the same
 lda {bmleft}
 beq bmle6
 cpx #7
 beq bmle7
 cpx #11
 beq bmle7
 bne bmle8
bmle6 txa
 and #7
 bne bmle8
bmle7 lda (rp),y
 eor {bmold}
 beq bmlea
 cmp #255
 bne bmle8
 lda {bmmulti} ;of broad ones that says nothing
 bne bmle8
 lda {same}
 bne bmle9
 beq bmleb
bmlea lda {same}
 beq bmle9
bmleb lda {n}
 clc
 adc bmstep
 tay
 lda {n}+1
 adc #0
 cmp {max}+1
 bcc bmlec
 bne bmle8
 cpy {max}
 bcc bmlec
 bne bmle8
bmlec sty {n}
 sta {n}+1
 jsr bmsx6
 jmp bmle1
bmle8 ldy #0
 lda (rp),y
 eor {bmold}
 and bmmask,x
 beq bmle3
 lda {same}
 bne bmle9
 beq bmle4
bmle3 lda {same}
 beq bmle9
bmle4 inc {n}
 bne bmle5
 inc {n}+1
bmle5 jsr bmsx
 jmp bmle1
bmle9 lda #$36
 sta $01
#endasm
  return n;
}
u8 bmpaint(s16 x, s16 y, u8 c) {
  static u16 px[64];
  static u8 py[64];
  u8 n;
  u8 r;
  u8 k;
  u8 v;
  u8 w;
  u16 p;
  u16 a;
  u16 b;
  if (x < 0 || x > bmright || y < 0 || y > 199) return 0;
  k = bmget(x, y);
  bmset(c);
  bmold = bmmulti ? (u8)(k * 0x55) : k ? 255 : 0;
  if (bmold == bmpat) return 0;
  r = 0;
  n = 1;
  px[0] = (u16)x;
  py[0] = (u8)y;
  while (n) {
    n--;
    a = px[n];
    v = w = py[n];
    /* a row to both sides */
    bmleft = 0;
    b = bmlen(a, v, 1, (u16)bmright - a + 1);
    if (b == 0) continue;               /* done meanwhile */
    b += a - 1;
    bmleft = 1;
    a -= bmlen(a, v, 1, a + 1) - 1;
    bmrow((s16)a, (s16)b, (s16)v);
    /* and what is open above and below it */
    bmleft = 0;
    for (k = 0; k < 2; k++) {
      if (k == 0) { if (w == 0) continue; v = w - 1; }
      else { if (w == 199) break; v = w + 1; }
      p = a;
      while (1) {
        p += bmlen(p, v, 0, b - p + 1);
        if (p > b) break;
        if (n == 64) r = 1;
        else { px[n] = p; py[n] = v; n++; }
        p += bmlen(p, v, 1, b - p + 1);
        if (p > b) break;
      }
    }
  }
  return r;
}

/* ---------------------------------------- text and pictures */
void bmtext(u8 x, u8 y, u8 *s) {
  u8 c;
  u8 d;
  while (c = *s++) {
    if (x > 39 || y > 24) return;
    d = c & 0x7f;
    if (d < 32) continue;
    if (d >= 64) d = c & 0x80 || d >= 96 ? (d & 0x1f) + 64 : d - 64;
    else if (c & 0x80) d = d + 64;
    gfxcopy(GFXBITMAP + (u16)(y * 320) + (u16)(x * 8), (void *)(GFXCHARS + (u16)(d * 8)), 8);
    x++;
  }
}
/* n bytes of file 2. hidden = 0: to the colors. 1 = there were not that many */
u8 bmfrom(u16 to, u16 n, u8 hidden) {
  u8 b[200];
  u8 k;
  u8 i;
  while (n) {
    k = n > 200 ? 200 : (u8)n;
    if (dread(2, b, k) != k) return 1;
    if (hidden) gfxcopy(to, b, k);
    else for (i = 0; i < k; i++) *(u8 *)(to + i) = b[i];
    to += k;
    n -= k;
  }
  return 0;
}
u8 bmkoala(u8 *name) {
  u8 e;
  u8 b[2];
  if (e = dopen(2, name, 0)) return e;
  e = 1;
  if (dread(2, b, 2) == 2) {
    e = bmfrom(GFXBITMAP, 8000, 1);
    if (e == 0) e = bmfrom(GFXSCREEN, 1000, 1);
    if (e == 0) e = bmfrom(0xd800, 1000, 0);
    if (e == 0) e = bmfrom(0xd021, 1, 0);
  }
  dclose(2);
  return e;
}
