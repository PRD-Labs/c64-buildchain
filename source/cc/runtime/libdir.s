; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; made by cc from disk2.c
zrelwait .byte 5
 .ifdef uthisdrive
zthisdrive
 jsr sf20
 lda #186
 ldx #0
 sta ff20
 stx ff20+1
 lda ff20
 ldx ff20+1
 jsr rldb
 cmp #8
 bcc *+5
 jmp lf1
 lda ff20
 ldx ff20+1
 pha
 txa
 pha
 lda #8
 jsr rstb
lf1
 lda ff20
 ldx ff20+1
 jsr rldb
 jmp rf20
 jmp rf20
ff20 .fill 2
 .endif
 .ifdef udgets
zdgets
 jsr sf8
 jsr rargs
 .byte 6
 .word ff8
 lda ff8
 pha
 txa
 pha
 lda ff8+2
 ldx ff8+3
 pha
 txa
 pha
 lda ff8+4
 pha
 txa
 pha
 lda #13
 jsr zdgetto
 jmp rf8
 jmp rf8
ff8 .fill 6
 .endif
 .ifdef udjoin
zdjoin
 jsr sf21
 jsr rargs
 .byte 6
 .word ff21
lf2
 lda ff21
 ldx ff21+1
 pha
 txa
 pha
 lda ff21+2
 ldx ff21+3
 inc ff21+2
 bne *+5
 inc ff21+3
 jsr rldb
 jsr rstb
 tay
 bne *+5
 jmp lf3
 inc ff21
 bne *+5
 inc ff21+1
 jmp lf2
lf3
 lda ff21+4
 ora ff21+5
 bne *+5
 jmp lf4
lf5
 lda ff21
 ldx ff21+1
 pha
 txa
 pha
 lda ff21+4
 ldx ff21+5
 inc ff21+4
 bne *+5
 inc ff21+5
 jsr rldb
 jsr rstb
 tay
 bne *+5
 jmp lf6
 inc ff21
 bne *+5
 inc ff21+1
 jmp lf5
lf6
lf4
 lda ff21
 ldx ff21+1
 jmp rf21
 jmp rf21
ff21 .fill 6
 .endif
 .ifdef udopenst
zdopenst
 jsr sf22
 jsr rargs
 .byte 6
 .word ff22
 lda ff22
 pha
 txa
 pha
 jsr zthisdrive
 pha
 txa
 pha
 lda ff22+2
 pha
 txa
 pha
 lda ff22+4
 ldx ff22+5
 jsr zdopenx
 sta ff22+6
 lda ff22+6
 cmp #0
 beq *+5
 jmp lf7
 lda #0
 ldx #0
 jsr zdstatus
 sta ff22+6
 lda ff22+6
 cmp #20
 bcc *+5
 jmp lf8
 lda #0
 jmp rf22
lf8
lf7
 lda ff22
 jsr zdclose
 lda ff22+6
 jmp rf22
 jmp rf22
ff22 .fill 7
 .endif
 .ifdef udopendir
zdopendir
 jsr sf15
 jsr rargs
 .byte 4
 .word ff15
 lda #<ff15+4
 ldx #>ff15+4
 pha
 txa
 pha
 jsr rstr
 .text "$",0
 pha
 txa
 pha
 lda ff15+2
 ldx ff15+3
 jsr zdjoin
 lda ff15
 pha
 txa
 pha
 lda #0
 pha
 txa
 pha
 lda #<ff15+4
 ldx #>ff15+4
 jsr zdopenst
 sta ff15+104
 lda ff15+104
 cmp #0
 beq *+5
 jmp lf9
 lda ff15
 pha
 txa
 pha
 lda #<ff15+4
 ldx #>ff15+4
 pha
 txa
 pha
 lda #2
 ldx #0
 jsr zdread
lf9
 lda ff15+104
 jmp rf15
 jmp rf15
ff15 .fill 105
 .endif
 .ifdef udreaddir
zdreaddir
 jsr sf16
 jsr rargs
 .byte 4
 .word ff16
 lda ff16
 pha
 txa
 pha
 lda #<ff16+4
 ldx #>ff16+4
 pha
 txa
 pha
 lda #4
 ldx #0
 jsr zdread
 jsr rucmc
 .word 4
 bne *+5
 jmp lf10
 lda #0
 jmp rf16
lf10
 lda ff16+4
 cmp #0
 beq *+5
 jmp lf11
 lda ff16+5
 cmp #0
 beq *+5
 jmp lf12
 jmp lf13
