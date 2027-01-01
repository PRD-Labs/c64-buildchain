/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: tapes that start by themselves.
   the first file is one for the kernal's LOAD, and only 2 bytes long: it
   changes the vector at $0302, where basic goes when it is ready. that points
   to $0351, into the buffer that still has the header of the file. behind the
   name there are 171 bytes free: the loader */
#library "libtboot.n" z
#include "tapeboot.h"

#define ROOM 171

u8 tbbuf[192];

/* the loader to p, for this program. returns its length */
u8 tbmake(u8 *p, u16 from, u16 to, u16 start) {
  u8 n;
#asm
 lda {from}
 sta tbfr+1
 lda {from}+1
 sta tbfr+5
 lda {to}
 sta tbto+1
 lda {to}+1
 sta tbto+5
 lda {start}
 ora {start}+1
 beq tbm1
 lda #$4c ;jmp start instead of run
 sta tbgo
 lda {start}
 sta tbgo+1
 lda {start}+1
 sta tbgo+2
 jmp tbm2
tbm1 lda #$a5 ;as it was. there could have been another one before
 sta tbgo
 lda #$fb
 sta tbgo+1
 lda #$85
 sta tbgo+2
tbm2 lda #tbend-tb0
 sta {n}
 lda {p}
 sta tbmp+1
 lda {p}+1
 sta tbmp+2
 ldx #0
tbm3 lda tb0,x
tbmp sta $ffff,x
 inx
 cpx #tbend-tb0
 bne tbm3
 jmp tbmx
; ---- runs at $0351, on a c64 without us
tb0 sei
 ldy #0
 sty $dd05
 sty $d011 ;screen off
 lda #250 ;a pulse longer than 263 is a 1
 sta $dd04
tbfr lda #0
 sta $fb
 lda #0
 sta $fc
 lda $01
 and #$df ;motor on
 sta $01
tb1 jsr tbbit-tb0+$0351
 cmp #2
 bne tb1
tb2 jsr tbbyt-tb0+$0351
 cmp #2
 beq tb2
 ldx #9
tb3 stx $fd
 cmp $fd
 bne tb1
 jsr tbbyt-tb0+$0351
 dex
 bne tb3
 tay ;0 = the program
 bne tb1
 stx $fd
tb4 jsr tbbyt-tb0+$0351
 sta ($fb),y
 eor $fd
 sta $fd
 inc $fb
 bne tb5
 inc $fc
tb5 lda $fb
tbto cmp #0
 lda $fc
 sbc #0
 bcc tb4
 jsr tbbyt-tb0+$0351
 eor $fd
 tax
 lda $01
 ora #$20 ;motor off
 sta $01
 sta $c0
 lda #$1b
 sta $d011
 lda #$83 ;the vector as it was
 sta $0302
 lda #$a4
 sta $0303
 cli
 txa
 bne tb6
tbgo lda $fb
 sta $2d ;the end of the basic program
 lda $fc
 sta $2e
 jsr $a659
 jmp $a7ae
tb6 ldx #29 ;?load error
 jmp $a437
tbbyt ldy #8
tb7 jsr tbbit-tb0+$0351
 dey
 bne tb7
 rts
tbbit lda #$10
tb8 bit $dc0d
 beq tb8
 lda $dd0d
 lsr ;1 = the timer ran out
 lda #$19
 sta $dd0e
 rol $fe
 lda $fe
 rts
tbend
tbmx
#endasm
  return n;
}
u8 tapeboot(u8 *name, void *mem, u16 n, u16 addr, u16 start) {
  u8 e;
  static u8 vec[2] = {0x51, 3};
  if (n == 0 || addr < 0x400 || addr >= 0xd000) return TAPEARG;
  if (n > 0xd000 - addr) return TAPEARG;
  tpmake(tbbuf, name, 0x302, 0x304);
  tbbuf[0] = 3;
  if (tbmake(&tbbuf[21], addr, addr + n, start) > ROOM) return TAPEARG;
  e = tapewrite(tbbuf, vec, 2);
  if (e) return e;
  return tusave(name, mem, n, addr);
}
