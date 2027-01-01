/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: serial line at the user port */
#library "libup.n" q
#include "userport.h"

/* the kernal has routines for this, but they lose characters at 1200 baud when
   one follows the other, and when both sides send. here the timers of cia 2
   count the bits, and an nmi routine only has to be there in time:
   a falling edge of the line (a start bit) starts timer b. it runs out in the
   middle of the first bit, and from then on once per bit. timer a does the
   same for sending. */

#define LINES 0xdd01    /* 1 rts, 2 dtr out, 4 carrier in */
#asm
; the kernal has these for its rs-232, so they are
; free now
upbits = $a8 ;bits to come. 0 = wait for a start bit
upago = $a7
upflg = $a9
upchr = $aa
upnew = $ab ;1 = no look at timer b so far
upobit = $b4 ;bits to go
uplvl = $b5 ;the next bit for the line, 0 or 4
upochr = $b6
upbitz = $f7 ;as upbit and upfirst, but quicker
upfstz = $f9
#endasm

u8 upin[256];
u8 upout[256];
u8 uphead = 0;          /* of upin */
u8 uptail = 0;
u8 upohead = 0;         /* of upout */
u8 upotail = 0;
u8 upsends = 0;         /* timer a runs */
u8 uperr = 0;
u16 upbit = 0;          /* cycles of a bit */
u16 upfirst = 0;        /* to the middle of the first one */
u16 upold = 0;          /* who had the nmi before */

