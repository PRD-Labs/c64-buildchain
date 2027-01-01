; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: macros
; a/x is a word, low byte in a
 .macro ldax ;variable
 lda ?1
 ldx ?1+1
 .endm
 .macro stax ;variable
 sta ?1
 stx ?1+1
 .endm
 .macro ldaxi ;number
 lda #<[?1]
 ldx #>[?1]
 .endm
 .macro incw ;variable
 inc ?1
 bne *+5
 inc ?1+1
 .endm
 .macro phax
 pha
 txa
 pha
 .endm
; branches to far away
 .macro jeq
 bne *+5
 jmp ?1
 .endm
 .macro jne
 beq *+5
 jmp ?1
 .endm
 .macro jcs
 bcc *+5
 jmp ?1
 .endm
 .macro jcc
 bcs *+5
 jmp ?1
 .endm
