; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; prd labs cc: runtime for its programs
; values are in a/x (low, high)
 .ifndef c64inc
 .include "c64.i"
 .endif
; zero page: 16 bytes for arguments, the
; rest for the runtime. $68 is left alone
arg = $57 ;arguments of library routines
rt = $fb ;right operand
rp = $fd ;pointer
rl = $22 ;left operand
rr = $24 ;result, return address
rq = $69 ;scratch, 4
sptr = $6d ;stack of saved variables
wa = $45 ;32 and 64 bit values, 8
wb = arg ;the right one
wr = arg+8 ;rest, high half of a product
sbase = $cc00 ;$cc00-$cfff
 org $0801
 .word rbas,2026
 .byte $9e
 .text "2061",0
rbas .word 0
 tsx
 stx rsp
 lda r6510
 sta rport
 and #$fe ;basic rom out
 sta r6510
 .ifdef allram
 jsr kinit
 .endif
 lda #<eand ;clear the variables
 ldx #>eand
 ldy #<tatop
 sty rt
 ldy #>tatop
 sty rt+1
 jsr rclear
 .ifdef allram
 lda #<ahigh
 ldx #>ahigh
 ldy #<thigh
 sty rt
 ldy #>thigh
 sty rt+1
 jsr rclear
 .endif
 lda #<sbase
 sta sptr
 lda #>sbase
 sta sptr+1
 jsr zmain
rexit pha
 jsr clall
 .ifdef allram
; basic has no memory left after a program
; that goes beyond $a000: no load
 lda $2e
 cmp #$a0
 bcc @1
 lda #$9f
 sta $2e
 sta $30
 sta $32
@1
 .endif
 pla
 ldx rport
 stx r6510
 ldx rsp
 txs
rrts rts
; clear from a/x to before rt
rclear sta rp
 stx rp+1
 ldy #0
@1 lda rp
 cmp rt
 lda rp+1
 sbc rt+1
 bcs rrts
 tya
 sta (rp),y
 inc rp
 bne @1
 inc rp+1
 bne @1
 .ifdef allram
; ** no rom and no i/o: ram everywhere.
; under each entry of the kernal goes a
; jsr kgate, which calls the real one
kinit sei
 ldx #0
@1 lda #$20
 sta $ff81,x
 lda #<kgate
 sta $ff82,x
 lda #>kgate
 sta $ff83,x
 inx
 inx
 inx
 cpx #$75
 bcc @1
 lda #<knmi
 sta $fffa
 lda #>knmi
 sta $fffb
 lda #<kirq
 sta $fffe
 lda #>kirq
 sta $ffff
 lda #$34
 sta r6510
 cli
 rts
kgate sta @a
 stx @x
 php
 pla
 sta @p
 pla ;which entry? it is at $ffxx
 sec
 sbc #2
 sta @j+1
 pla
 lda #$36
 sta r6510
 ldx @x
 lda @p
 pha
 lda @a
 plp
@j jsr $ff81
 php
 pha
 lda #$34
 sta r6510
 pla
 plp
 rts
@a .byte 0
@x .byte 0
@p .byte 0
; interrupts go to the rom, and come back
; to kback
kirq pha
 lda r6510
 pha
 lda #$36
 sta r6510
 lda #>kback
 pha
 lda #<kback
 pha
 lda #$24 ;not a brk
 pha
 jmp ($fffe)
knmi pha
 lda r6510
 pha
 lda #$36
 sta r6510
 lda #>kback
 pha
 lda #<kback
 pha
 lda #$24
 pha
 jmp ($fffa)
kback pla
 sta r6510
 pla
 rti
 .endif
; before and after using the chips, the
; colours or the reu. a and flags change
 .macro ioin
 .ifdef allram
 lda #$36
 sta r6510
 .endif
 .endm
 .macro ioout
 .ifdef allram
 lda #$34
 sta r6510
 .endif
 .endm
rsp .byte 0
rport .byte 0
; ** calls
; arguments from the stack, last one in a/x:
;  jsr rargs / .byte bytes / .word where
; rargw: the last one is on the stack too
rargw ldy #0
 .byte $2c
