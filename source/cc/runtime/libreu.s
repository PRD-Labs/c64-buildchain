; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; library: ram expansion unit and overlays
; overlay n is kept in bank n at 0
 .ifdef uovuse
urget .set 1
urbank .set 1
 .endif
 .ifdef uovload
urget .set 1
urbank .set 1
 .endif
 .ifdef ureuput
urget .set 1
 .endif
 .ifdef ureuget
urget .set 1
 .endif
 .ifdef ureuswap
urget .set 1
 .endif
 .ifdef ureubanks
urbank .set 1
 .endif
 .ifdef urget
; move: arg memory, arg+2 reu, arg+4 bank,
; arg+6 count, a command
rdma pha
 ioin
 ldx #1
@1 lda arg,x
 sta reuclo,x
 lda arg+2,x
 sta reurlo,x
 lda arg+6,x
 sta reullo,x
 dex
 bpl @1
 lda arg+4
 sta reubnk
 lda #0
 sta reuimr
 sta reuacr
 pla
 .ifdef allram
 and #$ef ;it starts at the write to $ff00,
 sta reucmd ;when all ram can be seen
 ioout
 lda $ff00
 sta $ff00
 .else
 sta reucmd
 .endif
 rts
 .endif
 .ifdef ureuput
zreuput args 4
 lda #$90
 bne rdma
 .endif
 .ifdef ureuget
zreuget args 4
 lda #$91
 jmp rdma
 .endif
 .ifdef ureuswap
zreuswap args 4
 lda #$92
 jmp rdma
 .endif
 .ifdef urbank
; do the registers hold what is written?
; then number the banks and count up. keeps
; what is in the reu
zreubanks
rbanks ioin
 ldx #$5a
 ldy #$a5
 jsr @reg
 bne @none
 ldx #$a5
 ldy #$5a
 jsr @reg
 bne @none
 lda #<@byte
 sta reuclo
 lda #>@byte
 sta reuclo+1
 ldx #0
@1 lda #$91 ;keep the first byte of each bank
 jsr @move
 lda @byte
 sta @list,x ;low half of the list
 inx
 cpx #64
 bne @1
 ldx #63
@2 stx @byte
 lda #$90
 jsr @move
 dex
 bpl @2
 ldx #0
@3 lda #$91
 jsr @move
 cpx @byte
 bne @4
 inx
 cpx #64
 bne @3
@4 stx rq
 ldx #63
@5 lda @list,x
 sta @byte
 lda #$90
 jsr @move
 dex
 bpl @5
 ioout
 lda rq ;64 stands for 4 mb or more
 ldx #0
 rts
@none ioout
 lda #0
 tax
 rts
@reg stx reuclo
 sty reuclo+1
 cpx reuclo
 bne @6
 cpy reuclo+1
@6 rts
@move pha
 lda #<@byte
 sta reuclo
 lda #>@byte
 sta reuclo+1
 lda #0
 sta reurlo
 sta reurhi
 sta reulhi
 sta reuimr
 sta reuacr
 lda #1
 sta reullo
 stx reubnk
 pla
 sta reucmd
 rts
@byte .byte 0
@list .fill 64
 .endif
 .ifdef umemfill
zmemfill args 3
 ldy #0
@1 lda arg+4
 ora arg+5
 beq @3
 lda arg+2
 sta (arg),y
 inc arg
 bne @2
 inc arg+1
@2 lda arg+4
 bne @4
 dec arg+5
@4 dec arg+4
 jmp @1
@3 rts
 .endif
 .ifdef umemmove
; up or down, so that overlapping areas work
zmemmove args 3
 lda arg+2
 cmp arg
 lda arg+3
 sbc arg+1
 bcc @down
 ldy #0
 ldx arg+5
 beq @2
@1 lda (arg+2),y
 sta (arg),y
 iny
 bne @1
 inc arg+3
 inc arg+1
 dex
 bne @1
@2 cpy arg+4
 beq @3
 lda (arg+2),y
 sta (arg),y
 iny
 bne @2
@3 rts
@down lda arg+3 ;last page first
 clc
 adc arg+5
 sta arg+3
 lda arg+1
 clc
 adc arg+5
 sta arg+1
 ldy arg+4
 ldx arg+5
 inx
@4 tya
 beq @5
@6 dey
 lda (arg+2),y
 sta (arg),y
 tya
 bne @6
@5 dec arg+3 ;the pages below are full
 dec arg+1
 dex
 bne @6
 rts
 .endif
 .ifdef uovuse
uovload .set 1
 .endif
 .ifdef uovload
@len .fill 16 ;of each slot
rovlen = *-16
rovadr .fill 16
rovnam .fill 136 ;8 names of 17
rovreu .byte 0 ;1 = in the reu
rovset lda arg ;x = slot * 2, rp = its name
 and #7
 asl
 tax
 asl
 asl
 asl
 sta rp
 lda arg
 and #7
 clc
 adc rp
 adc #<rovnam
 sta rp
 lda #>rovnam
 adc #0
 sta rp+1
 rts
rovld ldy #255 ;load rp to the address of slot x
@1 iny
 lda (rp),y
 bne @1
 txa
 pha
 tya
 ldx rp
 ldy rp+1
 jsr setnam
 lda #1
 ldx fa
 ldy #0
 jsr setlfs
 pla
 pha
 tay
 ldx rovadr,y
 lda rovadr+1,y
 tay
 lda #0
 jsr load
 pla
 stx rq
 tax
 rts
zovload args 3
 jsr rovset
 ldy #0
@1 lda (arg+2),y
 sta (rp),y
 beq @2
 iny
 cpy #16
 bne @1
@2 lda arg+4
 sta rovadr,x
 lda arg+5
 sta rovadr+1,x
 jsr rovld
 bcs @bad
 tya
 pha
 sec
 lda rq
 sbc rovadr,x
 sta rovlen,x
 pla
 sbc rovadr+1,x
 sta rovlen+1,x
 txa
 pha
 jsr rbanks
 sta rovreu
 pla
 tax
 lda rovreu
 beq @ok
 lda arg
 and #7
 cmp rovreu
 bcs @ok ;no such bank: from disk
 lda #$90
 jsr rovmov
@ok lda #0
@bad ldx #0
 rts
; slot x to or from the reu, command a
rovmov pha
 ldy arg
 sty arg+4
 lda rovadr,x
 sta arg
 lda rovadr+1,x
 sta arg+1
 lda #0
 sta arg+2
 sta arg+3
 sta arg+5
 lda rovlen,x
 sta arg+6
 lda rovlen+1,x
 sta arg+7
 pla
 jmp rdma
zovuse sta arg
 jsr rovset
 lda arg
 and #7
 cmp rovreu
 bcs @1
 lda #$91
 jsr rovmov
 lda #0
 tax
 rts
@1 jsr rovld
 bcs @2
 lda #0
@2 ldx #0
 rts
 .endif
