; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; 32 bit math: wa op wb, answer in wa. ascending
; loops count x up to 0 so that c lives
 .ifdef nddiv
nddvd .set 1
ndsgn .set 1
ndneg .set 1
 .endif
 .ifdef ndmod
nddvd .set 1
ndsgn .set 1
ndneg .set 1
 .endif
 .ifdef ndudv
nddvd .set 1
 .endif
 .ifdef ndumd
nddvd .set 1
 .endif
 .ifdef ndsmw
ndsgn .set 1
ndneg .set 1
ndmfu .set 1
 .endif
 .ifdef ndmlw
ndmfu .set 1
 .endif
 .ifdef ndmsc
ndsgn .set 1
ndneg .set 1
ndmfu .set 1
 .endif
 .ifdef ndmuc
ndmfu .set 1
 .endif
 .ifdef ndmul
ndmfu .set 1
 .endif
 .ifdef ndadd
dadd clc
 ldx #252
@1 lda wa+4,x
 adc wb+4,x
 sta wa+4,x
 inx
 bne @1
 rts
 .endif
 .ifdef ndsub
dsub sec
 ldx #252
@1 lda wa+4,x
 sbc wb+4,x
 sta wa+4,x
 inx
 bne @1
 rts
 .endif
 .ifdef ndand
dand ldx #3
@1 lda wa,x
 and wb,x
 sta wa,x
 dex
 bpl @1
 rts
 .endif
 .ifdef ndora
dora ldx #3
@1 lda wa,x
 ora wb,x
 sta wa,x
 dex
 bpl @1
 rts
 .endif
 .ifdef ndxor
dxor ldx #3
@1 lda wa,x
 eor wb,x
 sta wa,x
 dex
 bpl @1
 rts
 .endif
 .ifdef ndcmp
nducm .set 1
 .endif
 .ifdef ndrcm
ndurc .set 1
 .endif
; compare: z = equal, c = left >= right
 .ifdef ndcmp
dcmp lda wa+3
 eor #$80
 sta wa+3
 lda wb+3
 eor #$80
 sta wb+3
 jmp ducm
 .endif
 .ifdef nducm
ducm ldx #3
@1 lda wa,x
 cmp wb,x
 bne @2
 dex
 bpl @1
 lda #0
@2 rts
 .endif
; c = right >= left
 .ifdef ndrcm
drcm lda wa+3
 eor #$80
 sta wa+3
 lda wb+3
 eor #$80
 sta wb+3
 jmp durc
 .endif
 .ifdef ndurc
durc ldx #3
@1 lda wb,x
 cmp wa,x
 bne @2
 dex
 bpl @1
@2 rts
 .endif
; full product: low half in wa, high in wr
 .ifdef ndmfu
dmfu ldx #3
 lda #0
@0 sta wr,x
 dex
 bpl @0
 ldy #33
 clc
 bcc @4
@1 bcc @3
 clc
 ldx #252
@2 lda wr+4,x
 adc wb+4,x
 sta wr+4,x
 inx
 bne @2
@3 ldx #3
@5 ror wr,x
 dex
 bpl @5
@4 ldx #3
@6 ror wa,x
 dex
 bpl @6
 dey
 bne @1
 rts
 .endif
 .ifdef ndmul
dmul = dmfu
 .endif
; 32 bits, c = it was more
 .ifdef ndmuc
dmuc jsr dmfu
 ldx #3
 lda #0
@7 ora wr,x
 dex
 bpl @7
 cmp #1
 rts
 .endif
 .ifdef ndmsc
dmsc jsr dsgn
 jsr dmfu
 ldx #3
 lda #0
@7 ora wr,x
 dex
 bpl @7
 tax
 beq @8
 lda #1
@8 sta rq+2
 lda wa+3
 and #$80
 ora rq+2
 sta rq+2
 bit rq
 bpl @1
 jsr dneg
 lda rq+2
 cmp #$80 ;the lowest number is good
 bne @1
 lda #0
 ldx #2
@2 ora wa,x
 dex
 bpl @2
 sta rq+2
@1 lda rq+2
 cmp #1
 rts
 .endif
; all 64 bits
 .ifdef ndmlw
dmlw jsr dmfu
 ldx #3
@1 lda wr,x
 sta wa+4,x
 dex
 bpl @1
 rts
 .endif
 .ifdef ndsmw
dsmw jsr dsgn
 jsr dmfu
 ldx #3
@1 lda wr,x
 sta wa+4,x
 dex
 bpl @1
 bit rq
 bpl @2
 sec
 ldx #248
@3 lda #0
 sbc wa+8,x
 sta wa+8,x
 inx
 bne @3
@2 rts
 .endif
; answer in wa, rest in wr
 .ifdef nddvd
ddvd ldx #3
 lda #0
@0 sta wr,x
 dex
 bpl @0
 ldy #32
@1 clc
 ldx #252
@2 rol wa+4,x
 inx
 bne @2
 ldx #252
@3 rol wr+4,x
 inx
 bne @3
 ldx #3
@4 lda wr,x
 cmp wb,x
 bne @5
 dex
 bpl @4
@5 bcc @7
 sec
 ldx #252
@6 lda wr+4,x
 sbc wb+4,x
 sta wr+4,x
 inx
 bne @6
 inc wa
@7 dey
 bne @1
 rts
 .endif
 .ifdef ndudv
dudv = ddvd
 .endif
 .ifdef ndumd
dumd jsr ddvd
 ldx #3
@1 lda wr,x
 sta wa,x
 dex
 bpl @1
 rts
 .endif
; take the signs away. rq = sign of the
; answer, rq+1 of the rest
 .ifdef ndsgn
dsgn lda wa+3
 sta rq+1
 eor wb+3
 sta rq
 lda wb+3
 bpl @1
 sec
 ldx #252
@2 lda #0
 sbc wb+4,x
 sta wb+4,x
 inx
 bne @2
@1 lda rq+1
 bmi dneg
 rts
 .endif
 .ifdef ndneg
dneg sec
 ldx #252
@1 lda #0
 sbc wa+4,x
 sta wa+4,x
 inx
 bne @1
 rts
 .endif
 .ifdef nddiv
ddiv jsr dsgn
 jsr ddvd
 bit rq
 bmi dneg
 rts
 .endif
 .ifdef ndmod
dmod jsr dsgn
 jsr ddvd
 ldx #3
@1 lda wr,x
 sta wa,x
 dex
 bpl @1
 bit rq+1
 bmi dneg
 rts
 .endif
 .ifdef ndnot
dnot ldx #3
@1 lda wa,x
 eor #$ff
 sta wa,x
 dex
 bpl @1
 rts
 .endif
; shift by x
 .ifdef ndshl
dshl txa
 beq @3
 tay
@1 clc
 ldx #252
@2 rol wa+4,x
 inx
 bne @2
 dey
 bne @1
@3 rts
 .endif
 .ifdef ndusr
dusr txa
 beq @3
 tay
@1 clc
 ldx #3
@2 ror wa,x
 dex
 bpl @2
 dey
 bne @1
@3 rts
 .endif
 .ifdef ndshr
dshr txa
 beq @3
 tay
@1 lda wa+3
 asl
 ldx #3
@2 ror wa,x
 dex
 bpl @2
 dey
 bne @1
@3 rts
 .endif
