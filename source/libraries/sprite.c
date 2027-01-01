/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: sprites */
#library "libsprite.n" sp
#include "sprite.h"

void spreg(u8 *r, u8 n, u8 on) {
  u8 m;
  m = (u8)1 << (n & 7);
  *r = on ? *r | m : *r & ~m;
}
u8 spopen() {
  u8 i;
  if (gfxopen()) return 1;
  *(u8 *)0xd015 = 0;
  *(u8 *)0xd010 = 0;
  *(u8 *)0xd017 = 0;
  *(u8 *)0xd01b = 0;
  *(u8 *)0xd01c = 0;
  *(u8 *)0xd01d = 0;
  for (i = 0; i < 8; i++) spframe(i, 0);
  sphit();
  sptouch();
  return 0;
}
void spclose() {
  gfxclose();
}
void spshape(u8 shape, u8 *data) {
  u16 a;
  a = (u16)(shape * 64);
  gfxcopy(shape < 32 ? GFXSHAPES + a : GFXBITMAP - 2048 + a, data, 63);
}
void spframe(u8 n, u8 shape) {
  *(u8 *)(0xcbf8 + (n & 7)) = shape < 32 ? shape + 64 : shape + 96;
}
void spset(u8 n, u8 shape, u8 color) {
  spframe(n, shape);
  *(u8 *)(0xd027 + (n & 7)) = color;
}
void spat(u8 n, s16 x, s16 y) {
#asm
 lda {n}
 and #7
 tax
 asl
 tay
 lda {y} ;y + 50, 8 to 249, is all that can be seen
 clc
 adc #50
 sta {y}
 lda {y}+1
 adc #0
 bne spao
 lda {y}
 cmp #8
 bcc spao
 cmp #250
 bcs spao
 lda {x} ;x + 24, -23 to 343
 clc
 adc #24
 sta {x}
 lda {x}+1
 adc #0
 beq spa3
 cmp #1
 beq spa2
 cmp #255
 bne spao
 lda {x}
 cmp #233
 bcc spao
 lda $02a6 ;to the left of 0 is what comes after the end of a line: 504 is
 beq spa3b ;-8 for pal, 512 for ntsc
 lda {x}
 sec
 sbc #8
 sta {x}
spa3b lda #1
 bne spa3
spa2 lda {x}
 cmp #88
 bcs spao
 lda #1
; a = the high bit of x
spa3 php
 sei
 lsr
 lda $d010
 ora sptab,x
 bcs spa4
 eor sptab,x
spa4 sta $d010
 lda {x}
 sta $d000,y
 lda {y}
 sta $d001,y
 plp
 jmp spax
spao lda #255 ;below the picture
 sta $d001,y
 jmp spax
sptab .byte 1,2,4,8,16,32,64,128
spax
#endasm
}
void spshow(u8 n, u8 on) {
  spreg((u8 *)0xd015, n, on);
}
void spbig(u8 n, u8 wide, u8 high) {
  spreg((u8 *)0xd01d, n, wide);
  spreg((u8 *)0xd017, n, high);
}
void spbehind(u8 n, u8 on) {
  spreg((u8 *)0xd01b, n, on);
}
void spmulti(u8 n, u8 on) {
  spreg((u8 *)0xd01c, n, on);
}
void spcolors(u8 c1, u8 c3) {
  *(u8 *)0xd025 = c1;
  *(u8 *)0xd026 = c3;
}
u8 sphit() {
  return *(u8 *)0xd01e;
}
u8 sptouch() {
  return *(u8 *)0xd01f;
}
