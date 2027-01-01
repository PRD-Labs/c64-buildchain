; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: constants
; ----------------------------------
; ------------------------------------------------ constants
; u8 *cbytes()
zcbytes
; return (u8 *)&cv;
 ldaxi zcv
 rts
; ----------------------------------
; cut the constant to type t
; void trunc(u8 t)
ztrunc
 sta truncxt
; p = cbytes();
 jsr zcbytes
 stax truncxp
; n = (u8)sizeoft(t);
 lda truncxt
 jsr zsizeoft
 sta truncxn
; cneg = 0;
 lda #0
 sta zcneg
; if (t < PTR && (t & 1) == 0 && *(p + n - 1) > 127) cneg = 1;
 lda truncxt
 cmp #kptr
 bcs @1
 lda truncxt
 and #1
 cmp #0
 bne @1
 ldax truncxp
 jsr raddb
 .word truncxn
 jsr rsubc
 .word 1
 jsr rldb
 cmp #128
 bcc @1
 lda #1
 sta zcneg
; while (n < 8) p[n++] = cneg ? 255 : 0;
@1
@2 lda truncxn
 cmp #8
 bcs @5
 ldax truncxp
 phax
 lda truncxn
 inc truncxn
 ldx #0
 jsr radds
 phax
 lda zcneg
 beq @3
 lda #255
 jmp @4
@3 lda #0
@4 jsr rstb
 jmp @2
@5 rts
; ----------------------------------
; 1 if the constant fits in type t
; u8 cfits(u8 t)
zcfits
 sta cfitsxt
; if (t >= PTR) return cv == 0;
 cmp #kptr
 bcc @1
 jsr wld8
 .word zcv
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 jsr rflg0
 rts
; p = cbytes();
@1 jsr zcbytes
 stax cfitsxp
; n = (u8)sizeoft(t);
 lda cfitsxt
 jsr zsizeoft
 sta cfitsxn
; i = n;
 sta cfitsxi
; while (i < 8) { if (p[i++] != (cneg ? 255 : 0)) return 0; }
@2 lda cfitsxi
 cmp #8
 bcs @5
 ldax cfitsxp
 phax
 lda cfitsxi
 inc cfitsxi
 ldx #0
 jsr radds
 jsr rldb
 pha
 lda zcneg
 beq @3
 lda #255
 jmp @4
@3 lda #0
@4 jsr rp1
 stx rt
 cmp rt
 beq @2
 lda #0
 rts
; if (t & 1) return cneg == 0;
@5 lda cfitsxt
 and #1
 tay
 beq @6
 lda zcneg
 cmp #0
 jsr rflg0
 rts
; return (*(p + n - 1) > 127) == cneg;
@6 ldax cfitsxp
 jsr raddb
 .word cfitsxn
 jsr rsubc
 .word 1
 jsr rldb
 cmp #128
 jsr rflg2
 cmp zcneg
 jsr rflg0
 rts
; ----------------------------------
; the type of a plain number next to type t: t itself, or the
; smallest that holds it
; u8 lit(u8 t)
zlit
 sta litxt
; if (t <= S64) { if (cfits(t)) return t; }
 cmp #9
 bcs @2
 lda litxt
 jsr zcfits
 tay
 beq @1
 lda litxt
 rts
@1
; s = U8;
@2 lda #ku8
 sta litxs
; if (cneg || (t & 1) == 0) s = S8;
 lda zcneg
 bne @3
 lda litxt
 and #1
 cmp #0
 bne @4
@3 lda #ks8
 sta litxs
; while (s < U64 && cfits(s) == 0) s += 2;
@4
@5 lda litxs
 cmp #ku64
 bcs @6
 lda litxs
 jsr zcfits
 cmp #0
 bne @6
 lda litxs
 clc
 adc #2
 sta litxs
 jmp @5
; return s;
@6 lda litxs
 rts
; ----------------------------------
; void swapv()
zswapv
; v = cv; cv = lcv; lcv = v;
 jsr wld8
 .word zcv
 jsr wst8
 .word swapvxv
 jsr wld8
 .word zlcv
 jsr wst8
 .word zcv
 jsr wld8
 .word swapvxv
 jsr wst8
 .word zlcv
; n = cneg; cneg = lneg; lneg = n;
 lda zcneg
 sta swapvxn
 lda zlneg
 sta zcneg
 lda swapvxn
 sta zlneg
 rts
