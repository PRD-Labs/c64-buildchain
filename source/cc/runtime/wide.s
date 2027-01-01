; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; moving 32 and 64 bit values. wa = value,
; wb = right operand. c and v live through
; a store
; .word address after the call
wld4 lda #wa
 .byte $2c
wlb4 lda #wb
 ldx #3
 bne wfrom
wld8 lda #wa
 .byte $2c
wlb8 lda #wb
 ldx #7
wfrom sta rl
 stx rq
 lda #0
 sta rl+1
 jsr wpar
 ldy rq
@1 lda (rt),y
 sta (rl),y
 dey
 bpl @1
 bmi wback
wst4 ldx #3
 bne wto
wst8 ldx #7
wto stx rq
 jsr wpar
 ldx rq
 ldy rq
@1 lda wa,x
 sta (rt),y
 dex
 dey
 bpl @1
wback inc rp
 bne @1
 inc rp+1
@1 inc rp
 bne @2
 inc rp+1
@2 jmp (rp)
; rp = what follows the call of our caller,
; rt = the word there
wpar pla
 sta rr
 pla
 sta rr+1
 pla
 sta rp
 pla
 sta rp+1
 inc rp
 bne @1
 inc rp+1
@1 ldy #0
 lda (rp),y
 sta rt
 iny
 lda (rp),y
 sta rt+1
 lda rr+1
 pha
 lda rr
 pha
 rts
; the value itself after the call
wlc4 lda #wa
 .byte $2c
wcb4 lda #wb
 ldx #4
 bne wcon
wlc8 lda #wa
 .byte $2c
wcb8 lda #wb
 ldx #8
wcon sta rl
 stx rq
 lda #0
 sta rl+1
 jsr wpar
 ldy #0
@1 lda (rp),y
 sta (rl),y
 iny
 cpy rq
 bne @1
 tya
 clc
 adc rp
 sta rp
 bcc @2
 inc rp+1
@2 jmp (rp)
; from the address in a/x
wli4 ldy #3
 .byte $2c
wli8 ldy #7
 sta rp
 stx rp+1
@1 lda (rp),y
 sta wa,y
 dey
 bpl @1
 rts
; to the address on the stack
; (no bit trick here, it would change v)
wsi4 ldx #3
 bne wtoi
wsi8 ldx #7
wtoi pla
 sta rr
 pla
 sta rr+1
 pla
 sta rp+1
 pla
 sta rp
 lda rr+1
 pha
 lda rr
 pha
 txa
 tay
@1 lda wa,x
 sta (rp),y
 dex
 dey
 bpl @1
 rts
; to the stack
wph4 ldy #4
 .byte $2c
wph8 ldy #8
 pla
 sta rr
 pla
 sta rr+1
 ldx #0
@1 lda wa,x
 pha
 inx
 dey
 bne @1
wret lda rr+1
 pha
 lda rr
 pha
 rts
; wa to wb, then wa from the stack, where it
; has 1, 2, 4 or 8 bytes with a sign or not
wp1u lda #1
 .byte $2c
wp1s lda #$81
 .byte $2c
wp2u lda #2
 .byte $2c
wp2s lda #$82
 .byte $2c
wp4u lda #4
 .byte $2c
wp4s lda #$84
 .byte $2c
wp8 lda #8
 sta rq
 jsr wtob
 pla
 sta rr
 pla
 sta rr+1
 lda rq
 and #15
 tax
 tay
@1 pla
 dex
 sta wa,x
 bne @1
 lda rr+1
 pha
 lda rr
 pha
; make y bytes 8. rq bit 7: with sign
wext tya
 tax
 lda rq
 bpl @1
 lda wa-1,x
@1 asl
 lda #0
 bcc @3
 lda #$ff
@3 cpx #8
 beq @4
 sta wa,x
 inx
 bne @3
@4 rts
wexu ldy #0
 .byte $2c
wexs ldy #$80
 sty rq
 sta wa
 stx wa+1
 ldy #2
 bne wext
wx4u ldy #0
 .byte $2c
wx4s ldy #$80
 sty rq
 ldy #4
 bne wext
wtob ldx #7
@1 lda wa,x
 sta wb,x
 dex
 bpl @1
 rts
; z = it is 0
wts4 lda #0
 beq wts
wts8 lda wa+4
 ora wa+5
 ora wa+6
 ora wa+7
wts ora wa
 ora wa+1
 ora wa+2
 ora wa+3
 rts
; get what is at a/x, then add the word after
; the call to it in memory
wpp4 ldy #4
 .byte $2c
wpp8 ldy #8
 sty rq
 sta rl
 stx rl+1
 jsr wpar
 ldy #0
 ldx rq
 clc
@1 lda (rl),y
 sta wa,y
 adc rt
 sta (rl),y
 lda rt+1 ;the sign goes on
 sta rt
 iny
 dex
 bne @1
 jmp wback
