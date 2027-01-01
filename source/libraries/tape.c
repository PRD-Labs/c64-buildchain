/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: tape in the format of the kernal.
   all of it is made of three pulses, short, medium and long. a bit is two of
   them: 0 = short medium, 1 = medium short. a byte: long medium, 8 bits from the
   lowest one, and a bit that makes the number of ones odd. a block: a leader
   of short ones, the bytes 9 to 1 (+ 128 the first time), the data, all of it
   xored, long short, and everything but the leader once more */
#library "libtape.n" x
#include "tape.h"

#define BADS 32

u8 trs1 = 114;          /* from here on it is a medium pulse, */
u8 trs2 = 152;          /* and a long one */
u8 trmark = 0;          /* the long medium of the next byte was there already */
u8 trend = 0;           /* the end mark was there */
u8 trbad = 0;           /* this byte is wrong */
u8 trlast = 0;          /* the copy read last */
u8 trnew = 0;
u8 trsum = 0;
u8 trcnt = 0;           /* bytes that are wrong, and where */
u16 trlist[BADS];
u8 trbuf[192];

/* the routines trcls trbyt trsy */
void trsub() {
#asm
 jmp trsux
; a pulse: x = 0 short, 1 medium, 2 long
trcls jsr tppls
 ldx #0
 cmp {trs1}
 bcc trcl9
 inx
 cmp {trs2}
 bcc trcl9
 inx
trcl9 rts
; a byte to trb. {trbad}: 0 if it is right
trbyt jsr tpstop
 lda #0
 sta {trbad}
 sta {trend}
 lda {trmark}
 bne trby3
trby1 jsr trcls ;look for a long one
 cpx #2
 bne trby1
trby2 jsr trcls ;and what follows
 dex
 bmi trby8 ;short: the end
 bne trby2 ;long again
trby3 lda #0
 sta {trmark}
 sta trpar
 lda #9
 sta trn
trby4 jsr trcls
 cpx #2
 beq trby7
 stx trone
 jsr trcls
 cpx #2
 beq trby7
 cpx trone
 bne trby5
 inc {trbad} ;two the same
trby5 dec trn
 beq trby6
 lda trone
 eor trpar
 sta trpar
 lsr trone
 ror trb
 jmp trby4
trby6 lda trone ;an odd number of ones?
 eor trpar
 bne trby9
 inc {trbad}
trby9 rts
; a long one in the middle of a byte: the next byte
trby7 inc {trbad}
 jsr trcls
 dex
 bmi trby8
 bne trby9
 inc {trmark}
 rts
trby8 lda #1
 sta {trend}
 sta {trbad}
 rts
trb .byte 0
trpar .byte 0
trn .byte 0
trone .byte 0
; to the next block, after its bytes 9 to 1. {trnew} = 1: look for a leader and
; measure it. {trlast} is the copy then, 1 or 2
trsy lda #0
 sta {trmark}
 sta trsk
 lda {trnew}
 bne trsya
 jmp trsyh
; 64 pulses that are all alike
trsya lda #0
 sta trslo
 sta trshi
 lda #64
 sta trsk
 jsr tpstop
 jsr tppls
 cmp #70
 bcc trsya
 cmp #126
 bcs trsya
 sta trsf
trsyb jsr tppls
 tax
 sec
 sbc trsf
 clc
 adc #14
 cmp #29
 bcs trsya
 txa
 clc
 adc trslo
 sta trslo
 bcc trsyc
 inc trshi
trsyc dec trsk
 bne trsyb
 lda trslo ;the average, /64
 asl
 rol trshi
 asl
 rol trshi
 lda trshi
 lsr
 lsr
 lsr
 lsr
 sta trsf ;1/16 of it
 lda trshi
 lsr
 sta trsk ;1/2
 lsr
 lsr ;1/8
 clc
 adc trsf
 adc trshi
 adc #3
 sta {trs1} ;1 + 3/16, and what the timer loses
 lda trsf
 lsr
 lsr ;1/64
 adc trsf
 clc
 adc trsk
 adc trshi
 adc #3
 sta {trs2} ;1 + 1/2 + 5/64
; the long one after the leader. inside of data there are never more than a few
; short ones before it
 lda #20
 sta trsk
trsyh jsr trcls
 cpx #1
 bcs trsyp
 inc trsk
 bne trsyh
 dec trsk
 bne trsyh
trsyp lda trsk
 ldy #0
 sty trsk
 cmp #20
 bcc trsyi
 cpx #1
 beq trsyi
 jsr trcls
 cpx #1
 beq trsyj
trsyi lda #0 ;it was not that
 sta trsk
 lda {trnew}
 beq trsyq
 jmp trsya
trsyq jmp trsyh
trsyj inc {trmark}
; 9 to 1. the first one that is right tells how many follow
 lda #9
 sta trsk
trsyk jsr trbyt
 lda {trend}
 bne trsyi
 lda {trbad}
 beq trsyl
 dec trsk
 bne trsyk
 beq trsyi
trsyl lda trb
 and #$7f
 beq trsyi
 cmp #10
 bcs trsyi
 sta trsk
 lda trb
 asl
 lda #1
 bcs trsym
 lda #2
trsym sta {trlast}
trsyn dec trsk
 beq trsyo
 jsr trbyt
 lda {trend}
 beq trsyn
 bne trsyi
trsyo rts
trslo .byte 0
trshi .byte 0
trsk .byte 0
trsf .byte 0
trsux
#endasm
}
/* reads the next block. all in one, as there is no time for anything between two
   pulses. new = 1: it comes after a leader. skip = 1: if it is a second copy,
   take the next one. fix = 0: all goes to memory, and trlist gets the bytes that
   are wrong. 1: only those in the list. returns 0 if the number was right */