; ----------------------------------
; every value of type a is in type b too, and it is not the same
; u8 fitsin(u8 a, u8 b)
zfitsin
 jsr rargs
 .byte 4
 .word fitsinxa
; if (a >= PTR || b >= PTR) return a >= PTR && b >= PTR && (a == PTR || b == PTR);
 lda fitsinxa
 cmp #kptr
 bcs @1
 lda fitsinxb
 cmp #kptr
 bcc @4
@1 lda fitsinxa
 cmp #kptr
 bcc @3
 lda fitsinxb
 cmp #kptr
 bcc @3
 lda fitsinxa
 cmp #kptr
 beq @2
 lda fitsinxb
 cmp #kptr
 bne @3
@2 lda #1
 .byte $2c
@3 lda #0
 rts
; if (a == 0 || a > S64 || b > S64) return 0;
@4 lda fitsinxa
 beq @5
 lda fitsinxa
 cmp #9
 bcs @5
 lda fitsinxb
 cmp #9
 bcc @6
@5 lda #0
 rts
; return tsize[b] > tsize[a] && ((a & 1) || (b & 1) == 0);
@6 lda fitsinxb
 tay
 lda ztsize,y
 pha
 lda fitsinxa
 tay
 lda ztsize,y
 jsr rp1
 sta rl
 cpx rl
 bcs @8
 lda fitsinxa
 and #1
 tay
 bne @7
 lda fitsinxb
 and #1
 cmp #0
 bne @8
@7 lda #1
 .byte $2c
@8 lda #0
 rts
; ----------------------------------
; void sumerr()
zsumerr
; error("cast one side of the sum first");
 jsr rstr
 .text "cast one side of the sum first",0
 jmp zerror
; ----------------------------------
; can the value go to type t without a cast?
; void check(u8 t)
zcheck
 sta checkxt
; if (vt == t) return;
 lda zvt
 cmp checkxt
 bne @1
 rts
