; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; 16 bit math: a/x (left) op rt, answer in a/x.
; the compiler sets nr... for what it needs
 .ifdef nrmsc
nrsmw .set 1
 .endif
 .ifdef nrsmw
nrmlw .set 1
 .endif
 .ifdef nrmuc
nrmlw .set 1
 .endif
 .ifdef nrudv
nrdvd .set 1
 .endif
 .ifdef nrumd
nrdvd .set 1
 .endif
 .ifdef nrdiv
nrdvd .set 1
nrsgn .set 1
nrneg .set 1
 .endif
 .ifdef nrmod
nrdvd .set 1
nrsgn .set 1
nrneg .set 1
 .endif
; each with a constant, a word, a byte, the
; stack, or rt as its right operand
 .macro ropn
r?1c jsr rword
 jmp r?1t
r?1m jsr rmemw
 jmp r?1t
r?1b jsr rmemb
 jmp r?1t
r?1s jsr rpop
r?1t
 .endm
 .ifdef nradd
 ropn add
 clc
 adc rt
 tay
 txa
 adc rt+1
 tax
 tya
 rts
 .endif
 .ifdef nrsub
 ropn sub
 sec
 sbc rt
 tay
 txa
 sbc rt+1
 tax
 tya
 rts
 .endif
 .ifdef nrand
 ropn and
 and rt
 tay
 txa
 and rt+1
 tax
 tya
 rts
 .endif
 .ifdef nrora
 ropn ora
 ora rt
 tay
 txa
 ora rt+1
 tax
 tya
 rts
 .endif
 .ifdef nrxor
 ropn xor
 eor rt
 tay
 txa
 eor rt+1
 tax
 tya
 rts
 .endif
; compare: z = equal, c = left >= right
 .ifdef nrucm
 ropn ucm
 cpx rt+1
 bne @1
 cmp rt
@1 rts
 .endif
 .ifdef nrcmp
 ropn cmp
 sec
 sbc rt
 sta rl
 txa
 sbc rt+1
 bvc @1
 eor #$80
@1 asl ;sign to carry, reversed
 lda #0
 rol
 eor #1
 lsr
 rts
 .endif
; c = right >= left
 .ifdef nrurc
 ropn urc
 sta rl
 cpx rt+1
 bne @1
 lda rt
 cmp rl
 rts
@1 rol
 eor #1
 lsr
 rts
 .endif
 .ifdef nrrcm
 ropn rcm
 sta rl
 sec
 lda rt
 sbc rl
 stx rl
 lda rt+1
 sbc rl
 bvc @1
 eor #$80
@1 asl
 lda #0
 rol
 eor #1
 lsr
 rts
 .endif
; the low 16 bits of a product
 .ifdef nrmul
 ropn mul
 sta rl
 stx rl+1
 lda #0
 sta rr
 sta rr+1
 ldy #16
@1 asl rr
 rol rr+1
 asl rl
 rol rl+1
 bcc @2
 clc
 lda rr
 adc rt
 sta rr
 lda rr+1
 adc rt+1
 sta rr+1
@2 dey
 bne @1
 lda rr
 ldx rr+1
 rts
 .endif
; all 32 bits of a product, in wa
 .ifdef nrmlw
 ropn mlw
 sta wa
 stx wa+1
 lda #0
 sta wa+2
 ldy #16
 lsr wa+1
 ror wa
@1 bcc @2
 tax
 lda wa+2
 clc
 adc rt
 sta wa+2
 txa
 adc rt+1
@2 ror
 ror wa+2
 ror wa+1
 ror wa
 dey
 bne @1
 sta wa+3
 rts
 .endif
 .ifdef nrsmw
 ropn smw
 sta rq
 stx rq+1
 jsr rmlwt
 bit rq+1
 bpl @1
 sec
 lda wa+2
 sbc rt
 sta wa+2
 lda wa+3
 sbc rt+1
 sta wa+3
@1 bit rt+1
 bpl @2
 sec
 lda wa+2
 sbc rq
 sta wa+2
 lda wa+3
 sbc rq+1
 sta wa+3
@2 rts
 .endif
; 16 bits, c = it was more
 .ifdef nrmuc
 ropn muc
 jsr rmlwt
 lda wa+2
 ora wa+3
 cmp #1
 lda wa
 ldx wa+1
 rts
 .endif
 .ifdef nrmsc
 ropn msc
 jsr rsmwt
 ldx #0
 lda wa+1
 bpl @1
 dex
@1 txa
 eor wa+2
 sta rt
 txa
 eor wa+3
 ora rt
 cmp #1
 lda wa
 ldx wa+1
 rts
 .endif
 .ifdef nrdvd
; divide a/x by rt: quotient rl, rest rr
rdivide sta rl
 stx rl+1
 lda #0
 sta rr
 sta rr+1
 ldy #16
@1 asl rl
 rol rl+1
 rol rr
 rol rr+1
 lda rr
 sec
 sbc rt
 tax
 lda rr+1
 sbc rt+1
 bcc @2
 sta rr+1
 stx rr
 inc rl
@2 dey
 bne @1
 rts
 .endif
 .ifdef nrudv
 ropn udv
 jsr rdivide
 lda rl
 ldx rl+1
 rts
 .endif
 .ifdef nrumd
 ropn umd
 jsr rdivide
 lda rr
 ldx rr+1
 rts
 .endif
 .ifdef nrsgn
; signed: sign of the result in rq
rsigns pha
 txa
 sta rq+1 ;of the rest
 eor rt+1
 sta rq
 lda rt+1
 bpl @1
 sec
 lda #0
 sbc rt
 sta rt
 lda #0
 sbc rt+1
 sta rt+1
@1 pla
 cpx #0
 bpl @2
 jsr rneg
@2 jmp rdivide
 .endif
 .ifdef nrdiv
 ropn div
 jsr rsigns
 lda rl
 ldx rl+1
 bit rq
 bmi rneg
 rts
 .endif
 .ifdef nrmod
 ropn mod
 jsr rsigns
 lda rr
 ldx rr+1
 bit rq+1
 bmi rneg
 rts
 .endif
 .ifdef nrneg
rneg clc
 eor #$ff
 adc #1
 tay
 txa
 eor #$ff
 adc #0
 tax
 tya
 rts
 .endif
 .ifdef nrnot
rnot eor #$ff
 tay
 txa
 eor #$ff
 tax
 tya
 rts
 .endif
 .ifdef nrshl
 ropn shl
 stx rl+1
 ldy rt
 beq @2
@1 asl
 rol rl+1
 dey
 bne @1
@2 ldx rl+1
 rts
 .endif
 .ifdef nrusr
 ropn usr
 stx rl+1
 ldy rt
 beq @2
@1 lsr rl+1
 ror
 dey
 bne @1
@2 ldx rl+1
 rts
 .endif
 .ifdef nrshr
 ropn shr
 stx rl+1
 ldy rt
 beq @2
@1 cpx #$80
 ror rl+1
 ror
 dey
 bne @1
@2 ldx rl+1
 rts
 .endif
