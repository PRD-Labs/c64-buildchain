; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; 8 bit math: a (left) op x, answer in a.
; adding and so on needs no routine
 .ifdef nbdiv
nbsgn .set 1
nbdvd .set 1
 .endif
 .ifdef nbmod
nbsgn .set 1
nbdvd .set 1
 .endif
 .ifdef nbudv
nbdvd .set 1
 .endif
 .ifdef nbumd
nbdvd .set 1
 .endif
 .ifdef nbmuc
nbmlw .set 1
 .endif
 .ifdef nbmsc
nbsmw .set 1
 .endif
 .ifdef nbsmw
nbmlw .set 1
 .endif
; signed compare: c = left >= right
 .ifdef nbcmp
bcmp eor #$80
 sta rl
 txa
 eor #$80
 sta rt
 lda rl
 cmp rt
 rts
 .endif
; c = right >= left
 .ifdef nbrcm
brcm eor #$80
 sta rl
 txa
 eor #$80
 cmp rl
 rts
 .endif
; the 16 bit product, in a/x
 .ifdef nbmlw
bmlw stx rt
 sta rl
 lda #0
 ldy #8
 lsr rl
@1 bcc @2
 clc
 adc rt
@2 ror
 ror rl
 dey
 bne @1
 tax
 lda rl
 rts
 .endif
 .ifdef nbsmw
bsmw sta rq
 stx rq+1
 jsr bmlw
 tay
 txa
 bit rq
 bpl @1
 sec
 sbc rq+1
@1 bit rq+1
 bpl @2
 sec
 sbc rq
@2 tax
 tya
 rts
 .endif
; 8 bits, c = it was more
 .ifdef nbmuc
bmuc jsr bmlw
 cpx #1
 rts
 .endif
 .ifdef nbmsc
bmsc jsr bsmw
 tay
 bpl @1
 inx
@1 cpx #1
 tya
 rts
 .endif
; answer in rl, rest in a
 .ifdef nbdvd
bdvd sta rl
 stx rt
 lda #0
 ldy #8
@1 asl rl
 rol
 cmp rt
 bcc @2
 sbc rt
 inc rl
@2 dey
 bne @1
 rts
 .endif
 .ifdef nbudv
budv jsr bdvd
 lda rl
 rts
 .endif
 .ifdef nbumd
bumd = bdvd
 .endif
 .ifdef nbsgn
; divide without signs. rq = sign of the
; answer, rq+1 of the rest
bsgn sta rq+1
 stx rq
 eor rq
 sta rq
 txa
 jsr @1
 tax
 lda rq+1
 jsr @1
 jmp bdvd
@1 bpl bpos
bneg eor #$ff
 clc
 adc #1
bpos rts
 .endif
 .ifdef nbdiv
bdiv jsr bsgn
 lda rl
 bit rq
 bmi bneg
 rts
 .endif
 .ifdef nbmod
bmod jsr bsgn
 bit rq+1
 bmi bneg
 rts
 .endif
 .ifdef nbshl
bshl inx
 bne @2
@1 asl
@2 dex
 bne @1
 rts
 .endif
 .ifdef nbusr
busr inx
 bne @2
@1 lsr
@2 dex
 bne @1
 rts
 .endif
 .ifdef nbshr
bshr inx
 bne @2
@1 cmp #$80
 ror
@2 dex
 bne @1
 rts
 .endif
