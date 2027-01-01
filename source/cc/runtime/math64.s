; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; 64 bit math: wa op wb, answer in wa. ascending
; loops count x up to 0 so that c lives
 .ifdef nqdiv
nqdvd .set 1
nqsgn .set 1
nqneg .set 1
 .endif
 .ifdef nqmod
nqdvd .set 1
nqsgn .set 1
nqneg .set 1
 .endif
 .ifdef nqudv
nqdvd .set 1
 .endif
 .ifdef nqumd
nqdvd .set 1
 .endif
 .ifdef nqmsc
nqsgn .set 1
nqneg .set 1
nqmfu .set 1
 .endif
 .ifdef nqmuc
nqmfu .set 1
 .endif
 .ifdef nqmul
nqmfu .set 1
 .endif
 .ifdef nqadd
qadd clc
 ldx #248
@1 lda wa+8,x
 adc wb+8,x
 sta wa+8,x
 inx
 bne @1
 rts
 .endif
 .ifdef nqsub
qsub sec
 ldx #248
@1 lda wa+8,x
 sbc wb+8,x
 sta wa+8,x
 inx
 bne @1
 rts
 .endif
 .ifdef nqand
qand ldx #7
@1 lda wa,x
 and wb,x
 sta wa,x
 dex
 bpl @1
 rts
 .endif
 .ifdef nqora
qora ldx #7
@1 lda wa,x
 ora wb,x
 sta wa,x
 dex
 bpl @1
 rts
 .endif
 .ifdef nqxor
qxor ldx #7
@1 lda wa,x
 eor wb,x
 sta wa,x
 dex
 bpl @1
 rts
 .endif
 .ifdef nqcmp
nqucm .set 1
 .endif
 .ifdef nqrcm
nqurc .set 1
 .endif
; compare: z = equal, c = left >= right
 .ifdef nqcmp
qcmp lda wa+7
 eor #$80
 sta wa+7
 lda wb+7
 eor #$80
 sta wb+7
 jmp qucm
 .endif
 .ifdef nqucm
qucm ldx #7
@1 lda wa,x
 cmp wb,x
 bne @2
 dex
 bpl @1
 lda #0
@2 rts
 .endif
; c = right >= left
 .ifdef nqrcm
qrcm lda wa+7
 eor #$80
 sta wa+7
 lda wb+7
 eor #$80
 sta wb+7
 jmp qurc
 .endif
 .ifdef nqurc
qurc ldx #7
@1 lda wb,x
 cmp wa,x
 bne @2
 dex
 bpl @1
@2 rts
 .endif
; full product: low half in wa, high in wr
 .ifdef nqmfu
qmfu ldx #7
 lda #0
@0 sta wr,x
 dex
 bpl @0
 ldy #65
 clc
 bcc @4
@1 bcc @3
 clc
 ldx #248
@2 lda wr+8,x
 adc wb+8,x
 sta wr+8,x
 inx
 bne @2
@3 ldx #7
@5 ror wr,x
 dex
 bpl @5
@4 ldx #7
@6 ror wa,x
 dex
 bpl @6
 dey
 bne @1
 rts
 .endif
 .ifdef nqmul
qmul = qmfu
 .endif
; 64 bits, c = it was more
 .ifdef nqmuc
qmuc jsr qmfu
 ldx #7
 lda #0
@7 ora wr,x
 dex
 bpl @7
 cmp #1
 rts
 .endif
 .ifdef nqmsc
qmsc jsr qsgn
 jsr qmfu
 ldx #7
 lda #0
@7 ora wr,x
 dex
 bpl @7
 tax
 beq @8
 lda #1
@8 sta rq+2
 lda wa+7
 and #$80
 ora rq+2
 sta rq+2
 bit rq
 bpl @1
 jsr qneg
 lda rq+2
 cmp #$80 ;the lowest number is good
 bne @1
 lda #0
 ldx #6
@2 ora wa,x
 dex
 bpl @2
 sta rq+2
@1 lda rq+2
 cmp #1
 rts
 .endif
; answer in wa, rest in wr
 .ifdef nqdvd
qdvd ldx #7
 lda #0
@0 sta wr,x
 dex
 bpl @0
 ldy #64
@1 clc
 ldx #248
@2 rol wa+8,x
 inx
 bne @2
 ldx #248
@3 rol wr+8,x
 inx
 bne @3
 ldx #7
@4 lda wr,x
 cmp wb,x
 bne @5
 dex
 bpl @4
@5 bcc @7
 sec
 ldx #248
@6 lda wr+8,x
 sbc wb+8,x
 sta wr+8,x
 inx
 bne @6
 inc wa
@7 dey
 bne @1
 rts
 .endif
 .ifdef nqudv
qudv = qdvd
 .endif
 .ifdef nqumd
qumd jsr qdvd
 ldx #7
@1 lda wr,x
 sta wa,x
 dex
 bpl @1
 rts
 .endif
; take the signs away. rq = sign of the
; answer, rq+1 of the rest
 .ifdef nqsgn
qsgn lda wa+7
 sta rq+1
 eor wb+7
 sta rq
 lda wb+7
 bpl @1
 sec
 ldx #248
@2 lda #0
 sbc wb+8,x
 sta wb+8,x
 inx
 bne @2
@1 lda rq+1
 bmi qneg
 rts
 .endif
 .ifdef nqneg
qneg sec
 ldx #248
@1 lda #0
 sbc wa+8,x
 sta wa+8,x
 inx
 bne @1
 rts
 .endif
 .ifdef nqdiv
qdiv jsr qsgn
 jsr qdvd
 bit rq
 bmi qneg
 rts
 .endif
 .ifdef nqmod
qmod jsr qsgn
 jsr qdvd
 ldx #7
@1 lda wr,x
 sta wa,x
 dex
 bpl @1
 bit rq+1
 bmi qneg
 rts
 .endif
 .ifdef nqnot
qnot ldx #7
@1 lda wa,x
 eor #$ff
 sta wa,x
 dex
 bpl @1
 rts
 .endif
; shift by x
 .ifdef nqshl
qshl txa
 beq @3
 tay
@1 clc
 ldx #248
@2 rol wa+8,x
 inx
 bne @2
 dey
 bne @1
@3 rts
 .endif
 .ifdef nqusr
qusr txa
 beq @3
 tay
@1 clc
 ldx #7
@2 ror wa,x
 dex
 bpl @2
 dey
 bne @1
@3 rts
 .endif
 .ifdef nqshr
qshr txa
 beq @3
 tay
@1 lda wa+7
 asl
 ldx #7
@2 ror wa,x
 dex
 bpl @2
 dey
 bne @1
@3 rts
 .endif
