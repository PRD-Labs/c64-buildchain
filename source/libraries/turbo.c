/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: tape in the format of turbo tape 64.
   a pulse is a bit: 208 cycles = 0, 320 = 1. the highest bit comes first. a
   block: many bytes 2, then 9 to 1, a byte that says what it is, and the data.
   0 is a program, with all of it xored at the end. 1 and 2 are headers */
#library "libturbo.n" y
#include "turbo.h"

u8 tuth = 62;           /* from here on it is a 1. in 4 cycles */
u8 tubuf[193];

/* the next block. data = 0: a header, n bytes of it and the one before. 1: a
   program, n bytes and the sum. returns 1 if it is wrong */
u8 turead(u8 *to, u16 n, u8 data) {
  u8 r;
  r = 1;
#asm
 lda {to}
 sta tusp+1
 lda {to}+1
 sta tusp+2
 jsr tur
 jmp turx
; a bit to tuv, which is in a then
tubit jsr tppls
 cmp {tuth}
 rol tuv
 lda tuv
 rts
tubyr ldx #8
tuby1 jsr tubit
 dex
 bne tuby1
 rts
tur jsr tpsave
turs1 jsr tpstop
turs2 lda #0
 sta tuv
turs3 jsr tubit
 cmp #2
 bne turs3
; 8 times 2, and how long that is on the average
 lda #0
 sta tuslo
 sta tushi
 lda #8
 sta tusk
turs4 ldx #8
turs5 jsr tppls
 pha
 clc
 adc tuslo
 sta tuslo
 bcc turs6
 inc tushi
turs6 pla
 cmp {tuth}
 rol tuv
 dex
 bne turs5
 lda tuv
 cmp #2
 bne turs1
 dec tusk
 bne turs4
 lda tuslo ;/64
 asl
 rol tushi
 asl
 rol tushi
 lda tushi
 lsr
 lsr
 lsr
 sta tuslo
 lsr
 clc
 adc tuslo
 adc tushi
 sta {tuth} ;1 + 3/16 of it: between 0 and 1
turs7 jsr tubyr
 cmp #2
 beq turs7
 ldx #9
turs8 stx tusk
 cmp tusk
 bne turs1
 jsr tubyr
 ldx tusk
 dex
 bne turs8
; a is the kind of the block
 ldx {data}
 beq turh
 cmp #0
 bne turz ;a header: the program was not there
 beq turd
turh cmp #0
 bne turhe
 jmp turs1
turhe jsr tusto
turd lda #0
 sta tusum
turd1 lda {n}
 ora {n}+1
 beq turd3
 lda {n}
 bne turd2
 dec {n}+1
turd2 dec {n}
 jsr tpstop
 jsr tubyr
 jsr tusto
 jmp turd1
turd3 sta {r}
 lda {data}
 beq turz
 jsr tubyr
 cmp tusum
 beq turz
 inc {r}
turz clc
 rts
; to memory
tusto
 .ifdef allram
 ldx #$14
 stx $01
 .endif
tusp sta $ffff
 .ifdef allram
 ldx #$16
 stx $01
 .endif
 eor tusum
 sta tusum
 inc tusp+1
 bne tust1
 inc tusp+2
tust1 rts
tuv .byte 0
tuslo .byte 0
tushi .byte 0
tusk .byte 0
tusum .byte 0
turx
#endasm
  return r;
}
u8 tuhead() {
  u8 t;
  u8 i;
  do {
    turead(tubuf, 21, 0);
    if (tperr) return tperr;
    t = tubuf[0];
  } while (t != 1 && t != 2 && t != 0x61);
  /* there is a byte between the addresses and the name */
  for (i = 5; i < 21; i++) tubuf[i] = tubuf[(u8)(i + 1)];
  tphead(tubuf);
  tapeh.type = t == 1 ? 1 : t == 2 ? 3 : 4;
  return TAPEOK;
}
u8 tustart() {
  if (tapebutton() == 0) return 1;
  tuth = 62;
  tpopen();
  tpread();
  return 0;
}
u8 tunext() {
  u8 e;
  if (tustart()) return TAPEPLAY;
  e = tuhead();
  tpclose();
  return e;
}
u8 tuload(u8 *name, void *where, u16 max) {
  u8 e;
  u16 n;
  if (tustart()) return TAPEPLAY;
  while (1) {
    e = tuhead();
    if (e) break;
    if (tapeh.type == 4 || tpname(name) == 0) continue;
    n = tapeh.to - tapeh.from;
    if (max && n > max) { e = TAPEBIG; break; }
    if (where == 0) where = (void *)tapeh.from;
    e = turead(where, n, 1) ? TAPEBAD : TAPEOK;
    if (tperr) e = tperr;
    break;
  }
  tpclose();
  return e;
}

