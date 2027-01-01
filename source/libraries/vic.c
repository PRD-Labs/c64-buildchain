/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the vic in the last 16K */
#library "libvic.n" vi
#include "vic.h"

u8 gfxon = 0;
u8 gfxbits = 0;         /* 1 = bitmap, 2 = many colors */

/* the hidden memory is there when $01 is $34. interrupts can come then: they
   find these two in place of the rom's vectors */
void gfxvec() {
#asm
 lda #<gvnmi
 sta $fffa
 lda #>gvnmi
 sta $fffb
 lda #<gvirq
 sta $fffe
 lda #>gvirq
 sta $ffff
 jmp gvx
gvirq pha
 lda $01
 pha
 lda #$36
 sta $01
 lda #>gvback
 pha
 lda #<gvback
 pha
 lda #$24
 pha
 jmp ($fffe)
gvnmi pha
 lda $01
 pha
 lda #$36
 sta $01
 lda #>gvback
 pha
 lda #<gvback
 pha
 lda #$24
 pha
 jmp ($fffa)
gvback pla
 sta $01
 pla
 rti
gvx
#endasm
}
void gfxcopy(u16 to, void *from, u16 n) {
#asm
 lda {from}
 sta gfc1+1
 lda {from}+1
 sta gfc1+2
 lda {to}
 sta gfc2+1
 lda {to}+1
 sta gfc2+2
 lda #$34
 sta $01
 ldx #0
 ldy {n}
 beq gfc3
 inc {n}+1
gfc3 lda {n}+1
 beq gfc9
gfc1 lda $ffff,x
gfc2 sta $ffff,x
 inx
 bne gfc4
 inc gfc1+2
 inc gfc2+2
gfc4 dey
 bne gfc1
 dec {n}+1
 bne gfc1
gfc9 lda #$36
 sta $01
#endasm
}
void gfxread(void *to, u16 from, u16 n) {
  gfxcopy((u16)to, (void *)from, n);
}
void gfxfill(u16 to, u8 v, u16 n) {
#asm
 lda {to}
 sta gff2+1
 lda {to}+1
 sta gff2+2
 lda #$34
 sta $01
 ldx #0
 ldy {n}
 beq gff3
 inc {n}+1
gff3 lda {n}+1
 beq gff9
 lda {v}
gff2 sta $ffff,x
 inx
 bne gff4
 inc gff2+2
gff4 dey
 bne gff2
 dec {n}+1
 bne gff2
gff9 lda #$36
 sta $01
#endasm
}
void gfxrom(u8 lower) {
#asm
 ldy #$d0
 lda {lower}
 beq gfr1
 ldy #$d8
gfr1 sty gfr3+2
 lda #$d8
 sta gfr4+2
 ldx #0
 ldy #8
; the rom is there for reading only. what is written goes to the memory below
gfr2 php
 sei
 lda #$33
 sta $01
gfr3 lda $d000,x
gfr4 sta $d800,x
 inx
 bne gfr3
 lda #$36
 sta $01
 plp
 inc gfr3+2
 inc gfr4+2
 dey
 bne gfr2
#endasm
}
void gfxmode() {
  *(u8 *)0xd018 = gfxbits & 1 ? 0x28 : 0x26;
  *(u8 *)0xd011 = (*(u8 *)0xd011 & 0x1f) | (gfxbits & 1 ? 0x20 : 0);
  *(u8 *)0xd016 = (*(u8 *)0xd016 & 0x0f) | (gfxbits & 2 ? 0x10 : 0);
}
/* the screen from one page to another, and the kernal with it */
void gfxmove(u8 from, u8 to) {
#asm
 lda {from}
 sta gfm1+2
 lda {to}
 sta gfm2+2
 ldy #4
 ldx #0
gfm1 lda $ff00,x
gfm2 sta $ff00,x
 inx
 bne gfm1
 inc gfm1+2
 inc gfm2+2
 dey
 bne gfm1
 lda {to}
 sta $0288
 lda $d2 ;the line of the cursor
 and #3
 ora {to}
 sta $d2
#endasm
}
u8 gfxopen() {
  u8 r;
  if (gfxon) return 0;
#asm
 .ifdef allram
 .error "no graphics with allram"
 .endif
 lda #0
 sta {r}
 lda #>tatop
 cmp #$c8
 bcc gfo1
 inc {r}
gfo1
#endasm
  if (r) return 1;
  gfxon = 1;
  gfxvec();
  gfxrom(*(u8 *)0xd018 & 2);
  gfxmove(4, 0xc8);
  *(u8 *)0x291 = 0x80;                  /* no change of the characters by keys */
  *(u8 *)0xdd00 &= 0xfc;
  gfxbits = 0;
  gfxmode();
  return 0;
}
void gfxclose() {
  u8 clear;
  if (gfxon == 0) return;
  clear = gfxbits & 1;                  /* there are colors in place of text */
  gfxon = gfxbits = 0;
  *(u8 *)0xd015 = 0;
  gfxmove(0xc8, 4);
  *(u8 *)0xdd00 |= 3;
  *(u8 *)0xd018 = 0x15;
  *(u8 *)0xd011 = 0x1b;
  *(u8 *)0xd016 = 0xc8;
  *(u8 *)0x291 = 0;
  if (clear) {
#asm
 lda #147
 jsr chrout
#endasm
  }
}