u8 uplines(u8 keep, u8 set) {
  u8 v;
#asm
 ioin
#endasm
  v = *(u8 *)LINES;
  if (keep != 255 || set) *(u8 *)LINES = (v & keep) | set;
#asm
 ioout
#endasm
  return v;
}
void upnmi() {
#asm
 lda nminv+1 ;open already, only the speed is new?
 cmp #>upirq
 bne upvec
 lda nminv
 cmp #<upirq
 beq upsk2
upvec lda nminv
 sta {upold}
 lda nminv+1
 sta {upold}+1
 lda #<upirq
 sta nminv
 lda #>upirq
 sta nminv+1
upsk2 jmp upskip
; both timers can want something in the same 410
; cycles, so this has to be short. while the mask
; is off no other nmi comes, and all that has to be
; on time is done there. no flag at all is the
; restore key: the kernal would switch our
; interrupts off, so it does not get it
upirq pha
 txa
 pha
 tya
 pha
 lda upbits
 bne uprun
 lda $dd01
 lsr
 bcs uprun
 jsr upgo ;a start bit
uprun lda #$7f
 sta $dd0d
 lda $dd0d
 ldx $dd01 ;now it is time for the bit
 sta upflg
 lsr
 bcc upnosn
; time for the next bit to go. it was made ready
; the last time
 lda $dd00
 and #$fb
 ora uplvl
 sta $dd00
; the first cias lose the flag of timer b if it runs
; out just as $dd0d is read. so if we receive, look
; if it did a moment ago. the time to the first bit is
; longer: the first look can be wrong there
 lda upbits
 beq upnobu
 cmp #9
 bne upchk
 lsr upnew
 bcs upnobu
upchk lda upflg
 and #2
 bne upnobu
upch2 ldy $dd07
 lda $dd06
 cpy $dd07 ;it counts on between the two
 bne upch2
 eor #$ff
 sec
 adc upbitz
 sta upago
 tya
 eor #$ff
 adc upbitz+1
 bne upnobu
 lda upago
 cmp #170
 bcs upnobu
 ldx $dd01
 lda $dd0d
 lda upflg
 ora #2
 sta upflg
; make the one after it ready
upnobu lda upobit
 beq upnext
 dec upobit
 lda #0
 sec ;ones follow: the stop bit
 ror upochr
 bcc upset
 lda #4
upset sta uplvl
upnosn lda upflg
 and #$10
 beq upnofl
 lda upbits
 bne upnofl
 jsr upgo ;it came after we looked at the line
upnofl lda upflg
 and #2
 beq upmask
 dec upbits
 beq upstp
 txa
 lsr
 ror upchr
; the mask on again. the edges of the line count
; only while we wait for a start bit
upmask lda upbits
 cmp #1
 lda #$93
 bcc upmas2
 lda #$83
upmas2 sta $dd0d
upend pla
 tay
 pla
 tax
 pla
 rti
; the next character starts with a 0
upnext ldy {upotail}
 cpy {upohead}
 beq upidle
 lda {upout},y
 sta upochr
 inc {upotail}
 lda #9
 sta upobit
 lda #0
 beq upset
upidle lda #0
 sta $dd0e
 sta {upsends}
 lda #4
 bne upset
; starts timer b, which has its first time already
upgo lda #$11
 sta $dd0f
 lda #1
 sta upnew
 lda #9
 sta upbits
 lda upbitz
 sta $dd06 ;for all rounds but the first
 lda upbitz+1
 sta $dd07
 rts
; the stop bit: the character is complete. the timer
; gets its time for the next start bit at once
upstp lda #0
 sta $dd0f
 lda upfstz
 sta $dd06
 lda upfstz+1
 sta $dd07
; we can be so late that the next start bit is
; there, and its flag read already
 lda $dd01
 lsr
 bcs upnoea
 jsr upgo
 lda #$83
 bne upsma
upnoea lda #$93
upsma sta $dd0d
 txa
 lsr
 bcs upgood
 lda #2
 ora {uperr}
 sta {uperr}
upgood ldy {uphead}
 lda upchr
 sta {upin},y
 iny
 cpy {uptail}
 beq uplost
 sty {uphead}
 jmp upend
uplost lda #1
 ora {uperr}
 sta {uperr}
 jmp upend
upskip
#endasm
}
u8 seropen(u16 baud) {
  static u16 rates[] = {300, 600, 1200, 2400};
  static u16 pal[] = {3284, 1642, 821, 410};
  static u16 ntsc[] = {3409, 1705, 852, 426};
  u8 i;
  u8 late;
  i = 0;
  while (rates[i] != baud) if (++i == 4) return 1;
  upbit = *(u8 *)0x2a6 ? pal[i] : ntsc[i];
  /* the time that goes by until the timer runs, and until the line is read */
  late = 165;
#asm
 .ifdef allram
 lda #170
 sta {late}
 .endif
#endasm
  upfirst = upbit + (upbit >> 1) - late;
  uphead = uptail = upohead = upotail = upsends = uperr = 0;
#asm
 lda #0
 sta upbits
 sta upobit
 lda {upbit}
 sta upbitz
 lda {upbit}+1
 sta upbitz+1
 lda {upfirst}
 sta upfstz
 lda {upfirst}+1
 sta upfstz+1
 lda #4
 sta uplvl
 ioin
 lda #$7f
 sta $dd0d
 lda $dd0d
 lda #0
 sta $dd0e
 sta $dd0f
 lda #6
 sta $dd03
 sta $dd01
 lda $dd00
 ora #4
 sta $dd00
 lda $dd02
 ora #4
 sta $dd02
 lda {upbit}
 sta $dd04
 lda {upbit}+1
 sta $dd05
 lda {upfirst}
 sta $dd06
 lda {upfirst}+1
 sta $dd07
 ioout
#endasm
  upnmi();
#asm
 ioin
 lda #$93
 sta $dd0d
 ioout
#endasm
  return 0;
}
void upstop() {
  while (upsends) ;             /* all that is to go goes first */
#asm
 ioin
 lda #$7f
 sta $dd0d
 lda $dd0d
 lda #0
 sta $dd0f
 sta upbits
 lda {upfirst}
 sta $dd06
 lda {upfirst}+1
 sta $dd07
 ioout
#endasm
}
void serclose() {
  upstop();
#asm
 lda {upold}
 sta nminv
 lda {upold}+1
 sta nminv+1
#endasm
}
u8 sercount() {
  return uphead - uptail;
}
s16 serget() {
  u8 c;
  if (uphead == uptail) return -1;
  c = upin[uptail];
  uptail++;
  return c;
}
/* copies what is there, n at most. quicker than one at a time */
u8 serread(void *buf, u8 n) {
  if (n > sercount()) n = sercount();
  if (n == 0) return 0;
#asm
 lda {buf}
 sta uprs+1
 lda {buf}+1
 sta uprs+2
 ldx #0
 ldy {uptail}
uprl lda {upin},y
uprs sta $ffff,x
 iny
 inx
 cpx {n}
 bne uprl
 sty {uptail}
#endasm
  return n;
}
u8 serput(u8 c) {
  u8 n;
  n = upohead + 1;
  while (n == upotail) ;        /* full */
  upout[upohead] = c;
  upohead = n;
  if (upsends == 0) {
    upsends = 1;
#asm
 ioin
 lda #$11
 sta $dd0e
 ioout
#endasm
  }
  return 0;
}
void serpause(u8 on) {
  if (on) {
    uplines(0xfd, 0);
    serwait(3);                 /* what is on its way */
    upstop();
  }
  else {
#asm
 ioin
 lda $dd0d
 lda #$93
 sta $dd0d
 ioout
#endasm
    uplines(255, 2);
  }
}
u8 sercarrier() {
  return (uplines(255, 0) & 16) == 0;
}
void serdtr(u8 on) {
  if (on) uplines(255, 4);
  else uplines(0xfb, 0);
}
u8 sererror() {
  u8 e;
  e = uperr;
  uperr = 0;
  return e;
}
