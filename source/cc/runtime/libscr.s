; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; library: screen and keyboard
 .ifdef uputint
nrneg .set 1
 .endif
 .ifdef uputbig
nputb .set 1
 .endif
 .ifdef uputsbig
nputb .set 1
 .endif
 .ifdef uputs
uprint .set 1
 .endif
 .ifdef uputint
uputdec .set 1
 .endif
 .ifdef uprint
zprint = rputs
 .endif
 .ifdef uputch
zputch = chrout
 .endif
 .ifdef uputs
zputs jsr rputs
 lda #13
 jmp chrout
 .endif
 .ifdef uquit
zquit = rexit
 .endif
 .ifdef uputint
zputint cpx #0
 bpl zputdec
 jsr rneg
 pha
 lda #'-'
 jsr chrout
 pla
 .endif
 .ifdef uputdec
nrdvd .set 1
zputdec ldy #0
 sty rq+2 ;no digit yet
 ldy #8
@1 sty rq+3
 pha
 lda @tab,y
 sta rt
 lda @tab+1,y
 sta rt+1
 pla
 jsr rdivide
 lda rl
 ora rq+2
 beq @2
 sta rq+2
 lda rl
 ora #'0'
 jsr chrout
@2 lda rr
 ldx rr+1
 ldy rq+3
 dey
 dey
 bne @1
 ora #'0'
 jmp chrout
@tab .word 1,10,100,1000,10000
 .endif
; 64 bits: to decimal digits by doubling
 .ifdef uputsbig
zputsbig argb 8
 lda arg+7
 bpl @1
 sec
 ldx #248
@2 lda #0
 sbc arg+8,x
 sta arg+8,x
 inx
 bne @2
 lda #'-'
 jsr chrout
@1 jmp rputb
 .endif
 .ifdef uputbig
zputbig argb 8
 jmp rputb
 .endif
 .ifdef nputb
rputb ldx #9
 lda #0
@1 sta @num,x
 dex
 bpl @1
 sei
 sed
 ldy #64
@2 ldx #248
@3 rol arg+8,x
 inx
 bne @3
 ldx #9
@4 lda @num,x
 adc @num,x
 sta @num,x
 dex
 bpl @4
 dey
 bne @2
 cld
 cli
 sty rq ;no digit yet
 ldx #0
@5 stx rq+1
 lda @num,x
 pha
 lsr
 lsr
 lsr
 lsr
 jsr @6
 pla
 and #15
 ldx rq+1
 cpx #9
 beq @8
 jsr @6
 ldx rq+1
 inx
 bne @5
@6 cmp rq ;0 and none before?
 bne @7
 tay
 beq @9
@7 ora #'0'
 ldy #255
 sty rq
@8 ora #'0'
 jmp chrout
@9 rts
@num .fill 10
 .endif
 .ifdef uputhex
zputhex pha
 txa
 jsr @1
 pla
@1 pha
 lsr
 lsr
 lsr
 lsr
 jsr @2
 pla
 and #15
@2 ora #'0'
 cmp #'9'+1
 bcc @3
 adc #6
@3 jmp chrout
 .endif
 .ifdef ugetkey
zgetkey jsr getin
 tax
 beq zgetkey
 rts
 .endif
 .ifdef ukbhit
zkbhit = getin
 .endif
 .ifdef ustopkey
zstopkey jsr stop
 beq @1
 lda #0
 .byte $2c
@1 lda #1
 ldx #0
 rts
 .endif
 .ifdef ugets
zgets args 2
 ldy #0
@1 sty rq
 jsr chrin
 cmp #13
 beq @2
 ldy rq
 cpy arg+2
 bcs @1
 sta (arg),y
 iny
 bne @1
@2 jsr chrout
 ldy rq
 lda #0
 sta (arg),y
 lda arg
 ldx arg+1
 rts
 .endif
 .ifdef ucls
zcls lda #147
 jmp chrout
 .endif
 .ifdef ugotoxy
zgotoxy args 2
 ldy arg
 ldx arg+2
 clc
 jmp plot
 .endif
 .ifdef uwherex
zwherex lda pntr
 ldx #0
 rts
 .endif
 .ifdef uwherey
zwherey lda tblx
 ldx #0
 rts
 .endif
 .ifdef utextcolor
ztextcolor sta color
 rts
 .endif
 .ifdef ubackground
zbackground tax
 ioin
 stx bgcol0
 ioout
 rts
 .endif
 .ifdef uborder
zborder tax
 ioin
 stx extcol
 ioout
 rts
 .endif
 .ifdef ureverse
zreverse sta rvs
 rts
 .endif
 .ifdef ulowercase
zlowercase tax
 beq @1
 lda #14
 .byte $2c
@1 lda #142
 jmp chrout
 .endif
 .ifdef ufillrect
uputat .set 1
 .endif
 .ifdef uscrollup
uputat .set 1
 .endif
 .ifdef uputat
; rp = screen, rt = colour of row a, column 0
rrow ldy #0
 sty rp+1
 asl
 asl
 asl
 sta rp ;row * 8
 asl
 rol rp+1
 asl
 rol rp+1
 adc rp
 sta rp
 sta rt
 lda rp+1
 adc #0
 sta rp+1
 adc #>colram
 sta rt+1
 lda rp+1
 adc $0288 ;the kernal knows where the screen is
 sta rp+1
 rts
zputat args 4
 lda arg+2
 jsr rrow
 ldy arg
 lda arg+4
 sta (rp),y
 ioin
 lda arg+6
 sta (rt),y
 ioout
 rts
 .endif
 .ifdef ufillrect
zfillrect args 6
 ioin
@1 lda arg+6
 beq @3
 dec arg+6
 lda arg+2
 inc arg+2
 jsr rrow
 ldy arg
 ldx arg+4
 beq @3
@2 lda arg+8
 sta (rp),y
 lda arg+10
 sta (rt),y
 iny
 dex
 bne @2
 beq @1
@3 ioout
 rts
 .endif
 .ifdef uscrollup
; rows top+1 to bottom go up one, bottom is blank
zscrollup args 2
 ioin
@1 lda arg
 cmp arg+2
 bcs @3
 jsr rrow
 inc arg
 lda rp
 clc
 adc #40
 sta rl
 lda rp+1
 adc #0
 sta rl+1
 lda rt
 clc
 adc #40
 sta rr
 lda rt+1
 adc #0
 sta rr+1
 ldy #39
@2 lda (rl),y
 sta (rp),y
 lda (rr),y
 sta (rt),y
 dey
 bpl @2
 bmi @1
@3 lda arg+2
 jsr rrow
 ldy #39
 lda #32
@4 sta (rp),y
 dey
 bpl @4
 ioout
 rts
 .endif