u8 trpass(u8 *to, u16 n, u8 fix, u8 new, u8 skip) {
  u8 r;
  u16 k;
  u8 i;
  u16 at;
  r = 1;
  k = 0;
  i = 0;
  if (fix == 0) { trcnt = 0; at = 0; }
  else at = trlist[0];
  trsum = 0;
  trnew = new;
#asm
 lda {to}
 sta trpp+1
 lda {to}+1
 sta trpp+2
 jsr trpa
 jmp trpa99
trpa jsr tpsave
trpa0 jsr trsy
 lda {trlast}
 cmp #2
 bne trpa1
 lda {skip}
 beq trpa1
 dec {skip}
 lda #1
 sta {trnew}
 bne trpa0
trpa1 jsr trbyt
 lda {trend}
 beq trpad
 clc
 rts
trpad
 lda {fix}
 bne trpa4
 lda {trbad}
 beq trpa3
; note it
 ldx {trcnt}
 cpx #32
 beq trpa2
 txa
 asl
 tax
 lda {k}
 sta {trlist},x
 lda {k}+1
 sta {trlist}+1,x
 inc {trcnt}
 bne trpa3
trpa2 lda #255 ;too many
 sta {r}
trpa3 lda trb
 jmp trpa6
; is it one of the list?
trpa4 lda {i}
 cmp {trcnt}
 bcs trpa7
 lda {k}
 cmp {at}
 bne trpa7
 lda {k}+1
 cmp {at}+1
 bne trpa7
 inc {i}
 lda {i}
 asl
 tax
 lda {trlist},x
 sta {at}
 lda {trlist}+1,x
 sta {at}+1
 lda {trbad}
 beq trpa5
 lda #255 ;wrong both times
 sta {r}
 bne trpa7
trpa5 lda trb
; store it. the byte after the last one is the sum
trpa6 ldx {k}
 cpx {n}
 bne trpa8
 ldx {k}+1
 cpx {n}+1
 bne trpa8
 sta trpck
 jmp trpa7
trpa8
 .ifdef allram
 ldx #$14 ;all ram
 stx $01
 .endif
trpp sta $ffff
 .ifdef allram
 ldx #$16
 stx $01
 .endif
 eor {trsum}
 sta {trsum}
trpa7 inc trpp+1
 bne trpaa
 inc trpp+2
trpaa lda {k}+1
 cmp {n}+1
 bne trpab
 lda {k}
 cmp {n}
 beq trpac
trpab inc {k}
 bne trpae
 inc {k}+1
trpae jmp trpa1
; that was all. is it the end on the tape too?
trpac jsr trbyt
 lda {trend}
 beq trpa9
 lda {r}
 cmp #1
 bne trpa9
 dec {r}
trpa9 clc
 rts
trpck .byte 0
trpa99
#endasm
  if (fix == 0) {
#asm
 lda trpck
 eor {trsum}
 sta {trsum}
#endasm
  }
  return r;
}
/* xor of memory, with the byte at the end of the block */
u8 trxor(u8 *p, u16 n) {
  u8 c;
#asm
 lda trpck
 sta {c}
 lda {p}
 sta trxp+1
 lda {p}+1
 sta trxp+2
trx1 lda {n}
 ora {n}+1
 beq trx9
 lda {n}
 bne trx2
 dec {n}+1
trx2 dec {n}
 .ifdef allram
 ldx #$14
 stx $01
 .endif
trxp lda $ffff
 .ifdef allram
 ldx #$16
 stx $01
 .endif
 eor {c}
 sta {c}
 inc trxp+1
 bne trx1
 inc trxp+2
 bne trx1
trx9
#endasm
  return c;
}
/* the next block. both copies if need be */
u8 trblock(u8 *to, u16 n, u8 skip) {
  u8 r;
  u8 fix;
  r = trpass(to, n, 0, 1, skip);
  if (tperr) return tperr;
  if (r == 0 && trcnt == 0 && trsum == 0) return TAPEOK;
  if (trlast == 2) return TAPEBAD;
  fix = r == 0 && trcnt != 0;
  r = trpass(to, n, fix, 0, 0);
  if (tperr) return tperr;
  if (r || trlast == 1) return TAPEBAD; /* 1: there was no second one */
  if (fix) return trxor(to, n) ? TAPEBAD : TAPEOK;
  return trcnt || trsum ? TAPEBAD : TAPEOK;
}
/* a header to trbuf and tapeh */
u8 trhead() {
  u8 e;
  do {
    e = trblock(trbuf, 192, 0);
    if (tperr) return tperr;
  } while (e || trbuf[0] == 0 || trbuf[0] > 5 || trbuf[0] == 2);
  tphead(trbuf);
  return tapeh.type == 5 ? TAPEEND : TAPEOK;
}
u8 trstart() {
  if (tapebutton() == 0) return 1;
  tpopen();
  tpread();
  trsub();
  return 0;
}
u8 tapenext() {
  u8 e;
  if (trstart()) return TAPEPLAY;
  e = trhead();
  tpclose();
  return e;
}
u8 tapeload(u8 *name, void *where, u16 max) {
  u8 e;
  u16 n;
  if (trstart()) return TAPEPLAY;
  while (1) {
    e = trhead();
    if (e) break;
    if ((tapeh.type & 1) == 0 || tpname(name) == 0) continue;
    n = tapeh.to - tapeh.from;
    if (max && n > max) { e = TAPEBIG; break; }
    if (where == 0) where = (void *)tapeh.from;
    /* the header's second copy comes first, if it was not needed */
    e = trblock(where, n, trlast == 1);
    break;
  }
  tpclose();
  return e;
}

