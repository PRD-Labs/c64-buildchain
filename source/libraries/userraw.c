/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the bare lines of the user port */
#library "libraw.n" v
#include "userraw.h"

#define PRA 0xdd00      /* cia 2: bit 2 is ours. the rest is the vic and the drive */
#define PRB 0xdd01      /* every access to it gives a pulse on pc2 */
#define DDRA 0xdd02
#define DDRB 0xdd03
#define TALO 0xdd04
#define TAHI 0xdd05
#define TBLO 0xdd06
#define TBHI 0xdd07
#define SDR 0xdd0c
#define ICR 0xdd0d
#define CRA 0xdd0e
#define CRB 0xdd0f
#define SHIFTED 8       /* bits of ICR */
#define EDGE 16

u8 urstrobe = 0;
u16 urspeed = 10;
u8 urout = 255;         /* what is on the outputs. to read it would pulse pc2 */
u8 urseen = 0;          /* reading ICR clears all of it: what nobody asked for yet */

/* the chips there or not, for #allram */
void urio(u8 on) {
#asm
 lda {on}
 beq urioff
 ioin
 jmp urio9
urioff
 ioout
urio9
#endasm
}
/* did that happen? forgets it then */
u8 urtake(u8 bit) {
  urio(1);
  urseen |= *(u8 *)ICR;
  urio(0);
  if (urseen & bit) {
    urseen &= ~bit;
    return 1;
  }
  return 0;
}
u8 urtakew(u8 bit, u8 time) {
  u8 t;
  t = *(u8 *)0xa2;
  do {
    if (urtake(bit)) return 1;
  } while ((u8)(*(u8 *)0xa2 - t) < time);
  return 0;
}
void uropen(u8 outs) {
  urio(1);
  *(u8 *)ICR = 0x7f;            /* no interrupts, we ask */
  *(u8 *)CRA = 0;
  *(u8 *)CRB = 0;
  urout = 255;
  /* before they are outputs. but not without need: the pulse on pc2 would look
     like a byte to another c64 */
  if (outs) *(u8 *)PRB = 255;
  *(u8 *)DDRB = outs;
  *(u8 *)PRA = *(u8 *)PRA | 4;
  *(u8 *)DDRA = *(u8 *)DDRA | 4;
  urio(0);
  urtake(0);
  urseen = 0;
}
void urclose() {
  uropen(0);
}

/* ---------------------------------------- lines */
void urwrite(u8 v) {
  urout = v;
  urio(1);
  *(u8 *)PRB = v;
  urio(0);
}
u8 urread() {
  u8 v;
  urio(1);
  v = *(u8 *)PRB;
  urio(0);
  return v;
}
/* bit m of a register on or off */
void urbit(u8 *reg, u8 m, u8 on) {
  urio(1);
  *reg = on ? *reg | m : *reg & ~m;
  urio(0);
}
void urpin(u8 line, u8 out) {
  if (line == PA2) urbit((u8 *)DDRA, 4, out);
  else {
    if (out) urwrite(urout);
    urbit((u8 *)DDRB, (u8)1 << (line & 7), out);
  }
}
void urset(u8 line, u8 on) {
  u8 m;
  if (line == PA2) urbit((u8 *)PRA, 4, on);
  else {
    m = (u8)1 << (line & 7);
    urwrite(on ? urout | m : urout & ~m);
  }
}
u8 urget(u8 line) {
  u8 v;
  if (line == PA2) {
    urio(1);
    v = *(u8 *)PRA & 4;
    urio(0);
  }
  else v = urread() & ((u8)1 << (line & 7));
  return v != 0;
}
u8 uredge() {
  return urtake(EDGE);
}
u8 uredgew(u8 time) {
  return urtakew(EDGE, time);
}

/* ---------------------------------------- blocks */
u16 ursend(void *buf, u16 n, u8 time) {
  u16 k;
  k = 0;
  urtake(EDGE);                 /* an old one is no answer */
  urio(1);
  *(u8 *)DDRB = 255;
  urio(0);
#asm
 lda {buf}
 sta ursp+1
 lda {buf}+1
 sta ursp+2
ursnx lda {k}
 cmp {n}
 lda {k}+1
 sbc {n}+1
 bcs ursx
ursp lda $ffff
 tax
 ioin
 stx $dd01 ;pc2 pulses
 stx {urout}
 lda {urstrobe}
 beq ursnp
 lda $dd00
 and #$fb
 sta $dd00
 ora #4
 sta $dd00
ursnp ldy $a2
ursw lda $dd0d
 ora {urseen}
 sta {urseen}
 and #$10
 bne ursok
 tya
 eor #$ff
 sec
 adc $a2
 cmp {time}
 bcc ursw
 ioout
 jmp ursx
ursok eor {urseen}
 sta {urseen}
 ioout
 inc ursp+1
 bne ursp1
 inc ursp+2
ursp1 inc {k}
 bne ursnx
 inc {k}+1
 bne ursnx
ursx
#endasm
  urio(1);
  *(u8 *)DDRB = 0;
  urio(0);
  return k;
}
u16 urrecv(void *buf, u16 n, u8 time) {
  u16 k;
  k = 0;
  urio(1);
  *(u8 *)DDRB = 0;
  urio(0);
#asm
 lda {buf}
 sta urrp+1
 lda {buf}+1
 sta urrp+2
urrnx lda {k}
 cmp {n}
 lda {k}+1
 sbc {n}+1
 bcs urrx
 ioin
 ldy $a2
urrw lda $dd0d
 ora {urseen} ;it can have come before
 sta {urseen}
 and #$10
 bne urrok
 tya
 eor #$ff
 sec
 adc $a2
 cmp {time}
 bcc urrw
 ioout
 jmp urrx
urrok eor {urseen}
 sta {urseen}
 ldx $dd01 ;pc2 pulses: taken
 ioout
urrp stx $ffff
 inc urrp+1
 bne urrp1
 inc urrp+2
urrp1 inc {k}
 bne urrnx
 inc {k}+1
 bne urrnx
urrx
#endasm
  return k;
}

/* ---------------------------------------- shifting and counting */
void urshout(u8 v) {
  urtake(SHIFTED);
  urio(1);
  *(u8 *)TALO = (u8)urspeed;
  *(u8 *)TAHI = (u8)(urspeed >> 8);
  *(u8 *)CRA = 0x51;            /* timer a makes the clock */
  *(u8 *)SDR = v;
  urio(0);
  while (urtake(SHIFTED) == 0) ;
}
s16 urshin(u8 time) {
  u8 v;
  urio(1);
  if (*(u8 *)CRA & 0x40) *(u8 *)CRA = 0;
  urio(0);
  if (urtakew(SHIFTED, time) == 0) return -1;
  urio(1);
  v = *(u8 *)SDR;
  urio(0);
  return v;
}
void urcount0() {
  urio(1);
  *(u8 *)CRB = 0;
  *(u8 *)TBLO = 255;
  *(u8 *)TBHI = 255;
  *(u8 *)CRB = 0x31;
  urio(0);
}
u16 urcount() {
  u8 h;
  u8 l;
  urio(1);
  do {
    h = *(u8 *)TBHI;
    l = *(u8 *)TBLO;
  } while (h != *(u8 *)TBHI);
  urio(0);
  return 0xffff - (((u16)h << 8) | l);
}
