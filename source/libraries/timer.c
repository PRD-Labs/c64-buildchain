/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: time and random numbers */
#library "libtimer.n" ti
#include "timer.h"

u8 tix = 0;             /* the four bytes of the generator */
u8 tia = 0;
u8 tib = 0;
u8 tic = 0;

u8 ispal() {
  return *(u8 *)0x2a6;
}
u32 jiffies() {
  u8 h;
  u8 m;
  u8 l;
#asm
tijif lda $a0
 sta {h}
 lda $a1
 sta {m}
 lda $a2
 sta {l}
 lda $a1 ;did it go on in between?
 cmp {m}
 bne tijif
#endasm
  return ((u32)h << 16) | (u16)(((u16)m << 8) | l);
}
void waitms(u16 ms) {
  u16 n;
  n = ispal() ? 934 : 972;             /* the rest is for the loop */
#asm
tiwm1 lda {ms}
 ora {ms}+1
 beq tiwm9
 lda {ms}
 bne tiwm2
 dec {ms}+1
tiwm2 dec {ms}
 ioin
 lda {n}
 sta $dc06
 lda {n}+1
 sta $dc07
 lda #$19 ;once
 sta $dc0f
tiwm3 lda $dc0f
 lsr
 bcs tiwm3
 ioout
 jmp tiwm1
tiwm9
#endasm
}

/* ---------------------------------------- clock */
u8 tibcd(u8 v) {
  return ((v / 10) << 4) | (v % 10);
}
u8 tibin(u8 v) {
  return (u8)((v >> 4) * 10) + (v & 15);
}
void tiset(u8 h, u8 m, u8 s) {
#asm
 ioin
 lda $dc0f ;the clock, not the alarm
 and #$7f
 sta $dc0f
 lda {h}
 sta $dc0b
; at 12 some chips turn am and pm around
 cmp $dc0b
 beq tise1
 eor #$80
 sta $dc0b
tise1 lda {m}
 sta $dc0a
 lda {s}
 sta $dc09
 lda #0
 sta $dc08 ;now it runs
 lda $dc08 ;and shows it
 ioout
#endasm
}
void clkset(u8 hour, u8 min, u8 sec) {
  u8 pm;
  pm = 0;
  if (hour >= 12) { hour -= 12; pm = 128; }
  if (hour == 0) hour = 12;
  tiset(tibcd(hour) | pm, tibcd(min), tibcd(sec));
}
void clkget(struct clock *t) {
  u8 h;
  u8 m;
  u8 s;
  u8 d;
#asm
 ioin
 lda $dc0b ;the others wait until the tenths are read
 sta {h}
 lda $dc0a
 sta {m}
 lda $dc09
 sta {s}
 lda $dc08
 sta {d}
 ioout
#endasm
  t->tenth = d & 15;
  t->sec = tibin(s & 127);
  t->min = tibin(m & 127);
  m = tibin(h & 31);
  if (m == 12) m = 0;
  t->hour = h & 128 ? m + 12 : m;
}
void tihz(u8 v) {
#asm
 ioin
 lda $dc0e
 and #$7f
 ora {v}
 sta $dc0e
 ioout
#endasm
}
void clkopen() {
  struct clock t;
  u8 i;
  u8 k;
  u16 a;
  /* 5 tenths. set for 60 they last 30 of the kernal's 1/60 s, or 36 with 50 */
  tihz(0);
  clkset(0, 0, 0);
  clkget(&t);
  k = t.tenth;
  a = 0;
  for (i = 0; i < 6; i++) {
    do clkget(&t); while (t.tenth == k);
    k = t.tenth;
    if (i == 0) a = (u16)jiffies();
  }
  a = (u16)((u16)jiffies() - a);
  tihz(a >= 33 ? 128 : 0);
  clkset(0, 0, 0);
}

/* ---------------------------------------- stopwatch */
void swstart() {
#asm
 ioin
 lda #0
 sta $dd0e
 sta $dd0f
 lda #255
 sta $dd04
 sta $dd05
 sta $dd06
 sta $dd07
 lda #$51 ;b counts when a is through
 sta $dd0f
 lda #$11
 sta $dd0e
 ioout
#endasm
}
u32 swread() {
  u16 l;
  u16 h;
#asm
 ioin
tisr1 lda $dd07
 sta {h}+1
 lda $dd06
 sta {h}
tisr2 ldx $dd05
 lda $dd04
 cpx $dd05
 bne tisr2
 sta {l}
 stx {l}+1
 lda $dd06 ;did a go through meanwhile?
 cmp {h}
 bne tisr1
 ioout
#endasm
  return ((u32)(0xffff - h) << 16) | (u16)(0xffff - l);
}

/* ---------------------------------------- random */
u8 rnd8() {
  u8 r;
#asm
 inc {tix}
 lda {tia}
 eor {tic}
 eor {tix}
 sta {tia}
 clc
 adc {tib}
 sta {tib}
 lsr
 clc
 adc {tic}
 eor {tia}
 sta {tic}
 sta {r}
#endasm
  return r;
}
u16 rnd16() {
  u8 h;
  h = rnd8();
  return ((u16)h << 8) | rnd8();
}
u16 rndto(u16 n) {
  return (u16)((rnd16() * n) >> 16);
}
void tirnd(u8 a, u8 b, u8 c) {
  u8 i;
  tix = 0;
  tia = a;
  tib = b;
  tic = c;
  for (i = 0; i < 16; i++) rnd8();
}
void rndseed(u16 seed) {
  tirnd((u8)seed, (u8)(seed >> 8), 0x5a);
}
void rndstart() {
  u8 a;
  u8 b;
  /* how long somebody took to come here, and two timers that never stop */
#asm
 ioin
 lda $dc04
 eor $d012
 sta {a}
 lda $dc05
 eor $a1
 sta {b}
 ioout
#endasm
  tirnd(a, b, *(u8 *)0xa2);
}