/* ---------------------------------------- writing */
/* kind, n bytes, and for kind 0 the sum. twos: how many bytes 2 come first */
void tuwrite(u8 kind, u8 *from, u16 n, u16 twos) {
#asm
 lda {from}
 sta tuwp+1
 lda {from}+1
 sta tuwp+2
 jsr tuw
 jmp tuwx
; two bits of tuwv, the highest first. there are 100 cycles until the next
; half of a pulse has to be set, and less than 50 of them are free
tuw2 jsr tuw1
tuw1 asl tuwv
 ldx #0
 bcs tuwo
 ldy #103
 jmp tppul
tuwo ldy #159
 jmp tppul
tuwb sta tuwv
 jsr tuw2
 jsr tuw2
 jsr tuw2
 jmp tuw2
tuw jsr tpsavw
tuwa lda #2
 jsr tuwb
 dec {twos}
 bne tuwa
 jsr tpstpw
 dec {twos}+1
 bpl tuwa
 lda #9
 sta tuwc
tuwd lda tuwc
 jsr tuwb
 dec tuwc
 bne tuwd
 lda #0
 sta tuws
 lda {kind}
 sta tuwv
 jsr tuw2
 jsr tuw2
 jsr tuw2
 lda tuwp+1 ;the first byte
 sta tuwq+1
 lda tuwp+2
 sta tuwq+2
 jsr tuw1
 .ifdef allram
 lda {tpio}
 and #$fd
 sta $01
 .endif
tuwq lda $ffff
 .ifdef allram
 ldx {tpio}
 stx $01
 .endif
 sta tuwn
 jsr tuw1
; a byte goes out while the next one is made ready. all in small pieces
tuwe lda tuwn
 sta tuwv
 jsr tuw2
 lda tuwn
 eor tuws
 sta tuws
 lda {n}
 bne tuwg
 dec {n}+1
tuwg dec {n}
 jsr tuw2
 inc tuwp+1
 bne tuwl
 inc tuwp+2
tuwl lda $dc01
 bpl tuwst
 lda $01
 and #$10
 bne tuwst
 jsr tuw2
 .ifdef allram
 lda {tpio}
 and #$fd
 sta $01
 .endif
tuwp lda $ffff
 .ifdef allram
 ldx {tpio}
 stx $01
 .endif
 sta tuwn
 jsr tuw2
 lda {n}
 ora {n}+1
 bne tuwe
 lda {kind}
 bne tuwh
 lda tuws
 jsr tuwb
; a few more, so that the last ones are complete
tuwh lda #40
 sta tuwc
 lda {kind}
 beq tuwk
 lda #2
tuwk sta tuwn
tuwj lda tuwn
 jsr tuwb
 dec tuwc
 bne tuwj
 clc
 rts
tuwst jmp tpabw
tuwv .byte 0
tuwn .byte 0
tuwc .byte 0
tuws .byte 0
tuwx
#endasm
}
u8 tusave(u8 *name, void *mem, u16 n, u16 addr) {
  u8 i;
  if (n == 0 || n > 0 - addr) return TAPEARG;
  if (tapebutton() == 0) return TAPEPLAY;
  tpmake(&tubuf[1], name, addr, addr + n);
  for (i = 1; i < 5; i++) tubuf[i] = tubuf[(u8)(i + 1)];
  tubuf[5] = 0;                 /* the name is a byte later here */
  tpopen();
  tpwrite();
  tuwrite(addr == 0x801 ? 1 : 2, &tubuf[1], 192, 1271);
  if (tperr == 0) tuwrite(0, mem, n, 503);
  tpclose();
  return tperr;
}
