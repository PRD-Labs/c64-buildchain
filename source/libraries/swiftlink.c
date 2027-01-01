/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: serial line at a swiftlink */
#library "libsl.n" s
#include "swiftlink.h"

/* registers */
#define DATA 0
#define STATUS 1        /* 8 = received, 16 = can send, 64 = no carrier */
#define COMMAND 2
#define CONTROL 3
/* commands: dtr, rts, interrupt when something was received */
#define GO 9
#define HOLD 1          /* rts off */
#define SILENT 3        /* and no interrupts */
#define HANGUP 2        /* and no dtr */

u16 serbase = 0xde00;
u8 slbuf[256];
u8 slhead = 0;
u8 sltail = 0;
u8 slhold = 0;          /* the buffer is nearly full, the other side waits */
u8 slbusy = 0;          /* a character is being sent */
u8 slerr = 0;
u16 slold = 0;          /* who had the nmi before */

u8 slread(u8 r) {
  u8 v;
#asm
 ioin
#endasm
  v = *(u8 *)(serbase + r);
#asm
 ioout
#endasm
  return v;
}
void slwrite(u8 r, u8 v) {
#asm
 ioin
#endasm
  *(u8 *)(serbase + r) = v;
#asm
 ioout
#endasm
}
/* puts the address of the cartridge in the nmi routine, and that in the vector */
void slnmi() {
#asm
 lda {serbase}+1
 sta slm1+2
 sta slm2+2
 sta slm3+2
 lda {serbase}
 sta slm2+1
 tay
 iny
 sty slm1+1
 iny
 sty slm3+1
 lda nminv+1 ;open already, only the speed is new?
 cmp #>slirq
 bne slvec
 lda nminv
 cmp #<slirq
 beq slsk2
slvec lda nminv
 sta {slold}
 lda nminv+1
 sta {slold}+1
 sta slj+2
 lda {slold}
 sta slj+1
 lda #<slirq
 sta nminv
 lda #>slirq
 sta nminv+1
slsk2 jmp slskip
; a character is there, or it was not us
slirq pha
 txa
 pha
 tya
 pha
slm1 lda $de01
 tax
 and #7
 beq slok
 ora {slerr}
 sta {slerr}
slok txa
 and #8
 beq slnot
slm2 lda $de00
 ldy {slhead}
 sta {slbuf},y
 iny
 cpy {sltail}
 beq slfull
 sty {slhead}
 tya
 sec
 sbc {sltail}
 cmp #160
 bcc slend
 lda {slbusy}
 bne slend
 lda {slhold}
 bne slend
 inc {slhold}
 lda #1
slm3 sta $de02
slend pla
 tay
 pla
 tax
 pla
 rti
slfull lda #4
 ora {slerr}
 sta {slerr}
 bne slend
slnot pla
 tay
 pla
 tax
 pla
slj jmp $ffff ;to the one before us
slskip
#endasm
}
u8 seropen(u16 baud) {
  static u16 rates[] = {300, 600, 1200, 2400, 4800, 9600, 19200, 38400};
  static u8 codes[] = {5, 6, 7, 8, 10, 12, 14, 15};
  u8 i;
  i = 0;
  while (rates[i] != baud) if (++i == 8) return 1;
  slwrite(STATUS, 0);           /* a reset */
  /* is it there? it says what it was told */
  slwrite(CONTROL, 0x1a);
  if (slread(CONTROL) != 0x1a) return 2;
  slwrite(CONTROL, 0x10 | codes[i]);
  if (slread(CONTROL) != (0x10 | codes[i])) return 2;
  slhead = sltail = slhold = slerr = slbusy = 0;
  slread(DATA);
  slnmi();
  slwrite(COMMAND, GO);
  return 0;
}
void serclose() {
  slwrite(COMMAND, SILENT);     /* dtr stays: it does not hang up */
  slread(STATUS);
#asm
 lda {slold}
 sta nminv
 lda {slold}+1
 sta nminv+1
#endasm
}
u8 sercount() {
  return slhead - sltail;
}
/* if the other side waits: is there room again? */
void slroom() {
  if (slhold) {
    if (sercount() < 64) {
      slwrite(COMMAND, GO);     /* in this order, as an nmi may come between */
      slhold = 0;
    }
  }
}
s16 serget() {
  u8 c;
  if (slhead == sltail) {
    /* the restore key can swallow our interrupt. then it waits here */
    if ((slread(STATUS) & 8) == 0) return -1;
    if (slhead == sltail) return slread(DATA);
  }
  c = slbuf[sltail];
  sltail++;
  slroom();
  return c;
}
/* copies what is there, n at most. quicker than one at a time */
u8 serread(void *buf, u8 n) {
  if (n > sercount()) n = sercount();
  if (n == 0) return 0;
#asm
 lda {buf}
 sta slrs+1
 lda {buf}+1
 sta slrs+2
 ldx #0
 ldy {sltail}
slrl lda {slbuf},y
slrs sta $ffff,x
 iny
 inx
 cpx {n}
 bne slrl
 sty {sltail}
#endasm
  slroom();
  return n;
}
u8 serput(u8 c) {
  u16 t;
  u8 r;
  /* the chip can not send while it holds the other side. so let go for a
     moment, but not if there is no room for what may come then. the nmi
     routine leaves the line alone as long as slbusy is set */
  if (sercount() > 230) return 1;
  slbusy = 1;
  if (slhold) { slwrite(COMMAND, GO); slhold = 0; }
  r = 0;
  if ((slread(STATUS) & 16) == 0) {
    t = serticks();
    while ((slread(STATUS) & 16) == 0) if (serticks() - t > 90) { r = 1; break; }
  }
  if (r == 0) slwrite(DATA, c);
  slbusy = 0;
  return r;
}
void serpause(u8 on) {
  if (on) {
    slwrite(COMMAND, HOLD);
    slhold = 1;
    serwait(3);                 /* what is on its way */
    slwrite(COMMAND, SILENT);
  }
  else {
    slwrite(COMMAND, HOLD);
    if (sercount() < 160) { slwrite(COMMAND, GO); slhold = 0; }
  }
}
u8 sercarrier() {
  return (slread(STATUS) & 64) == 0;
}
void serdtr(u8 on) {
  slwrite(COMMAND, on ? GO : HANGUP);
  slhold = 0;
}
u8 sererror() {
  u8 s;
  s = slerr;
  slerr = 0;
  return (s & 4 ? SERLOST : 0) + (s & 3 ? SERBAD : 0);
}