lf12
 jmp lf11
lf13
 lda #0
 jmp rf16
lf11
 lda ff16+2
 ldx ff16+3
 pha
 txa
 pha
 lda #<ff16+4
 ldx #>ff16+4
 jsr raddc
 .word 2
 jsr rldw
 jsr rstw
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 2
 pha
 txa
 pha
 lda #1
 jsr rstb
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 3
 pha
 txa
 pha
 lda #0
 jsr rstb
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 4
 pha
 txa
 pha
 lda #0
 jsr rstb
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 5
 pha
 txa
 pha
 lda #0
 jsr rstb
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 22
 pha
 txa
 pha
 lda #0
 jsr rstb
 lda ff16
 pha
 txa
 pha
 lda #<ff16+4
 ldx #>ff16+4
 pha
 txa
 pha
 lda #84
 pha
 txa
 pha
 lda #0
 jsr zdgetto
 cmp #255
 beq *+5
 jmp lf14
 lda #0
 jmp rf16
lf14
 lda #<ff16+4
 ldx #>ff16+4
 sta ff16+88
 stx ff16+89
lf15
 lda ff16+88
 ldx ff16+89
 jsr rldb
 cmp #34
 bne *+5
 jmp lf16
 lda ff16+88
 ldx ff16+89
 jsr rldb
 cmp #0
 beq *+5
 jmp lf17
 lda #1
 jmp rf16
lf17
 lda ff16+88
 ldx ff16+89
 jsr rldb
 cmp #18
 beq *+5
 jmp lf18
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 2
 pha
 txa
 pha
 lda #2
 jsr rstb
lf18
 inc ff16+88
 bne *+5
 inc ff16+89
 jmp lf15
lf16
 inc ff16+88
 bne *+5
 inc ff16+89
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 5
 sta ff16+90
 stx ff16+91
 lda #0
 sta ff16+94
lf19
 lda ff16+94
 cmp #16
 bcc *+5
 jmp lf20
 lda ff16+88
 ldx ff16+89
 jsr raddb
 .word ff16+94
 jsr rldb
 cmp #34
 bne *+5
 jmp lf21
 jmp lf22
lf21
 jmp lf20
lf22
 lda ff16+88
 ldx ff16+89
 jsr raddb
 .word ff16+94
 jsr rldb
 cmp #0
 bne *+5
 jmp lf23
 jmp lf24
lf23
 jmp lf20
lf24
 lda ff16+90
 ldx ff16+91
 inc ff16+90
 bne *+5
 inc ff16+91
 pha
 txa
 pha
 lda ff16+88
 ldx ff16+89
 jsr raddb
 .word ff16+94
 jsr rldb
 jsr rstb
 inc ff16+94
 jmp lf19
lf20
 lda ff16+90
 ldx ff16+91
 pha
 txa
 pha
 lda #0
 jsr rstb
 lda #0
 sta ff16+95
lf25
 lda ff16+95
 cmp #17
 bcc *+5
 jmp lf26
 lda ff16+88
 ldx ff16+89
 jsr rldb
 cmp #0
 bne *+5
 jmp lf27
 jmp lf28
lf27
 jmp lf26
lf28
 inc ff16+88
 bne *+5
 inc ff16+89
 inc ff16+95
 jmp lf25
lf26
lf29
 lda ff16+88
 ldx ff16+89
 jsr rldb
 cmp #32
 beq *+5
 jmp lf30
 inc ff16+88
 bne *+5
 inc ff16+89
 jmp lf29
lf30
 lda ff16+88
 ldx ff16+89
 jsr rldb
 cmp #42
 beq *+5
 jmp lf31
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 4
 pha
 txa
 pha
 lda #1
 jsr rstb
 inc ff16+88
 bne *+5
 inc ff16+89
lf31
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 22
 sta ff16+92
 stx ff16+93
 lda #0
 sta ff16+94
lf32
 lda ff16+94
 cmp #3
 bcc *+5
 jmp lf33
 lda ff16+88
 ldx ff16+89
 jsr rldb
 cmp #33
 bcs *+5
 jmp lf34
 jmp lf35
lf34
 jmp lf33
lf35
 lda ff16+92
 ldx ff16+93
 inc ff16+92
 bne *+5
 inc ff16+93
 pha
 txa
 pha
 lda ff16+88
 ldx ff16+89
 inc ff16+88
 bne *+5
 inc ff16+89
 jsr rldb
 jsr rstb
 inc ff16+94
 jmp lf32
