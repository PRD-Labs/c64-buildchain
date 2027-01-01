/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the registers of a cartridge.
   lda and sta with the plain address only: with an index, or through a pointer,
   the 6502 can read the register once more than it should */
#library "libcart.n" 0
#include "cartio.h"

u8 ioread(u16 at) {
  u8 v;
#asm
 lda {at}
 sta crd1+1
 lda {at}+1
 and #1
 ora #$de
 sta crd1+2
 ioin
crd1 lda $de00
 sta {v}
 ioout
#endasm
  return v;
}
void iowrite(u16 at, u8 v) {
#asm
 lda {at}
 sta cwr1+1
 lda {at}+1
 and #1
 ora #$de
 sta cwr1+2
 ioin
 lda {v}
cwr1 sta $de00
 ioout
#endasm
}
u16 ioreadw(u16 at) {
  u8 l;
  l = ioread(at);
  return ((u16)ioread(at + 1) << 8) | l;
}
void iowritew(u16 at, u16 v) {
  iowrite(at, (u8)v);
  iowrite(at + 1, (u8)(v >> 8));
}
u16 ioreadwb(u16 at) {
  u8 h;
  h = ioread(at);
  return ((u16)h << 8) | ioread(at + 1);
}
void iowritewb(u16 at, u16 v) {
  iowrite(at, (u8)(v >> 8));
  iowrite(at + 1, (u8)v);
}
void iobits(u16 at, u8 mask, u8 v) {
  iowrite(at, (ioread(at) & ~mask) | (v & mask));
}
u8 iowait(u16 at, u8 mask, u8 v, u8 time) {
  u8 t;
  t = *(u8 *)0xa2;
  v &= mask;
  do {
    if ((ioread(at) & mask) == v) return 1;
  } while ((u8)(*(u8 *)0xa2 - t) < time);
  return 0;
}

/* ---------------------------------------- many */
void ioreadn(u16 at, u16 span, void *buf, u16 n) {
  u16 k;
#asm
 lda {at}+1
 and #1
 ora #$de
 sta {at}+1
 lda {buf}
 sta crn2+1
 sta crn6+1
 lda {buf}+1
 sta crn2+2
 sta crn6+2
 lda {span}
 cmp #1
 bne crn4
 lda {span}+1
 bne crn4
; one port: quick
 lda {at}
 sta crn1+1
 lda {at}+1
 sta crn1+2
 ldx #0
 ldy {n}
 beq crn3
 inc {n}+1
crn3 lda {n}+1
 beq crn9
crn0 ioin
crn1 lda $de00
 .ifdef allram
 pha
 ioout
 pla
 .endif
crn2 sta $ffff,x
 inx
 bne crna
 inc crn2+2
crna dey
 bne crn0
 dec {n}+1
 bne crn0
 beq crn9
; several in turn
crn4 lda {at}
 sta crn5+1
 lda {at}+1
 sta crn5+2
 lda #0
 sta {k}
 sta {k}+1
crn7 lda {n}
 ora {n}+1
 beq crn9
 lda {n}
 bne crnb
 dec {n}+1
crnb dec {n}
 ioin
crn5 ldx $de00
 ioout
crn6 stx $ffff
 inc crn6+1
 bne crnc
 inc crn6+2
crnc inc crn5+1
 bne crnd
 inc crn5+2
crnd inc {k}
 bne crne
 inc {k}+1
crne lda {k}
 cmp {span}
 bne crn7
 lda {k}+1
 cmp {span}+1
 bne crn7
 beq crn4
crn9
#endasm
}
void iowriten(u16 at, u16 span, void *buf, u16 n) {
  u16 k;
#asm
 lda {at}+1
 and #1
 ora #$de
 sta {at}+1
 lda {buf}
 sta cwn1+1
 sta cwn6+1
 lda {buf}+1
 sta cwn1+2
 sta cwn6+2
 lda {span}
 cmp #1
 bne cwn4
 lda {span}+1
 bne cwn4
 lda {at}
 sta cwn2+1
 lda {at}+1
 sta cwn2+2
 ldx #0
 ldy {n}
 beq cwn3
 inc {n}+1
cwn3 lda {n}+1
 beq cwn9
cwn0
cwn1 lda $ffff,x
 .ifdef allram
 pha
 ioin
 pla
 .endif
cwn2 sta $de00
 ioout
 inx
 bne cwna
 inc cwn1+2
cwna dey
 bne cwn0
 dec {n}+1
 bne cwn0
 beq cwn9
cwn4 lda {at}
 sta cwn5+1
 lda {at}+1
 sta cwn5+2
 lda #0
 sta {k}
 sta {k}+1
cwn7 lda {n}
 ora {n}+1
 beq cwn9
 lda {n}
 bne cwnb
 dec {n}+1
cwnb dec {n}
cwn6 ldx $ffff
 ioin
cwn5 stx $de00
 ioout
 inc cwn6+1
 bne cwnc
 inc cwn6+2
cwnc inc cwn5+1
 bne cwnd
 inc cwn5+2
cwnd inc {k}
 bne cwne
 inc {k}+1
cwne lda {k}
 cmp {span}
 bne cwn7
 lda {k}+1
 cmp {span}+1
 bne cwn7
 beq cwn4
cwn9
#endasm
}

/* ---------------------------------------- registers behind two others */
u8 ioreadx(u16 sel, u16 data, u8 number) {
  iowrite(sel, number);
  return ioread(data);
}
void iowritex(u16 sel, u16 data, u8 number, u8 v) {
  iowrite(sel, number);
  iowrite(data, v);
}

/* ---------------------------------------- anybody there? */
u8 iofound(u16 at) {
  u8 v;
  u8 i;
  v = ioread(at);
  i = 0;
  do {
    if (ioread(at) != v) return 0;
  } while (++i);
  return 1;
}
u8 iotest(u16 at, u8 mask) {
  u8 old;
  u8 v;
  u8 i;
  old = ioread(at);
  for (i = 0; i < 4; i++) {
    iowrite(at, old ^ mask);
    v = ioread(at);
    iowrite(at, old);
    if (((v ^ old) & mask) != mask) return 0;
    if (((ioread(at) ^ old) & mask) != 0) return 0;
  }
  return 1;
}