rargs ldy #2
 sty rq+3
 sta rt
 stx rt+1
 pla
 sta rp
 pla
 sta rp+1
 ldy #1
 lda (rp),y
 sta rq
 iny
 lda (rp),y
 sta rl
 iny
 lda (rp),y
 sta rl+1
 lda rp
 clc
 adc #3
 sta rr
 lda rp+1
 adc #0
 sta rr+1
 pla ;the caller of our function
 sta rq+1
 pla
 sta rq+2
 ldy rq
 lda rq+3
 beq @1
 dey
 lda rt+1
 sta (rl),y
 dey
 lda rt
 sta (rl),y
@1 dey
 cpy #255
 beq @2
 pla
 sta (rl),y
 jmp @1
@2 lda rq+2
 pha
 lda rq+1
 pha
 lda rr+1
 pha
 lda rr
 pha
 rts
; save the variables of a function that
; may be entered again
rsave sta rt
 stx rt+1
 jsr rframe
 ldy #0
@1 lda (rl),y
 sta (sptr),y
 iny
 cpy rq
 bne @1
 tya
 clc
 adc sptr
 sta sptr
 bcc @2
 inc sptr+1
 lda sptr+1
 cmp #>sbase+$400
 bcs rover
@2 lda rt
 ldx rt+1
 rts
rover jsr rstr
 .text 13,"out of stack",13,0
 jsr rputs
 lda #1
 jmp rexit
rputs sta rp
 stx rp+1
 ldy #0
@1 lda (rp),y
 beq @2
 jsr chrout
 iny
 bne @1
@2 rts
rrest sta rt
 stx rt+1
 jsr rframe
 lda sptr
 sec
 sbc rq
 sta sptr
 bcs @1
 dec sptr+1
@1 ldy #0
@2 lda (sptr),y
 sta (rl),y
 iny
 cpy rq
 bne @2
 lda rt
 ldx rt+1
 rts
rframe pla ;our own return
 sta rr
 pla
 sta rr+1
 pla ;the table
 sta rp
 pla
 sta rp+1
 lda rr+1
 pha
 lda rr
 pha
 ldy #1
 lda (rp),y
 sta rl
 iny
 lda (rp),y
 sta rl+1
 iny
 lda (rp),y
 sta rq
 rts
; address of the text after the call
rstr pla
 sta rp
 pla
 sta rp+1
 inc rp
 bne @1
 inc rp+1
@1 lda rp
 pha
 lda rp+1
 pha
 ldy #0
@2 lda (rp),y
 beq @3
 iny
 bne @2
 inc rp+1
 bne @2
@3 tya
 clc
 adc rp
 sta rp
 bcc @4
 inc rp+1
@4 pla
 tax
 pla
 tay
 lda rp+1
 pha
 lda rp
 pha
 tya
 rts
; ** operands
; word after the call to rt. keeps a/x. the
; return address goes up by 2 on the stack
rword sta rl
 stx rl+1
 tsx
 lda $0103,x
 sta rp
 clc
 adc #2
 sta $0103,x
 lda $0104,x
 sta rp+1
 bcc @1
 inc $0104,x
@1 ldy #1
 lda (rp),y
 sta rt
 iny
 lda (rp),y
 sta rt+1
 lda rl
 ldx rl+1
 rts
rmemw jsr rwordx
 ldy #1
 lda (rt),y
 pha
 dey
 lda (rt),y
 sta rt
 pla
 sta rt+1
 lda rl
 rts
rmemb jsr rwordx
 ldy #0
 lda (rt),y
 sta rt
 sty rt+1
 lda rl
 rts
; the same, one call deeper
rwordx sta rl
 stx rl+1
 tsx
 lda $0105,x
 sta rp
 clc
 adc #2
 sta $0105,x
 lda $0106,x
 sta rp+1
 bcc @1
 inc $0106,x
@1 ldy #1
 lda (rp),y
 sta rt
 iny
 lda (rp),y
 sta rt+1
 ldx rl+1
 rts
; left operand from the stack, right in a/x
rpop sta rt
 stx rt+1
 pla
 sta rr
 pla
 sta rr+1
 pla
 sta rp
 pla
 sta rp+1
 pla
 tax
 pla
 sta rl
 lda rp+1
 pha
 lda rp
 pha
 lda rr+1
 pha
 lda rr
 pha
 lda rl
 rts
; constant op a/x: swap
rswp jsr rword
 lda rt
 ldx rt+1
 ldy rl
 sty rt
 ldy rl+1
 sty rt+1
 rts
; ** memory
rldwy sta rp
 stx rp+1
 iny
 lda (rp),y
 tax
 dey
 lda (rp),y
 rts
