; SEED MONITOR - minimal C64 machine language monitor
; ca65 syntax. Runs at $C000 (SYS 49152).

BUF     = $0200         ; line buffer (BASIC's own input buffer)
PTR     = $FB           ; current address
NUM     = $FD           ; last number parsed
KBUF    = $0277         ; keyboard buffer
NDX     = $C6           ; chars waiting in keyboard buffer
ST      = $90           ; KERNAL I/O status
SA      = $B9           ; current secondary address
FA      = $BA           ; current device
CBINV   = $0316         ; BRK vector

PCL     = $02A7         ; saved registers, in unused low RAM
PCH     = $02A8
RP      = $02A9         ; RP..RSP must stay in display order
RA      = $02AA
RX      = $02AB
RY      = $02AC
RSP     = $02AD
CNT     = $02AE
TMP     = $02AF

SETMSG  = $FF90
TKSA    = $FF96
ACPTR   = $FFA5
UNTLK   = $FFAB
TALK    = $FFB4
SETLFS  = $FFBA
SETNAM  = $FFBD
CLRCHN  = $FFCC
CHRIN   = $FFCF
CHROUT  = $FFD2
LOAD    = $FFD5
SAVE    = $FFD8
STOP    = $FFE1

        .org $C000

; ---- fixed entry points for later tools ----
        jmp init        ; C000 start
hook:   jmp err         ; C003 unknown command: A=char, Y=index into BUF
        jmp err         ; C006 print ? and return to prompt
        jmp getnum      ; C009 parse hex at BUF,Y -> NUM, C=1 if none
        jmp hexout      ; C00C print A as two hex digits

init:   lda #<brkh
        sta CBINV
        lda #>brkh
        sta CBINV+1
        lda #$C0        ; KERNAL prints its own messages and errors
        jsr SETMSG
back:   brk             ; enter through the BRK handler

; ---- BRK handler: KERNAL has pushed A,X,Y ----
brkh:   cld
        pla
        sta RY
        pla
        sta RX
        pla
        sta RA
        pla
        sta RP
        pla
        sec
        sbc #2          ; show the address of the BRK itself
        sta PCL
        pla
        sbc #0
        sta PCH
        tsx
        stx RSP
        cli
        jsr CLRCHN
        jsr regs

; ---- command loop ----
main:   ldx RSP
        txs
        lda #'.'
        jsr CHROUT
        ldx #0
rl:     jsr CHRIN
        sta BUF,x
        inx
        cmp #13
        bne rl
        jsr CHROUT
        ldy #$FF
skip:   iny
        lda BUF,y
        cmp #'.'
        beq skip
        cmp #' '
        beq skip
        cmp #13
        beq main
        iny
        jsr exec
        jmp main

exec:   ldx #cmdend-cmds-1
find:   cmp cmds,x
        beq found
        dex
        bpl find
        jmp hook
found:  txa
        asl
        tax
        lda jtab+1,x
        pha
        lda jtab,x
        pha
        rts

cmds:   .byte "M:R;GSLX"
cmdend:
jtab:   .word mem-1,poke-1,regs-1,setreg-1,go-1,dosave-1,doload-1,exit-1

err:    lda #'?'
        jsr CHROUT
        jsr cr
        jmp main

exit:   jmp ($A002)     ; BASIC warm start

; ---- R: show registers ----
regs:   ldx #0
rh:     lda head,x
        jsr CHROUT
        inx
        cpx #headend-head
        bne rh
        lda PCH
        jsr hexout
        lda PCL
        jsr hexout
        ldx #0
rr:     jsr space
        lda RP,x
        jsr hexout
        inx
        cpx #5
        bne rr
cr:     lda #13
        .byte $2C       ; skip next lda
space:  lda #' '
        jmp CHROUT

head:   .byte 13,"  PC   SR AC XR YR SP",13,".;"
headend:

; ---- ; pc sr ac xr yr sp: set registers ----
setreg: jsr neednum
        jsr setpc
        lda #0
        sta CNT
sr:     jsr getbyte
        bcs srx
        ldx CNT
        sta RP,x
        inx
        stx CNT
        cpx #5
        bne sr
srx:    rts

setpc:  lda NUM
        sta PCL
        lda NUM+1
        sta PCH
        rts

; ---- G [addr] ----
go:     jsr getnum
        ldx RSP
        txs
        bcs cont        ; no address: resume at saved PC
        jsr setpc
        lda #>(back-1)  ; an RTS comes back to the monitor
        pha
        lda #<(back-1)
        pha
cont:   lda PCH
        pha
        lda PCL
        pha
        lda RP
        pha
        lda RA
        ldx RX
        ldy RY
        rti

; ---- M [start [end]] ----
mem:    jsr getnum
        bcs mdef
        jsr setptr
        jsr getnum
        bcc mline
mdef:   lda PTR         ; default: 12 lines
        adc #$5E        ; carry is set here
        sta NUM
        lda PTR+1
        adc #0
        sta NUM+1
        bcc mline
        lda #$FF
        sta NUM
        sta NUM+1
mline:  lda #'.'
        jsr CHROUT
        lda #':'
        jsr CHROUT
        lda PTR+1
        jsr hexout
        lda PTR
        jsr hexout
        ldy #0
mb:     jsr space
        lda (PTR),y
        jsr hexout
        iny
        cpy #8
        bne mb
        jsr space
        ldy #0
ma:     lda (PTR),y
        and #$7F
        cmp #$20
        lda (PTR),y
        bcs mp
        lda #'.'
mp:     jsr CHROUT
        iny
        cpy #8
        bne ma
        jsr cr
        tya
        clc
        adc PTR
        sta PTR
        bcc mc
        inc PTR+1
        beq mx          ; wrapped past $FFFF
mc:     jsr STOP
        beq mx
        jsr cmpptr
        bcs mline
mx:     rts

; ---- : addr b b b b b b b b ----
poke:   jsr neednum
        jsr setptr
        lda #8
        sta CNT
pk:     jsr getbyte
        bcs pend
        ldx #0
        sta (PTR,x)
        inc PTR
        bne pn
        inc PTR+1
pn:     dec CNT
        bne pk
        beq again
pend:   lda BUF,y
        cmp #13
        bne ejmp        ; junk on the line
        lda CNT
        cmp #8
        beq mx          ; no bytes: stop entry
again:  lda #':'        ; type the next address for the user
        sta KBUF
        ldx #1
        lda PTR+1
        jsr kb2
        lda PTR
        jsr kb2
        lda #' '
        sta KBUF,x
        inx
        stx NDX
        rts
kb2:    pha
        lsr
        lsr
        lsr
        lsr
        jsr kb1
        pla
kb1:    jsr nib
        sta KBUF,x
        inx
        rts

; ---- S "name" dev start end ----
dosave: jsr file
        jsr neednum
        jsr setptr
        jsr neednum
        jsr cmpptr
        bcc ejmp        ; end before start
        ldx NUM
        ldy NUM+1
        inx             ; KERNAL wants end+1
        bne sv
        iny
sv:     lda #PTR
        jsr SAVE
        jmp stat

ejmp:   jmp err

; ---- L "name" dev [addr] ----
doload: jsr file
        jsr getnum
        lda #0
        bcs ld
        sta SA          ; address given: override the file's own
ld:     ldx NUM
        ldy NUM+1
        jsr LOAD
        bcs stat
        txa
        bne l1
        dey
l1:     dex
        stx NUM
        sty NUM+1
        jsr cr
        lda NUM+1       ; print last address loaded
        jsr hexout
        lda NUM
        jsr hexout

; ---- print drive status (disk only) ----
stat:   jsr cr
        lda FA
        cmp #8
        bcc sx
        lda #0
        sta ST
        lda FA
        jsr TALK
        lda #$6F
        jsr TKSA
sl:     lda ST
        bne sd
        jsr ACPTR
        jsr CHROUT
        jmp sl
sd:     jmp UNTLK
sx:     rts

; ---- parse "name" dev ----
file:   lda BUF,y
        iny
        cmp #' '
        beq file
        cmp #'"'
        bne ejmp2
        sty TMP
fq:     lda BUF,y
        cmp #13
        beq ejmp2
        iny
        cmp #'"'
        bne fq
        tya
        pha
        clc             ; Y is one past the quote
        sbc TMP
        ldx TMP
        ldy #>BUF
        jsr SETNAM
        pla
        tay
        jsr getbyte
        bcs ejmp2
        tax
        tya
        pha
        lda #1
        tay
        jsr SETLFS
        pla
        tay
        rts

; ---- helpers ----
setptr: lda NUM
        sta PTR
        lda NUM+1
        sta PTR+1
        rts

cmpptr: lda NUM         ; C=1 if NUM >= PTR
        cmp PTR
        lda NUM+1
        sbc PTR+1
        rts

ejmp2:  jmp err

neednum: jsr getnum
        bcs ejmp2
        rts

getbyte: jsr getnum
        bcs gbx
        lda NUM+1
        bne ejmp2
        lda NUM
gbx:    rts

getnum: lda #0
        sta NUM
        sta NUM+1
gs:     lda BUF,y
        cmp #' '
        beq gi
        cmp #','
        bne gd
gi:     iny
        bne gs
gd:     sty TMP
gl:     lda BUF,y
        eor #$30
        cmp #10
        bcc dig
        adc #$88
        cmp #$FA
        bcc gend
dig:    asl
        asl
        asl
        asl
        ldx #4
gr:     asl
        rol NUM
        rol NUM+1
        dex
        bne gr
        iny
        bne gl
gend:   cpy TMP
        beq gx          ; nothing parsed: C=1
        clc
gx:     rts

hexout: pha
        lsr
        lsr
        lsr
        lsr
        jsr h1
        pla
h1:     jsr nib
        jmp CHROUT
nib:    and #$0F
        ora #$30
        cmp #$3A
        bcc nx
        adc #6
nx:     rts
