; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1
; argc and argv for main. programs with
; int main(int argc, char **argv) have it.
; RUN:REM one "number two" gives 3 of
; them: argv[0] is the name of the last
; file, the program if it was just loaded
; .word address of the two, after the call
rmain jsr rword
 ldy #0
@1 cpy $b7
 beq @2
 cpy #16
 beq @2
 lda ($bb),y
 sta rmbuf,y
 iny
 bne @1
@2 lda #0
 sta rmbuf,y
 iny
 lda #<rmbuf
 sta rmtab
 lda #>rmbuf
 sta rmtab+1
 lda #1
 sta rl
 ldx #0
@3 lda $0200,x ;the line is still there
 beq @9
 inx
 cmp #$8f ;rem
 bne @3
@4 lda $0200,x
 beq @9
 cmp #32
 bne @5
 inx
 bne @4
@5 pha
 lda rl
 cmp #10
 bcs @8
 stx rl+1
 asl
 tax
 tya
 clc
 adc #<rmbuf
 sta rmtab,x
 lda #>rmbuf
 adc #0
 sta rmtab+1,x
 inc rl
 ldx rl+1
 pla
 cmp #34
 beq @6
 lda #32
 bne @7
@6 inx
@7 sta rr
@10 lda $0200,x
 beq @11
 inx
 cmp rr
 beq @11
 sta rmbuf,y
 iny
 bne @10
@11 lda #0
 sta rmbuf,y
 iny
 bne @4
@8 pla
@9 lda rl
 asl
 tax
 lda #0
 sta rmtab,x
 sta rmtab+1,x
 ldy #1
 sta (rt),y
 lda rl
 dey
 sta (rt),y
 ldy #2
 lda #<rmtab
 sta (rt),y
 iny
 lda #>rmtab
 sta (rt),y
 rts
rmtab .fill 22
rmbuf .fill 108
