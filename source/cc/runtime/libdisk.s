; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; library: disk drive
 .ifdef udread
urdall .set 1
 .endif
 .ifdef udgetc
urdall .set 1
 .endif
 .ifdef udgetto
urdall .set 1
 .endif
 .ifdef udcommand
udcmd .set 1
 .endif
 .ifdef udcmd
udstatus .set 1
 .endif
 .ifdef udopen
urdall .set 1
udstatus .set 1
udopenx .set 1
 .endif
 .ifdef udopenx
urdall .set 1
 .endif
 .ifdef udload
urname .set 1
 .endif
 .ifdef udsave
urname .set 1
 .endif
 .ifdef udopenx
urname .set 1
 .endif
 .ifdef udevice
zdevice ldy fa
 sta fa
 tya
 ldx #0
 rts
 .endif
 .ifdef urname
; the name at rp for the kernal. y = length
rname ldy #255
@1 iny
 lda (rp),y
 .ifdef allram
 sta @buf,y ;the rom can not see all names
 .endif
 bne @1
 tya
 .ifdef allram
 ldx #<@buf
 ldy #>@buf
 jmp setnam
@buf .fill 128
 .else
 ldx rp
 ldy rp+1
 jmp setnam
 .endif
 .endif
 .ifdef urdall
rdeof .fill 16 ;1 when a file has no more bytes
 .endif
 .ifdef udopen
; a name for writing gets  ,s,w
zdopen args 3
 lda fa
 cmp #8
 bcs @0
 lda #8
 sta fa
@0 ldy #0
@1 lda (arg+2),y
 beq @2
 sta @buf,y
 iny
 cpy #100
 bne @1
@2 lda arg+4
 beq @4
 ldx #0
@3 lda @mode,x
 sta @buf,y
 iny
 inx
 cpx #4
 bne @3
@4 lda #0
 sta @buf,y
 lda #<@buf
 sta rp
 lda #>@buf
 sta rp+1
 lda arg
 tay
 ldx fa
 jsr ropen
 bne @5
 lda #0
 tax
 jsr zdstatus ;0 to 19 is good
 cmp #20
 bcs @5
 lda #0
 tax
 rts
@5 pha
 lda arg
 jsr close
 pla
 ldx #0
 rts
@mode .text ",s,w"
@buf .fill 106
 .endif
 .ifdef udopenx
zdopenx args 4
 lda arg+6
 sta rp
 lda arg+7
 sta rp+1
 lda arg
 ldx arg+2
 ldy arg+4
; a file, x device, y secondary, rp name
ropen pha
 stx rq
 sty rq+1
 tay
 lda #0
 sta rdeof,y
 jsr rname
 pla
 ldx rq
 ldy rq+1
 jsr setlfs
 jsr open
 bcs @1
 lda #0
@1 ldx #0
 tay
 rts
 .endif
 .ifdef udclose
zdclose = close
 .endif
 .ifdef udgetc
zdgetc tay
 lda rdeof,y
 bne @2
 sty rq
 tya
 tax
 jsr chkin
 bcs @2
 jsr chrin
 pha
 lda status
 ldy rq
 sta rdeof,y
 jsr clrchn
 pla
 ldx #0
 rts
@2 lda #255
 tax
 rts
 .endif
 .ifdef udputc
zdputc args 2
 ldx arg
 jsr chkout
 lda arg+2
 jsr chrout
 jsr clrchn
 lda status
 ldx #0
 rts
 .endif
 .ifdef udread
zdread args 3
 lda #0
 sta arg+6 ;count
 sta arg+7
 ldy arg
 lda rdeof,y
 bne @4
 ldx arg
 jsr chkin
 bcs @4
@1 lda arg+6
 cmp arg+4
 bne @2
 lda arg+7
 cmp arg+5
 beq @3
@2 jsr chrin
 ldy #0
 sta (arg+2),y
 inc arg+2
 bne @5
 inc arg+3
@5 inc arg+6
 bne @6
 inc arg+7
@6 lda status
 beq @1
 ldy arg
 sta rdeof,y
@3 jsr clrchn
@4 lda arg+6
 ldx arg+7
 rts
 .endif
 .ifdef udwrite
zdwrite args 3
 lda #0
 sta arg+6
 sta arg+7
 ldx arg
 jsr chkout
 bcs @4
@1 lda arg+6
 cmp arg+4
 bne @2
 lda arg+7
 cmp arg+5
 beq @3
@2 ldy #0
 lda (arg+2),y
 jsr chrout
 lda status
 bne @3
 inc arg+2
 bne @5
 inc arg+3
