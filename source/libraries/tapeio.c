/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the recorder: motor, keys, pulses in and out */
#library "libtio.n" w
#include "tapeio.h"

struct tapehead tapeh;
u8 tperr = 0;
u8 tpsp = 0;            /* the stack, to get out from anywhere */
u8 tpio = 0;            /* $01 with the chips there. bit 3 is the line to the tape */
u8 tpp = 0;
u8 tpscr = 0;

u8 tapebutton() {
  return (*(u8 *)1 & 16) == 0;
}
/* interrupts and screen off, motor on. nothing else runs until tpclose */
void tpopen() {
  tperr = 0;
#asm
 php
 pla
 sta {tpp}
 sei
 lda #$16 ;motor on, line low
 sta {tpio}
 sta $01
 lda $d011
 and #$7f
 sta {tpscr}
 and #$6f
 sta $d011
 lda #$7f
 sta $dc00 ;the row of run/stop
 sta $dd0d
; until the screen is really off: a frame
 ldx #26
 ldy #0
tpow dey
 bne tpow
 dex
 bne tpow
#endasm
}
void tpclose() {
#asm
 lda {tpscr}
 sta $d011
 lda #0
 sta $dd0e
 sta $dd0f
 lda #1
 sta $c0 ;or the kernal starts the motor again
 lda #$36
 sta $01
 ioout
 lda {tpp}
 pha
 plp
#endasm
}
/* timers for reading, and the routines for it:
   tppls waits for the end of a pulse. a = its length, in 4 cycles. 255 = more
   than that. uses y. it does not return if run/stop is pressed: then what
   called tpsave returns, with the carry set. so does tpstop */
void tpread() {
#asm
 lda #3
 sta $dd04
 lda #0
 sta $dd05
 lda #255
 sta $dd06
 sta $dd07
 lda #$11
 sta $dd0e
 lda #$51
 sta $dd0f
 lda $dc0d
 jmp tprdx
tpsave tsx
 inx ;the return address of this jsr
 inx
 stx {tpsp}
 clc
 rts
tpstop lda $dc01 ;run/stop
 bpl tpabo
 lda $01 ;the key of the recorder
 and #$10
 bne tpabo
 rts
tpabo lda #2 ;TAPESTOP
 sta {tperr}
 ldx {tpsp}
 txs
 sec
 rts
tppls ldy #0
tppl1 lda $dc0d
 and #$10
 bne tppl2
 dey
 bne tppl1
 jsr tpstop
 ldy #0
 beq tppl1
tppl2 lda $dd06
 ldy $dd07
 iny
 bne tppl3
 ldy #$51
 sty $dd0f
 eor #255
 rts
tppl3 ldy #$51
 sty $dd0f
 lda #255
 rts
tprdx
#endasm
}
/* the same for writing. tppul: a pulse, x/y (high/low) = cycles of each half,
   minus 1. they are set before the half before is over, so nothing gets longer
   by what the program does in between */
void tpwrite() {
#asm
 lda #255
 sta $dd04
 lda #0
 sta $dd05
 lda #$11
 sta $dd0e
 lda $dd0d
 jmp tpwrx
tpsavw tsx
 inx
 inx
 stx {tpsp}
 clc
 rts
tpstpw lda $dc01
 bpl tpabw
 lda $01
 and #$10
 bne tpabw
 rts
tpabw lda #2
 sta {tperr}
 ldx {tpsp}
 txs
 sec
 rts
tppul jsr tphlf
tphlf sty $dd04
 stx $dd05
tphl1 lda $dd0d
 lsr
 bcc tphl1
 lda {tpio}
 eor #8
 sta {tpio}
 sta $01
 rts
tpwrx
#endasm
}

/* ---------------------------------------- headers */
/* is tapeh the one? as with the kernal the beginning is enough */
u8 tpname(u8 *want) {
  u8 i;
  i = 0;
  while (want[i] && i < 16) {
    if (want[i] != tapeh.name[i]) return 0;
    i++;
  }
  return 1;
}
/* type, from, to in b, and 16 for the name from b + 5 */
void tphead(u8 *b) {
  u8 i;
  tapeh.type = b[0];
  tapeh.from = ((u16)b[2] << 8) | b[1];
  tapeh.to = ((u16)b[4] << 8) | b[3];
  for (i = 0; i < 16; i++) tapeh.name[i] = b[(u8)(i + 5)];
  i = 16;
  while (i && tapeh.name[(u8)(i - 1)] == ' ') i--;
  tapeh.name[i] = 0;
}
/* the other way, without the type: 192 bytes */
void tpmake(u8 *b, u8 *name, u16 from, u16 to) {
  u8 i;
  for (i = 5; i < 192; i++) b[i] = ' ';
  b[1] = (u8)from;
  b[2] = (u8)(from >> 8);
  b[3] = (u8)to;
  b[4] = (u8)(to >> 8);
  for (i = 0; i < 16 && name[i]; i++) b[(u8)(i + 5)] = name[i];
}