lf33
 lda ff16+92
 ldx ff16+93
 pha
 txa
 pha
 lda #0
 jsr rstb
 lda ff16+88
 ldx ff16+89
 jsr rldb
 cmp #60
 beq *+5
 jmp lf36
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 3
 pha
 txa
 pha
 lda #1
 jsr rstb
lf36
 lda ff16+2
 ldx ff16+3
 ldy #2
 jsr rldby
 cmp #2
 beq *+5
 jmp lf37
 lda #1
 jmp rf16
lf37
 jsr rstr
 .text "delseqprgusrrelcbmdir",0
 sta ff16+92
 stx ff16+93
 lda #3
 sta ff16+95
lf38
 lda ff16+92
 ldx ff16+93
 jsr rldb
 bne *+5
 jmp lf39
 lda ff16+92
 ldx ff16+93
 jsr rldb
 pha
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 22
 jsr rldb
 jsr rp1
 stx rt
 cmp rt
 beq *+5
 jmp lf40
 lda ff16+92
 ldx ff16+93
 ldy #1
 jsr rldby
 pha
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 22
 ldy #1
 jsr rldby
 jsr rp1
 stx rt
 cmp rt
 beq *+5
 jmp lf41
 jmp lf42
lf41
 jmp lf40
lf42
 jmp lf39
lf40
 lda ff16+92
 ldx ff16+93
 jsr raddc
 .word 3
 sta ff16+92
 stx ff16+93
 inc ff16+95
 jmp lf38
lf39
 lda ff16+2
 ldx ff16+3
 jsr rplus
 .word 2
 pha
 txa
 pha
 lda ff16+95
 jsr rstb
 lda #1
 jmp rf16
 jmp rf16
ff16 .fill 96
nradd .set 1
nrucm .set 1
nmath16 .set 1
 .endif
 .ifdef udopenrel
zdopenrel
 jsr sf17
 jsr rargs
 .byte 6
 .word ff17
 lda ff17+4
 bne *+5
 jmp lf43
 lda #<ff17+6
 ldx #>ff17+6
 pha
 txa
 pha
 lda ff17+2
 ldx ff17+3
 pha
 txa
 pha
 jsr rstr
 .text ",l,",0
 jsr zdjoin
 sta ff17+112
 stx ff17+113
 lda ff17+112
 ldx ff17+113
 inc ff17+112
 bne *+5
 inc ff17+113
 pha
 txa
 pha
 lda ff17+4
 jsr rstb
 lda ff17+4
 cmp #13
 beq *+5
 jmp lf44
 lda ff17+112
 ldx ff17+113
 inc ff17+112
 bne *+5
 inc ff17+113
 pha
 txa
 pha
 lda #13
 jsr rstb
lf44
 lda ff17+112
 ldx ff17+113
 pha
 txa
 pha
 lda #0
 jsr rstb
 jmp lf45
lf43
 lda #<ff17+6
 ldx #>ff17+6
 pha
 txa
 pha
 lda ff17+2
 ldx ff17+3
 pha
 txa
 pha
 lda #0
 ldx #0
 jsr zdjoin
lf45
 lda ff17
 pha
 txa
 pha
 lda ff17
 pha
 txa
 pha
 lda #<ff17+6
 ldx #>ff17+6
 jsr zdopenst
 jmp rf17
 jmp rf17
ff17 .fill 114
 .endif
 .ifdef urelpos
zrelpos
 jsr sf23
 jsr rargs
 .byte 4
 .word ff23
 lda #80
 sta ff23+4
 lda ff23
 clc
 adc #96
 sta ff23+5
 lda #<ff23+4
 ldx #>ff23+4
 jsr raddc
 .word 2
 pha
 txa
 pha
 lda ff23+2
 ldx ff23+3
 jsr rstw
 lda #1
 sta ff23+8
 lda #13
 sta ff23+9
 lda #<ff23+4
 ldx #>ff23+4
 pha
 txa
 pha
 lda #6
 jsr zdcmd
 sta ff23+10
 ldy ff23
 lda #0
 sta rdeof,y
 lda ff23+10
 jmp rf23
 jmp rf23
ff23 .fill 11
nradd .set 1
nmath16 .set 1
 .endif
 .ifdef urelend
