/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the lines of the controller ports */
#library "libport.n" i
#include "ports.h"

#define PRA 0xdc00      /* cia 1: port 2, and the columns of the keyboard */
#define PRB 0xdc01      /* port 1, and the rows */
#define DDRA 0xdc02     /* 1 = output */
#define DDRB 0xdc03
#define ICR 0xdc0d
#define SIDX 0xd419
#define SIDY 0xd41a

u8 portown = 0;         /* 1 after portkeys(0) */

u8 portopen() {
  u8 p;
#asm
 php
 pla
 sta {p}
 sei
 ioin
#endasm
  return p;
}
void portclose(u8 state) {
#asm
 ioout
 lda {state}
 pha
 plp
#endasm
}

/* ---------------------------------------- the lines */
u8 portread(u8 port) {
  u8 s;
  u8 d;
  u8 v;
  s = portopen();
  d = *(u8 *)DDRA;
  /* no column of the keyboard selected: no key looks like a joystick */
  if (portown == 0) *(u8 *)DDRA = 0;
  v = port == 1 ? *(u8 *)PRB : *(u8 *)PRA;
  *(u8 *)DDRA = d;
  portclose(s);
  return v & 31;
}
void potread(u8 port, u8 *x, u8 *y) {
  u8 s;
  u8 d;
  u8 a;
  u8 n;
  s = portopen();
  d = *(u8 *)DDRA;
  a = *(u8 *)PRA;
  *(u8 *)DDRA = d | 0xc0;
  *(u8 *)PRA = (a & 0x3f) | (port == 1 ? 0x40 : 0x80);
  /* the sid measures all the time, in 512 cycles. the first measurement
     that is all ours is done after 1024. a round is 18 cycles or more */
  n = 70;
  while (n--) ;
  *x = *(u8 *)SIDX;
  *y = *(u8 *)SIDY;
  *(u8 *)PRA = a;
  *(u8 *)DDRA = d;
  portclose(s);
}
void portkeys(u8 on) {
  u8 s;
  s = portopen();
  if (on) {
    *(u8 *)DDRA = 255;
    *(u8 *)DDRB = 0;
    *(u8 *)PRB = 255;
    *(u8 *)PRA = 0x7f;
    *(u8 *)ICR = 0x81;
    portown = 0;
  }
  else {
    *(u8 *)ICR = 0x7f;
    *(u8 *)DDRA = 0xe0;         /* lines are inputs, columns 5 to 7 */
    *(u8 *)DDRB = 0;
    *(u8 *)PRA = 255;           /* are not selected */
    *(u8 *)PRB = 255;
    portown = 1;
  }
  portclose(s);
}
void portdir(u8 port, u8 out) {
  u8 s;
  u8 *p;
  s = portopen();
  p = port == 1 ? (u8 *)DDRB : (u8 *)DDRA;
  *p = (*p & 0xe0) | (out & 31);
  portclose(s);
}
void portwrite(u8 port, u8 bits) {
  u8 s;
  s = portopen();
  if (port == 1) *(u8 *)PRB = bits | 0xe0;
  else *(u8 *)PRA = bits | 0xe0;
  portclose(s);
}