/* ---------------------------------------- writing */
/* a block, twice. lead = short pulses before it, in 256 */
void twblock(u8 *from, u16 n, u8 lead) {
#asm
 jsr twb
 jmp twbx
twb jsr tpsavw
 ldx #0
twb1 stx twk
 ldy #191 ;a short one
 ldx #0
 jsr tppul
 ldx twk
 dex
 bne twb1
 jsr tpstpw
 ldx #0
 dec {lead}
 bne twb1
 lda #$89
twb2 sta twc
twb3 lda twc
 jsr twbyt
 dec twc
 lda twc
 and #$7f
 bne twb3
; the data
 sta twsum
 lda {from}
 sta twp+1
 lda {from}+1
 sta twp+2
 lda {n}
 sta twl
 lda {n}+1
 sta twh
twb4 lda twl
 ora twh
 beq twb6
 lda twl
 bne twb5
 dec twh
twb5 dec twl
 .ifdef allram
 lda {tpio}
 and #$fd ;all ram
 sta $01
 .endif
twp lda $ffff
 .ifdef allram
 ldx {tpio}
 stx $01
 .endif
 pha
 eor twsum
 sta twsum
 pla
 jsr twbyt
 inc twp+1
 bne twb4
 inc twp+2
 bne twb4
twb6 lda twsum
 jsr twbyt
 ldy #<343 ;long, and short ones
 ldx #>343
 jsr tppul
 ldx #79
twb7 stx twk
 ldy #191
 ldx #0
 jsr tppul
 ldx twk
 dex
 bne twb7
 lda twc ;$80 after the first one
 beq twb9
 lda #9
 jmp twb2
twb9 clc
 rts
; a byte
twbyt sta twv
 ldy #<343
 ldx #>343
 jsr tppul
 jsr twmed
 jsr tpstpw
 lda #1
 sta twpar
 ldx #8
twby1 stx twk
 lsr twv
 bcs twby2
 jsr twzer
 jmp twby3
twby2 inc twpar
 jsr twone
twby3 ldx twk
 dex
 bne twby1
 lsr twpar
 bcs twone
twzer jsr twsho
twmed ldy #<263
 ldx #>263
 jmp tppul
twone jsr twmed
twsho ldy #191
 ldx #0
 jmp tppul
twk .byte 0
twc .byte 0
twl .byte 0
twh .byte 0
twv .byte 0
twsum .byte 0
twpar .byte 0
twbx
#endasm
}
u8 tapewrite(u8 *head, void *mem, u16 n) {
  if (n == 0) return TAPEARG;
  if (tapebutton() == 0) return TAPEPLAY;
  tpopen();
  tpwrite();
  twblock(head, 192, 106);              /* 10 seconds, 2 seconds */
  if (tperr == 0) twblock(mem, n, 26);
  tpclose();
  return tperr;
}
u8 tapesave(u8 *name, void *mem, u16 n, u16 addr) {
  if (n > 0 - addr) return TAPEARG;
  tpmake(trbuf, name, addr, addr + n);
  trbuf[0] = addr == 0x801 ? 1 : 3;
  return tapewrite(trbuf, mem, n);
}