rldw ldy #0
 beq rldwy
rldb ldy #0
rldby sta rp
 stx rp+1
 lda (rp),y
 rts
; address in a/x to the stack too
rdup sta rl
 pla
 sta rr
 pla
 sta rr+1
 lda rl
 pha
 txa
 pha
 lda rr+1
 pha
 lda rr
 pha
 lda rl
 rts
; a/x, or a, to the address on the stack
rstw jsr rpop
 stx rp+1
 sta rp
 ldy #1
 lda rt+1
 sta (rp),y
 tax
 dey
 lda rt
 sta (rp),y
 rts
rstb jsr rpop
 stx rp+1
 sta rp
 ldy #0
 lda rt
 sta (rp),y
 rts
; add a constant to the word or byte at a/x,
; return what was there
rpiw jsr rword
 sta rp
 stx rp+1
 ldy #0
 lda (rp),y
 pha
 clc
 adc rt
 sta (rp),y
 iny
 lda (rp),y
 tax
 adc rt+1
 sta (rp),y
 pla
 rts
rpib jsr rword
 sta rp
 stx rp+1
 ldy #0
 lda (rp),y
 pha
 clc
 adc rt
 sta (rp),y
 pla
 rts
; add to a variable: .word where,what
rincm jsr rword
 pha
 txa
 pha
 lda rt
 sta rq
 lda rt+1
 sta rq+1
 pla
 tax
 pla
; the second word follows the first
 sta rl
 stx rl+1
 pla
 sta rp
 pla
 sta rp+1
 ldy #1
 lda (rp),y
 sta rt
 iny
 lda (rp),y
 sta rt+1
 lda rp
 clc
 adc #2
 tay
 lda rp+1
 adc #0
 pha
 tya
 pha
 ldy #0
 lda (rq),y
 clc
 adc rt
 sta (rq),y
 iny
 lda (rq),y
 adc rt+1
 sta (rq),y
 lda rl
 ldx rl+1
 rts
; flags to 1 or 0
rflg0 beq rone
rzero lda #0
 rts
rflg1 beq rzero
rone lda #1
 rts
rflg2 bcs rone
 bcc rzero
rflg3 bcc rone
 bcs rzero
rflg4 bvs rone
 bvc rzero
; 8 bits: right in a to x, left from the stack
rp1 tax
 pla
 sta rr
 pla
 sta rr+1
 pla
 tay
 lda rr+1
 pha
 lda rr
 pha
 tya
 rts
; 16 bits, but 8 of them on the stack
rp1u sta rt
 stx rt+1
 jsr rp1x
 ldx #0
 rts
rp1s sta rt
 stx rt+1
 jsr rp1x
; sign of a to x
rsxt ldx #0
 tay
 bpl @1
 dex
@1 rts
rp1x pla ;our return
 sta rr
 pla
 sta rr+1
 pla ;the one of the program
 sta rp
 pla
 sta rp+1
 pla
 tay
 lda rp+1
 pha
 lda rp
 pha
 lda rr+1
 pha
 lda rr
 pha
 tya
 rts
; add a constant to an address, or to
; twice the number
rplu2 jsr rdbl
rplus jsr rword
 clc
 adc rt
 tay
 txa
 adc rt+1
 tax
 tya
 rts
rdbl stx rl+1
 asl
 rol rl+1
 ldx rl+1
 rts
; ** switch: .byte count, value,label.., default
rsw sta rt
 stx rt+1
 pla
 sta rp
 pla
 sta rp+1
 ldy #1
 lda (rp),y
 tax
 lda rp
 clc
 adc #2
 sta rp
 bcc @1
 inc rp+1
@1 ldy #0
 txa
 beq @4
 lda (rp),y
 cmp rt
 bne @2
 iny
 lda (rp),y
 cmp rt+1
 beq @3
@2 dex
 lda rp
 clc
 adc #4
 sta rp
 bcc @1
 inc rp+1
 bne @1
@3 iny
@4 lda (rp),y
 sta rr
 iny
 lda (rp),y
 sta rr+1
 jmp (rr)
; for routines in assembly with 2 or more
; arguments: they go to arg, arg+2, ...
; argb: with a 32 or 64 bit one at the end,
; the number is that of all the bytes
 .macro argb
 jsr rargw
 .byte ?1
 .word arg
 .endm
 .macro args
 jsr rargs
 .byte ?1*2
 .word arg
 .endm