zrelend
 jsr sf24
 jsr rargs
 .byte 4
 .word ff24
 lda ff24
 pha
 txa
 pha
 lda ff24+2
 ldx ff24+3
 jsr zrelpos
 sta ff24+4
 lda zrelwait
 sta ff24+5
lf46
 lda ff24+5
 dec ff24+5
 tay
 bne *+5
 jmp lf47
 lda #162
 ldx #0
 jsr rldb
 sta ff24+6
lf48
 lda #162
 ldx #0
 jsr rldb
 cmp ff24+6
 beq *+5
 jmp lf49
 jmp lf48
lf49
 jmp lf46
lf47
 lda ff24+4
 jmp rf24
 jmp rf24
ff24 .fill 7
 .endif
 .ifdef udrread
zdrread
 jsr sf18
 jsr rargs
 .byte 8
 .word ff18
 lda ff18
 pha
 txa
 pha
 lda ff18+2
 ldx ff18+3
 jsr zrelpos
 tay
 bne *+5
 jmp lf50
 lda ff18
 pha
 txa
 pha
 lda ff18+2
 ldx ff18+3
 jsr zrelend
 lda #255
 ldx #255
 jmp rf18
lf50
 lda ff18
 pha
 txa
 pha
 lda ff18+4
 ldx ff18+5
 pha
 txa
 pha
 lda ff18+6
 ldx #0
 jsr zdread
 sta ff18+8
 stx ff18+9
 lda ff18+4
 ldx ff18+5
 sta ff18+12
 stx ff18+13
 lda ff18+8
 ldx ff18+9
 sta ff18+10
 stx ff18+11
lf51
 lda ff18+10
 ldx ff18+11
 jsr rucmb
 .word ff18+6
 bcc *+5
 jmp lf52
 lda ff18+12
 ldx ff18+13
 pha
 txa
 pha
 lda ff18+10
 ldx ff18+11
 inc ff18+10
 bne *+5
 inc ff18+11
 jsr radds
 pha
 txa
 pha
 lda #0
 jsr rstb
 jmp lf51
lf52
 lda ff18
 pha
 txa
 pha
 lda ff18+2
 ldx ff18+3
 jsr zrelend
 lda ff18+8
 ldx ff18+9
 jmp rf18
 jmp rf18
ff18 .fill 14
nradd .set 1
nrucm .set 1
nmath16 .set 1
 .endif
 .ifdef udrwrite
zdrwrite
 jsr sf19
 jsr rargs
 .byte 8
 .word ff19
 lda ff19
 pha
 txa
 pha
 lda ff19+2
 ldx ff19+3
 jsr zrelpos
 lda ff19
 pha
 txa
 pha
 lda ff19+4
 ldx ff19+5
 pha
 txa
 pha
 lda ff19+6
 ldx #0
 jsr zdwrite
 lda #0
 ldx #0
 jsr zdstatus
 sta ff19+8
 lda ff19+8
 cmp #50
 beq *+5
 jmp lf53
 lda #0
 sta ff19+8
lf53
 lda ff19
 pha
 txa
 pha
 lda ff19+2
 ldx ff19+3
 jsr zrelend
 sta ff19+9
 lda ff19+8
 cmp #20
 bcc *+5
 jmp lf54
 lda ff19+9
 sta ff19+8
lf54
 lda ff19+8
 cmp #20
 bcc *+5
 jmp lf55
 lda #0
 jmp rf19
lf55
 lda ff19+8
 jmp rf19
 jmp rf19
ff19 .fill 10
 .endif
 .ifdef udgets
sf8 = rrts
rf8 = rrts
 .endif
 .ifdef udopendir
sf15 = rrts
rf15 = rrts
 .endif
 .ifdef udreaddir
sf16 = rrts
rf16 = rrts
 .endif
 .ifdef udopenrel
sf17 = rrts
rf17 = rrts
 .endif
 .ifdef udrread
sf18 = rrts
rf18 = rrts
 .endif
 .ifdef udrwrite
sf19 = rrts
rf19 = rrts
 .endif
 .ifdef uthisdrive
sf20 = rrts
rf20 = rrts
 .endif
 .ifdef udjoin
sf21 = rrts
rf21 = rrts
 .endif
 .ifdef udopenst
sf22 = rrts
rf22 = rrts
 .endif
 .ifdef urelpos
sf23 = rrts
rf23 = rrts
 .endif
 .ifdef urelend
sf24 = rrts
rf24 = rrts
 .endif
