/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: interrupts at lines of the screen */
#library "libirq.n" ir
#include "irq.h"

#define MAX 16
#define CALL 255

/* sorted by line. on the same line registers come first, then functions */
u8 irlo[MAX];
u8 irhi[MAX];
u8 irreg[MAX];          /* or CALL */
u8 irval[MAX];          /* the value, or where the function is */
u8 irfhi[MAX];
u8 irwait[MAX];         /* 1 = to be called */
u8 irn = 0;
u8 irpos = 0;           /* the next one */
u8 irbusy = 0;
u8 irany = 0;           /* 1 if there is any irwait */
u8 iron = 0;
u16 irold;
u8 irzp[38];            /* the zero page of the main program */

/* hooks us in, and sets the first line */
void irstart() {
#asm
 php
 sei
 ioin
 lda #0
 sta {irpos}
 lda {iron}
 bne irs1
 inc {iron}
 lda $0314
 sta {irold}
 lda $0315
 sta {irold}+1
 lda #<irent
 sta $0314
 lda #>irent
 sta $0315
irs1 ldx #0
 jsr irset
 lda #1
 sta $d019
 sta $d01a
 ioout
 plp
 jmp irx
; waits for the line of number x
irset lda {irlo},x
 sta $d012
 lda $d011
 and #$7f
 ldy {irhi},x
 beq irse1
 ora #$80
irse1 sta $d011
 rts
; the kernal has saved the registers. its own interrupt goes on, but can be
; interrupted itself: it would keep us waiting too long
irent lda $d019
 and #1
 bne irours
 lda $dc0d
 cli
 jmp ({irold})
irours sta $d019
 ldx {irpos}
irdo cpx {irn}
 bcs irwrap
 ldy {irreg},x
 iny
 beq irfun
 dey
 lda {irval},x
 sta $d000,y
 jmp irnext
irfun lda #1
 sta {irwait},x
 sta {irany}
irnext inx
 cpx {irn}
 bcs irwrap
; the next one. did its line begin already?
 lda $d011
 asl
 lda #0
 rol
 cmp {irhi},x
 bcc irlate9
 bne irdo
 lda $d012
 cmp {irlo},x
 bcs irdo
irlate9 stx {irpos}
 jsr irset
; it can have come just now
 lda $d011
 asl
 lda #0
 rol
 cmp {irhi},x
 bne ircalls
 lda $d012
 cmp {irlo},x
 bcc ircalls
 lda #1
 sta $d019
 bne irdo
irwrap ldx #0
 stx {irpos}
 jsr irset
; functions, with interrupts on. if one is running, it will see to it
ircalls lda {irbusy}
 beq irca0
 jmp irend
irca0 inc {irbusy}
irca1 sei
 lda {irany}
 bne irca4
 sta {irbusy}
 jmp irend
irca4 lda #0
 sta {irany}
 cli ;others need not wait for all this
 ldx #0
irca2 cpx {irn}
 bcs irca1
 lda {irwait},x
 bne irca3
 inx
 bne irca2
irca3 lda #0
 sta {irwait},x
 inc {irany} ;look again afterwards
 lda {irval},x
 sta irjmp+1
 lda {irfhi},x
 sta irjmp+2
 ldx #3
irz1 lda $22,x
 sta {irzp},x
 dex
 bpl irz1
 ldx #3
irz1b lda $fb,x
 sta {irzp}+4,x
 dex
 bpl irz1b
 ldx #7
irz2 lda $45,x
 sta {irzp}+8,x
 dex
 bpl irz2
 ldx #15
irz3 lda $57,x
 sta {irzp}+16,x
 dex
 bpl irz3
 ldx #5
irz4 lda $69,x
 sta {irzp}+32,x
 dex
 bpl irz4
 lda #<sbase ;the last quarter of the stack for variables
 sta sptr
 lda #>sbase+$300
 sta sptr+1
 ioout
irjmp jsr $ffff
 ioin
 ldx #3
irz5 lda {irzp},x
 sta $22,x
 dex
 bpl irz5
 ldx #3
irz5b lda {irzp}+4,x
 sta $fb,x
 dex
 bpl irz5b
 ldx #7
irz6 lda {irzp}+8,x
 sta $45,x
 dex
 bpl irz6
 ldx #15
irz7 lda {irzp}+16,x
 sta $57,x
 dex
 bpl irz7
 ldx #5
irz8 lda {irzp}+32,x
 sta $69,x
 dex
 bpl irz8
 jmp irca1
irend pla ;as the kernal does it
 tay
 pla
 tax
 pla
 rti
irx
#endasm
}
u8 irput(u16 line, u8 reg, u8 v, u8 h) {
  u8 i;
  u8 k;
  u16 l;
  if (irn == MAX) return 1;
#asm
 php
 sei
#endasm
  i = 0;
  while (i < irn) {
    l = ((u16)irhi[i] << 8) | irlo[i];
    if (l > line || (l == line && irreg[i] == CALL && reg != CALL)) break;
    i++;
  }
  for (k = irn; k > i; k--) {
    irlo[k] = irlo[(u8)(k - 1)];
    irhi[k] = irhi[(u8)(k - 1)];
    irreg[k] = irreg[(u8)(k - 1)];
    irval[k] = irval[(u8)(k - 1)];
    irfhi[k] = irfhi[(u8)(k - 1)];
    irwait[k] = irwait[(u8)(k - 1)];
  }
  irlo[i] = (u8)line;
  irhi[i] = (u8)(line >> 8);
  irreg[i] = reg;
  irval[i] = v;
  irfhi[i] = h;
  irwait[i] = 0;
  irn++;
  irstart();
#asm
 plp
#endasm
  return 0;
}
u8 irqline(u16 line, void *f) {
  return irput(line, CALL, (u8)(u16)f, (u8)((u16)f >> 8));
}
u8 irqframe(void *f) {
  return irqline(251, f);
}
u8 irqsplit(u16 line, u8 reg, u8 v) {
  return irput(line, reg & 63, v, 0);
}
void irqclear() {
#asm
 php
 sei
 ioin
 lda #0
 sta $d01a
 lda #1
 sta $d019
 lda #0
 sta {irn}
 ioout
 plp
#endasm
}
void irqstop() {
  irqclear();
#asm
 lda {iron}
 beq irst1
 php
 sei
 lda {irold}
 sta $0314
 lda {irold}+1
 sta $0315
 lda #0
 sta {iron}
 plp
irst1
#endasm
}
void irqwait() {
#asm
 ioin
irw1 lda $d011 ;if we are below the picture now, until the next one
 bmi irw1
 lda $d012
 cmp #251
 bcs irw1
; an interrupt can take us past the end of the picture: then the lines begin
; again before we have seen it
 lda #0
irw2 sta irwl
 lda $d011
 bmi irw3
 lda $d012
 cmp #251
 bcs irw3
 cmp irwl
 bcs irw2
 bcc irw3
irwl .byte 0
irw3
 ioout
#endasm
}