; if (vk == CST && vt < PTR) {
@1 lda zvk
 cmp #kcst
 bne @3
 lda zvt
 cmp #kptr
 bcs @3
;   if (cfits(t) == 0) error("number does not fit");
 lda checkxt
 jsr zcfits
 cmp #0
 bne @2
 jsr rstr
 .text "number does not fit",0
 jsr zerror
;   return;
@2 rts
; if (fitsin(vt, t)) { if (note == SUM) sumerr(); return; }
@3 lda zvt
 phax
 lda checkxt
 jsr zfitsin
 tay
 beq @5
 lda znote
 cmp #ksum
 bne @4
 jsr zsumerr
@4 rts
; if (note != 0 && note != SUM && fitsin(note, t) || note == t && t != 0) return;
@5 lda znote
 beq @6
 lda znote
 cmp #ksum
 beq @6
 lda znote
 phax
 lda checkxt
 jsr zfitsin
 tay
 beq @6
 rts
@6 lda znote
 cmp checkxt
 bne @7
 lda checkxt
 beq @7
 rts
; badtypes(vt, t, "needs a cast");
@7 lda zvt
 phax
 lda checkxt
 phax
 jsr rstr
 .text "needs a cast",0
 jsr zbadtypes
 rts
; ----------------------------------
; the constants lcv o cv
; void fold(u8 o)
zfold
 sta foldxo
; a = lcv;
 jsr wld8
 .word zlcv
 jsr wst8
 .word foldxa
; b = cv;
 jsr wld8
 .word zcv
 jsr wst8
 .word foldxb
; n = lneg;
 lda zlneg
 sta foldxn
; m = cneg;
 lda zcneg
 sta foldxm
; vt = LIT;
 lda #klit
 sta zvt
; note = 0;
 lda #0
 sta znote
; bad = 0;
 lda #0
 sta foldxbad
; if (o >= LT && o <= NE) {
 lda foldxo
 cmp #klt
 jcc @13
 lda foldxo
 cmp #14
 jcs @13
;   if (a == b && n == m) bad = 2;
 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qucm
 bne @1
 lda foldxn
 cmp foldxm
 bne @1
 lda #2
 sta foldxbad
 jmp @4
;   else if (n == m) bad = a < b;
@1 lda foldxn
 cmp foldxm
 bne @2
 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qucm
 jsr rflg3
 sta foldxbad
 jmp @3
;   else bad = n;                       /* 0 greater, 1 less, 2 equal */
@2 lda foldxn
 sta foldxbad
@3
;   m = 0;
@4 lda #0
 sta foldxm
;   switch (o) {
 lda foldxo
 ldx #0
 jmp @11
;     case LT: m = bad == 1; break;
@5 lda foldxbad
 cmp #1
 jsr rflg0
 sta foldxm
 jmp @12
;     case GT: m = bad == 0; break;
@6 lda foldxbad
 cmp #0
 jsr rflg0
 sta foldxm
 jmp @12
;     case LE: m = bad != 0; break;
@7 lda foldxbad
 cmp #0
 jsr rflg1
 sta foldxm
 jmp @12
;     case GE: m = bad != 1; break;
@8 lda foldxbad
 cmp #1
 jsr rflg1
 sta foldxm
 jmp @12
;     case EQ: m = bad == 2; break;
@9 lda foldxbad
 cmp #2
 jsr rflg0
 sta foldxm
 jmp @12
;     case NE: m = bad != 2; break;
@10 lda foldxbad
 cmp #2
 jsr rflg1
 sta foldxm
 jmp @12
@11 jsr rsw
 .byte 6
 .word kne,@10
 .word keq,@9
 .word kge,@8
 .word kle,@7
 .word kgt,@6
 .word klt,@5
 .word @12
;   cv = m;
@12 lda foldxm
 ldx #0
 jsr wexu
 jsr wst8
 .word zcv
;   cneg = 0;
 lda #0
 sta zcneg
;   return;
 rts
; switch (o) {
@13 lda foldxo
 ldx #0
 jmp @38
;   case SUB:
;     if (n == 0 && m == 0) {
@14 lda foldxn
 bne @15
 lda foldxm
 bne @15
;       cv = a - b;
 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qsub
 jsr wst8
 .word zcv
;       cneg = a < b;
 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qucm
 jsr rflg3
 sta zcneg
;       if (cneg && cv <= 0x7fffffffffffffff) bad = 1;
 lda zcneg
 jeq @39
 jsr wld8
 .word zcv
 jsr wcb8
 .word 65535,65535,65535,32767
 jsr qurc
 jcc @39
 lda #1
 sta foldxbad
;       break;
 jmp @39
;     b = 0 - b;
@15 jsr wlc8
 .word 0,0,0,0
 jsr wlb8
 .word foldxb
 jsr qsub
 jsr wst8
 .word foldxb
;     if (b != 0) m ^= 1;
 jsr wld8
 .word foldxb
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 beq @16
 lda foldxm
 eor #1
 sta foldxm
;   case ADD:
@16
;     cv = a + b;
@17 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qadd
 jsr wst8
 .word zcv
;     if (n != m) cneg = cv >= a;
 lda foldxn
 cmp foldxm
 beq @18
 jsr wld8
 .word zcv
 jsr wlb8
 .word foldxa
 jsr qucm
 jsr rflg2
 sta zcneg
 jmp @39
;     else {
;       cneg = n;
@18 lda foldxn
 sta zcneg
;       if (n) bad = cv <= 0x7fffffffffffffff;
 lda foldxn
 beq @19
 jsr wld8
 .word zcv
 jsr wcb8
 .word 65535,65535,65535,32767
 jsr qurc
 jsr rflg2
 sta foldxbad
 jmp @39
;       else bad = cv < a;
@19 jsr wld8
 .word zcv
 jsr wlb8
 .word foldxa
 jsr qucm
 jsr rflg3
 sta foldxbad
;     break;
 jmp @39
;   case MUL:
;   case DIV:
@20
;   case MOD:
@21
;     if (n) a = 0 - a;
@22 lda foldxn
 beq @23
 jsr wlc8
 .word 0,0,0,0
 jsr wlb8
 .word foldxa
 jsr qsub
 jsr wst8
 .word foldxa
;     if (m) b = 0 - b;
@23 lda foldxm
 beq @24
 jsr wlc8
 .word 0,0,0,0
 jsr wlb8
 .word foldxb
 jsr qsub
 jsr wst8
 .word foldxb
;     if (o == MUL) {
@24 lda foldxo
 cmp #kmul
 jne @26
;       cv = a * b;
 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qmuc
 jsr wst8
 .word zcv
;       if (a > 0xffffffff || b > 0xffffffff) { if (a != 0 && b != 0) bad = cv / a != b; }
 jsr wld8
 .word foldxa
 jsr wcb8
 .word 65535,65535,0,0
 jsr qurc
 bcc @25
 jsr wld8
 .word foldxb
 jsr wcb8
 .word 65535,65535,0,0
 jsr qurc
 jcs @30
@25 jsr wld8
 .word foldxa
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 jeq @30
 jsr wld8
 .word foldxb
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 jeq @30
 jsr wld8
 .word zcv
 jsr wlb8
 .word foldxa
 jsr qudv
 jsr wlb8
 .word foldxb
 jsr qucm
 jsr rflg1
 sta foldxbad
 jmp @30
;     else if (b == 0) { error("divide by 0"); return; }
@26 jsr wld8
 .word foldxb
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 bne @27
 jsr rstr
 .text "divide by 0",0
 jmp zerror
;     else if (o == DIV) cv = a / b;
@27 lda foldxo
 cmp #kdiv
 bne @28
 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qudv
 jsr wst8
 .word zcv
 jmp @29
;     else { cv = a % b; m = 0; }
@28 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qumd
 jsr wst8
 .word zcv
 lda #0
 sta foldxm
@29
;     cneg = 0;
@30 lda #0
 sta zcneg
;     if (n != m && cv != 0) { cv = 0 - cv; cneg = 1; }
 lda foldxn
 cmp foldxm
 jeq @39
 jsr wld8
 .word zcv
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 jeq @39
 jsr wlc8
 .word 0,0,0,0
 jsr wlb8
 .word zcv
 jsr qsub
 jsr wst8
 .word zcv
 lda #1
 sta zcneg
;     break;
 jmp @39
;   case SHL:
;     cv = a << (u8)b;
@31 jsr wld8
 .word foldxa
 jsr wph8
 lda foldxb
 sta rq+3
 jsr wp8
 ldx rq+3
 jsr qshl
 jsr wst8
 .word zcv
;     cneg = n;
 lda foldxn
 sta zcneg
;     if (n == 0) bad = cv >> (u8)b != a;
 lda foldxn
 jne @39
 jsr wld8
 .word zcv
 jsr wph8
 lda foldxb
 sta rq+3
 jsr wp8
 ldx rq+3
 jsr qusr
 jsr wlb8
 .word foldxa
 jsr qucm
 jsr rflg1
 sta foldxbad
;     break;
 jmp @39
;   case SHR:
;     if (n) cv = ~(~a >> (u8)b);
@32 lda foldxn
 beq @33
 jsr wld8
 .word foldxa
 jsr qnot
 jsr wph8
 lda foldxb
 sta rq+3
 jsr wp8
 ldx rq+3
 jsr qusr
 jsr qnot
 jsr wst8
 .word zcv
 jmp @34
;     else cv = a >> (u8)b;
@33 jsr wld8
 .word foldxa
 jsr wph8
 lda foldxb
 sta rq+3
 jsr wp8
 ldx rq+3
 jsr qusr
 jsr wst8
 .word zcv
;     cneg = n;
@34 lda foldxn
 sta zcneg
;     break;
 jmp @39
;   case AND: cv = a & b; cneg = n & m; break;
@35 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qand
 jsr wst8
 .word zcv
 lda foldxn
 and foldxm
 sta zcneg
 jmp @39
;   case XOR: cv = a ^ b; cneg = n ^ m; break;
@36 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qxor
 jsr wst8
 .word zcv
 lda foldxn
 eor foldxm
 sta zcneg
 jmp @39
;   case OR: cv = a | b; cneg = n | m; break;
@37 jsr wld8
 .word foldxa
 jsr wlb8
 .word foldxb
 jsr qora
 jsr wst8
 .word zcv
 lda foldxn
 ora foldxm
 sta zcneg
 jmp @39
@38 jsr rsw
 .byte 10
 .word kor,@37
 .word kxor,@36
 .word kand,@35
 .word kshr,@32
 .word kshl,@31
 .word kmod,@22
 .word kdiv,@21
 .word kmul,@20
 .word kadd,@17
 .word ksub,@14
 .word @39
; if (bad) error("number too big");
@39 lda foldxbad
 beq @40
 jsr rstr
 .text "number too big",0
 jsr zerror
@40 rts