@5 inc arg+6
 bne @1
 inc arg+7
 bne @1
@3 jsr clrchn
@4 lda arg+6
 ldx arg+7
 rts
 .endif
; until the character arg+6, which is left out,
; or arg+4 - 1 characters
 .ifdef udgetto
zdgetto args 4
 lda #0
 sta arg+8 ;count
 ldy arg
 lda rdeof,y
 bne @5
 ldx arg
 jsr chkin
 bcs @5
@1 jsr chrin
 cmp arg+6
 beq @2
 ldy arg+8
 sta (arg+2),y
 inc arg+8
 lda status
 bne @3
 iny
 iny
 cpy arg+4
 bcc @1
 bcs @4
@2 lda status
 beq @4
@3 ldy arg
 sta rdeof,y
@4 jsr clrchn
 ldy arg+8
 lda #0
 sta (arg+2),y
 tya
 ldx #0
 rts
@5 lda #255
 tax
 rts
 .endif
; a command of text, or of arg+2 bytes that
; may have any value
 .ifdef udcommand
zdcommand sta arg
 stx arg+1
 ldy #255
@1 iny
 lda (arg),y
 bne @1
 sty arg+2
 jmp rdcmd
 .endif
 .ifdef udcmd
zdcmd args 2
rdcmd lda #0
 sta status
 lda fa
 jsr listen
 lda #$6f
 jsr second
 ldy #0
@1 cpy arg+2
 beq @2
 lda (arg),y
 jsr ciout
 iny
 bne @1
@2 jsr unlsn
 lda #0
 tax
 beq zdstatus
 .endif
 .ifdef udstatus
; message to a/x unless 0, number returned
zdstatus sta rp
 stx rp+1
 lda #0
 sta status
 sta rq ;position
 sta rq+1 ;number
 lda fa
 jsr talk
 lda #$6f
 jsr tksa
@1 lda status
 bne @5
 jsr acptr
 ldy rq
 cpy #2
 bcs @2
 pha ;number = number * 10 + digit
 and #15
 sta rq+2
 lda rq+1
 asl
 asl
 adc rq+1
 asl
 adc rq+2
 sta rq+1
 pla
@2 ldy rp+1
 beq @3
 ldy rq
 cmp #13
 bne @4
 lda #0
@4 sta (rp),y
@3 inc rq
 bne @1
@5 jsr untlk
 lda #0
 sta status
 lda rq+1
 ldx #0
 rts
 .endif
 .ifdef udload
zdload args 2
 lda arg
 sta rp
 lda arg+1
 sta rp+1
 jsr rname
 lda #1
 ldx fa
 ldy #0
 pha
 lda arg+2
 ora arg+3
 bne @1
 iny
@1 pla
 .ifdef allram
; the rom would load into the chips
 ldy #0
 jsr setlfs
 jsr open
 bcs @2
 ldx #1
 jsr chkin
 bcs @2
 jsr chrin
 tax
 jsr chrin
 tay
 lda status
 bne @4 ;no such file
 lda arg+2
 ora arg+3
 bne @3
 stx arg+2
 sty arg+3
@3 jsr chrin
 ldy #0
 sta (arg+2),y
 inc arg+2
 bne @5
 inc arg+3
@5 lda status
 beq @3
 and #$83
 .byte $2c
@4 lda #4
@2 pha
 jsr clrchn
 lda #1
 jsr close
 pla
 rts
 .else
 jsr setlfs
 lda #0
 ldx arg+2
 ldy arg+3
 jsr load
 bcs @2
 lda #0
@2 rts
 .endif
 .endif
 .ifdef udsave
zdsave args 3
 lda arg
 sta rp
 lda arg+1
 sta rp+1
 jsr rname
 lda #1
 ldx fa
 tay
 jsr setlfs
 .ifdef allram
; the rom can not save all of the ram: do it
; byte by byte
 jsr open
 bcs @1
 ldx #1
 jsr chkout
 bcs @1
 lda arg+2
 jsr chrout
 lda arg+3
 jsr chrout
@2 lda arg+2
 cmp arg+4
 lda arg+3
 sbc arg+5
 bcs @3
 ldy #0
 lda (arg+2),y
 jsr chrout
 lda status
 bne @3
 inc arg+2
 bne @2
 inc arg+3
 bne @2
@3 jsr clrchn
 lda #1
 jsr close
 lda status
 rts
@1 pha
 lda #1
 jsr close
 pla
 rts
 .else
 lda #arg+2
 ldx arg+4
 ldy arg+5
 jsr save
 bcs @1
 lda #0
@1 rts
 .endif
 .endif
