/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: all keys at once */
#library "libkeys.n" ke
#include "keys.h"

u8 kenow[8];            /* a 1 for each key that is down */
u8 kewas[8];

void keyscan() {
#asm
 php
 sei
 ioin
 lda #$ff ;no wire on: what shows now is a joystick
 sta $dc00
 lda $dc01
 eor #$ff
 sta kejoy
 ldx #0
 lda #$fe
 sta kesel
kesc1 lda {kenow},x
 sta {kewas},x
 lda kesel
 sta $dc00
kesc2 lda $dc01
 cmp $dc01
 bne kesc2
 eor #$ff
 ora kejoy
 eor kejoy
 sta {kenow},x
 sec
 rol kesel
 inx
 cpx #8
 bne kesc1
 lda #$7f
 sta $dc00
 ioout
 plp
 jmp kesc9
kejoy .byte 0
kesel .byte 0
kesc9
#endasm
}
u8 keydown(u8 key) {
  return (kenow[(u8)(key >> 3) & 7] & ((u8)1 << (key & 7))) != 0;
}
u8 keynew(u8 key) {
  if (keydown(key) == 0) return 0;
  return (kewas[(u8)(key >> 3) & 7] & ((u8)1 << (key & 7))) == 0;
}
u8 keyfirst() {
  u8 i;
  for (i = 0; i < 64; i++) if (keydown(i)) return i;
  return 255;
}
u8 keyany() {
  return keyfirst() != 255;
}
void keykernal(u8 on) {
  *(u8 *)0x289 = on ? 10 : 0;
  if (on == 0) *(u8 *)0xc6 = 0;
}
