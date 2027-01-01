; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: operators and assignment
; ----------------------------------
; the type both sides get. left is of kind k, type t
; u8 join(u8 k, u8 t)
zjoin
 jsr rargs
 .byte 4
 .word joinxk
; a = vt;
 lda zvt
 sta joinxa
; if (k == CST && t == LIT) {
 lda joinxk
 cmp #kcst
 bne @1
 lda joinxt
 cmp #klit
 bne @1
;   swapv();
 jsr zswapv
;   t = lit(a);
 lda joinxa
 jsr zlit
 sta joinxt
;   swapv();
 jsr zswapv
; if (vk == CST && a == LIT) a = lit(t);
@1 lda zvk
 cmp #kcst
 bne @2
 lda joinxa
 cmp #klit
 bne @2
 lda joinxt
 jsr zlit
 sta joinxa
; if (t == a) return t;
@2 lda joinxt
 cmp joinxa
 bne @3
 lda joinxt
 rts
; if (fitsin(t, a)) { if (lnote == SUM) sumerr(); return a; }
@3 lda joinxt
 phax
 lda joinxa
 jsr zfitsin
 tay
 beq @5
 lda zlnote
 cmp #ksum
 bne @4
 jsr zsumerr
@4 lda joinxa
 rts
; if (fitsin(a, t)) { if (note == SUM) sumerr(); return t; }
@5 lda joinxa
 phax
 lda joinxt
 jsr zfitsin
 tay
 beq @7
 lda znote
 cmp #ksum
 bne @6
 jsr zsumerr
@6 lda joinxt
 rts
; if (note != 0 && note != SUM) { if (note == t || fitsin(note, t)) return t; }
@7 lda znote
 beq @10
 lda znote
 cmp #ksum
 beq @10
 lda znote
 cmp joinxt
 beq @8
 lda znote
 phax
 lda joinxt
 jsr zfitsin
 tay
 beq @9
@8 lda joinxt
 rts
@9
; if (lnote != 0 && lnote != SUM) { if (lnote == a || fitsin(lnote, a)) return a; }
@10 lda zlnote
 beq @13
 lda zlnote
 cmp #ksum
 beq @13
 lda zlnote
 cmp joinxa
 beq @11
 lda zlnote
 phax
 lda joinxa
 jsr zfitsin
 tay
 beq @12
@11 lda joinxa
 rts
@12
; badtypes(t, a, "do not mix without a cast");
@13 lda joinxt
 phax
 lda joinxa
 phax
 jsr rstr
 .text "do not mix without a cast",0
 jsr zbadtypes
; return t;
 lda joinxt
 rts
; ----------------------------------
; the pointer part of apply: pointer + number, pointer - pointer.
; returns the size to divide by, or 0
; u16 ptrs(u8 o, u8 t)
zptrs
 jsr @15
 jsr rargs
 .byte 4
 .word ptrsxo
; if (o >= LT && o <= NE) {
 lda ptrsxo
 cmp #klt
 bcc @3
 lda ptrsxo
 cmp #14
 bcs @3
;   if (vk == CST && vt == LIT) { if (cv == 0) return 0; }
 lda zvk
 cmp #kcst
 bne @1
 lda zvt
 cmp #klit
 bne @1
 jsr wld8
 .word zcv
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 jne @13
 ldaxi 0
 jmp @14
;   else if (vt == t || fitsin(vt, t)) return 0;
@1 lda zvt
 cmp ptrsxt
 beq @2
 lda zvt
 phax
 lda ptrsxt
 jsr zfitsin
 tay
 jeq @13
@2 ldaxi 0
 jmp @14
; else if (t >= PTR && (o == ADD || o == SUB)) {
@3 lda ptrsxt
 cmp #kptr
 jcc @12
 lda ptrsxo
 cmp #kadd
 beq @4
 lda ptrsxo
 cmp #ksub
 jne @12
;   z = sizeoft(t - PTR);
@4 lda ptrsxt
 sec
 sbc #kptr
 jsr zsizeoft
 stax ptrsxz
;   if (vt >= PTR) { if (o == SUB && vt == t) return z; }
 lda zvt
 cmp #kptr
 bcc @5
 lda ptrsxo
 cmp #ksub
 jne @11
 lda zvt
 cmp ptrsxt
 jne @11
 ldax ptrsxz
 jmp @14
;   else if (vk == CST) { cv = cv * z; trunc(U16); return 0; }
@5 lda zvk
 cmp #kcst
 bne @6
 jsr wld8
 .word zcv
 jsr wph8
 ldax ptrsxz
 jsr wexu
 jsr wp8
 jsr qmuc
 jsr wst8
 .word zcv
 lda #ku16
 jsr ztrunc
 ldaxi 0
 jmp @14
;   else if (sizeoft(vt) < 3 && vt != 0) {
@6 lda zvt
 jsr zsizeoft
 jsr rucmc
 .word 3
 bcs @10
 lda zvt
 beq @10
;     if (sizeoft(vt) == 1 && note == SUM) sumerr();
 lda zvt
 jsr zsizeoft
 jsr rucmc
 .word 1
 bne @7
 lda znote
 cmp #ksum
 bne @7
 jsr zsumerr
;     if (z != 1 || vt == S8) { conv(U16); scale(z); }
@7 ldax ptrsxz
 jsr rucmc
 .word 1
 bne @8
 lda zvt
 cmp #ks8
 bne @9
@8 lda #ku16
 jsr zconv
 ldax ptrsxz
 jsr zscale
;     return 0;
@9 ldaxi 0
 jmp @14
@10
@11
@12
; badtypes(t, vt, "do not mix");
@13 lda ptrsxt
 phax
 lda zvt
 phax
 jsr rstr
 .text "do not mix",0
 jsr zbadtypes
; return 0;
 ldaxi 0
@14 jsr rrest
 .word ptrsxo
 .byte 6
@15 jsr rsave
 .word ptrsxo
 .byte 6
; ----------------------------------
; the routine for operator o. s: signed, m: see mulm
; u8 routine(u8 o, u8 s, u8 m, u8 z)
zroutine
 jsr rargs
 .byte 8
 .word routinexo
; switch (o) {
 lda routinexo
 ldx #0
 jmp @24
;   case ADD: return HADD;
@1 lda #khadd
 rts
;   case SUB: return HSUB;
@2 lda #khsub
 rts
;   case AND: return HAND;
@3 lda #khand
 rts
;   case OR: return HORA;
@4 lda #khora
 rts
;   case XOR: return HXOR;
@5 lda #khxor
 rts
;   case SHL: return HSHL;
@6 lda #khshl
 rts
;   case SHR: return s ? HSHR : HUSR;
@7 lda routinexs
 beq @8
 lda #khshr
 rts
@8 lda #khusr
 rts
;   case DIV: return s ? HDIV : HUDV;
@9 lda routinexs
 beq @10
 lda #khdiv
 rts
@10 lda #khudv
 rts
;   case MOD: return s ? HMOD : HUMD;
@11 lda routinexs
 beq @12
 lda #khmod
 rts
@12 lda #khumd
 rts
;   case MUL:
;     if (m == 2 || z == 8) return s ? HMSC : HMUC;
@13 lda routinexm
 cmp #2
 beq @14
 lda routinexz
 cmp #8
 bne @16
@14 lda routinexs
 beq @15
 lda #khmsc
 rts
@15 lda #khmuc
 rts
;     if (m == 1 && z != 1) return HMUL;
@16 lda routinexm
 cmp #1
 bne @17
 lda routinexz
 cmp #1
 beq @17
 lda #khmul
 rts
;     return s ? HSMW : HMLW;
@17 lda routinexs
 beq @18
 lda #khsmw
 rts
@18 lda #khmlw
 rts
;   case EQ:
;   case NE: return HUCM;
@19
@20 lda #khucm
 rts
;   case LT:
;   case GE: return s ? HCMP : HUCM;
@21
@22 lda routinexs
 beq @23
 lda #khcmp
 rts
@23 lda #khucm
 rts
@24 jsr rsw
 .byte 14
 .word kge,@22
 .word klt,@21
 .word kne,@20
 .word keq,@19
 .word kmul,@13
 .word kmod,@11
 .word kdiv,@9
 .word kshr,@7
 .word kshl,@6
 .word kxor,@5
 .word kor,@4
 .word kand,@3
 .word ksub,@2
 .word kadd,@1
 .word @25
; return s ? HRCM : HURC;
@25 lda routinexs
 beq @26
 lda #khrcm
 rts
@26 lda #khurc
 rts
; ----------------------------------
; 8 bits: a o (constant, variable, or x)
; void byteop(u8 o, u8 h, u8 r)
zbyteop
 jsr @18
 jsr rargs
 .byte 6
 .word byteopxo
; if (vk == CST && o >= SHL && o <= SHR && h != HSHR && cv < 5) {
 lda zvk
 cmp #kcst
 bne @4
 lda byteopxo
 cmp #kshl
 bcc @4
 lda byteopxo
 cmp #8
 bcs @4
 lda byteopxh
 cmp #khshr
 beq @4
 jsr wld8
 .word zcv
 jsr wcb8
 .word 5,0,0,0
 jsr qucm
 bcs @4
;   n = (u8)cv;
 lda zcv
 sta byteopxn
;   while (n--) e(o == SHL ? " asl" : " lsr");
@1 lda byteopxn
 dec byteopxn
 tay
 jeq @17
 lda byteopxo
 cmp #kshl
 bne @2
 jsr rstr
 .text " asl",0
 jmp @3
@2 jsr rstr
 .text " lsr",0
@3 jsr ze
 jmp @1
;   return;
; if (h > HURC) {
@4 lda byteopxh
 cmp #7
 bcc @6
;   if (r == 0) e(" ldx %o");
 lda byteopxr
 bne @5
 jsr rstr
 .text " ldx %o",0
 jsr ze
;   math(1, h);
@5 lda #1
 phax
 lda byteopxh
 jsr zmath
;   e("");
 jsr rstr
 .text 0
 jsr ze
;   return;
 jmp @17
; if (h == HURC) {
@6 lda byteopxh
 cmp #khurc
 bne @8
;   if (r) e(" sta rl\n cpx rl");
 lda byteopxr
 beq @7
 jsr rstr
 .text " sta rl",13," cpx rl",0
 jsr ze
 jmp @17
;   else e(" ldx %o\n sta rl\n cpx rl");
@7 jsr rstr
 .text " ldx %o",13," sta rl",13," cpx rl",0
 jsr ze
;   return;
 jmp @17
; if (r) { e(" stx rt"); vk = REG; }
@8 lda byteopxr
 beq @9
 jsr rstr
 .text " stx rt",0
 jsr ze
 lda #kreg
 sta zvk
; switch (h) {
@9 lda byteopxh
 ldx #0
 jmp @16
;   case HADD: e(" clc\n adc %o"); break;
@10 jsr rstr
 .text " clc",13," adc %o",0
 jsr ze
 jmp @17
;   case HSUB: e(" sec\n sbc %o"); break;
@11 jsr rstr
 .text " sec",13," sbc %o",0
 jsr ze
 jmp @17
;   case HAND: e(" and %o"); break;
@12 jsr rstr
 .text " and %o",0
 jsr ze
 jmp @17
;   case HORA: e(" ora %o"); break;
@13 jsr rstr
 .text " ora %o",0
 jsr ze
 jmp @17
;   case HXOR: e(" eor %o"); break;
@14 jsr rstr
 .text " eor %o",0
 jsr ze
 jmp @17
;   default: e(" cmp %o");
@15 jsr rstr
 .text " cmp %o",0
 jsr ze
 jmp @17
@16 jsr rsw
 .byte 5
 .word khxor,@14
 .word khora,@13
 .word khand,@12
 .word khsub,@11
 .word khadd,@10
 .word @15
@17 jsr rrest
 .word byteopxo
 .byte 7
@18 jsr rsave
 .word byteopxo
 .byte 7
; ----------------------------------
; left operand (kind k, type t, constant lcv) o right operand
; (current). the left is in the registers with pend set, on the
; stack, or a constant
; void apply(u8 o, u8 k, u8 t)
zapply
 jsr @119
 jsr rargs
 .byte 6
 .word applyxo
; m = mulm;
 lda zmulm
 sta applyxm
; mulm = 0;
 lda #0
 sta zmulm
; if (k == CST && vk == CST) { fold(o); return; }
 lda applyxk
 cmp #kcst
 bne @1
 lda zvk
 cmp #kcst
 bne @1
 lda applyxo
 jsr zfold
 jmp @118
; /* a constant on the left changes sides if it can */
; if (k == CST && o != SUB && (o > SHR || o == ADD || o == MUL)) {
@1 lda applyxk
 cmp #kcst
 jne @4
 lda applyxo
 cmp #ksub
 beq @4
 lda applyxo
 cmp #8
 bcs @2
 lda applyxo
 cmp #kadd
 beq @2
 lda applyxo
 cmp #kmul
 bne @4
;   if (o >= LT && o <= GE) o ^= 1;
@2 lda applyxo
 cmp #klt
 bcc @3
 lda applyxo
 cmp #12
 bcs @3
 lda applyxo
 eor #1
 sta applyxo
;   load();
@3 jsr zload
;   pend = pcode(vt);
 lda zvt
 jsr zpcode
 sta zpend
;   lnote = note;
 lda znote
 sta zlnote
;   note = 0;
 lda #0
 sta znote
;   c = vt;
 lda zvt
 sta applyxc
;   vt = t;
 lda applyxt
 sta zvt
;   t = c;
 lda applyxc
 sta applyxt
;   vk = CST;
 lda #kcst
 sta zvk
;   k = ACC;
 lda #kacc
 sta applyxk
;   swapv();
 jsr zswapv
; pt = 0;
@4 lda #0
 sta applyxpt
; d = 0;
 ldaxi 0
 stax applyxd
; if (t >= PTR || vt >= PTR) {
 lda applyxt
 cmp #kptr
 bcs @5
 lda zvt
 cmp #kptr
 bcc @10
;   d = ptrs(o, t);
@5 lda applyxo
 phax
 lda applyxt
 jsr zptrs
 stax applyxd
;   if (o < LT && d == 0) pt = t;
 lda applyxo
 cmp #klt
 bcs @6
 ldax applyxd
 jsr rucmc
 .word 0
 bne @6
 lda applyxt
 sta applyxpt
;   t = U16;
@6 lda #ku16
 sta applyxt
;   if (vk == CST) vt = LIT;
 lda zvk
 cmp #kcst
 bne @7
 lda #klit
 sta zvt
 jmp @9
;   else if (vt != U8) vt = U16;
@7 lda zvt
 cmp #ku8
 beq @8
 lda #ku16
 sta zvt
@8
@9
; /* minus a power of 2, or ~, as a mask */
; if (o >= AND && vk == CST && vt == LIT && cneg && (t & 1)) { if (cfits(t + 1)) trunc(t); }
@10 lda applyxo
 cmp #kand
 bcc @12
 lda zvk
 cmp #kcst
 bne @12
 lda zvt
 cmp #klit
 bne @12
 lda zcneg
 beq @12
 lda applyxt
 and #1
 tay
 beq @12
 lda applyxt
 clc
 adc #1
 jsr zcfits
 tay
 beq @11
 lda applyxt
 jsr ztrunc
@11
; sh = o == SHL || o == SHR;
@12 lda applyxo
 cmp #kshl
 beq @13
 lda applyxo
 cmp #kshr
 bne @14
@13 lda #1
 .byte $2c
@14 lda #0
 sta applyxsh
; if (sh) {
 lda applyxsh
 beq @16
;   if (k == CST && t == LIT) { swapv(); t = lit(LIT); swapv(); }
 lda applyxk
 cmp #kcst
 bne @15
 lda applyxt
 cmp #klit
 bne @15
 jsr zswapv
 lda #klit
 jsr zlit
 sta applyxt
 jsr zswapv
;   c = t;
@15 lda applyxt
 sta applyxc
;   if (sizeoft(vt) > 2 && vk != CST) conv(U8);
 lda zvt
 jsr zsizeoft
 jsr rurcc
 .word 2
 bcs @17
 lda zvk
 cmp #kcst
 beq @17
 lda #ku8
 jsr zconv
 jmp @17
; else c = join(k, t);
@16 lda applyxk
 phax
 lda applyxt
 jsr zjoin
 sta applyxc
; z = (u8)sizeoft(c);
@17 lda applyxc
 jsr zsizeoft
 sta applyxz
; if (z > 2) wide = 1;
 cmp #3
 bcc @18
 lda #1
 sta zwide
; h = routine(o, (c & 1) == 0, m, z);
@18 lda applyxo
 phax
 lda applyxc
 and #1
 cmp #0
 jsr rflg0
 phax
 lda applyxm
 phax
 lda applyxz
 jsr zroutine
 sta applyxh
; f = NOF;
 lda #knof
 sta applyxf
; switch (o) {
 lda applyxo
 ldx #0
 jmp @25
;   case EQ: f = 0; break;
@19 lda #0
 sta applyxf
 jmp @26
;   case NE: f = 1; break;
@20 lda #1
 sta applyxf
 jmp @26
;   case LT:
;   case GT: f = 3; break;
@21
@22 lda #3
 sta applyxf
 jmp @26
;   case LE:
;   case GE: f = 2; break;
@23
@24 lda #2
 sta applyxf
 jmp @26
@25 jsr rsw
 .byte 6
 .word kge,@24
 .word kle,@23
 .word kgt,@22
 .word klt,@21
 .word kne,@20
 .word keq,@19
 .word @26
; /* what is known of the result */
; nt = 0;
@26 lda #0
 sta applyxnt
; if (vk == CST && cneg == 0 && cv != 0) {
 lda zvk
 cmp #kcst
 jne @38
 lda zcneg
 jne @38
 jsr wld8
 .word zcv
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 jeq @38
;   if (o == AND) nt = lit(U8);
 lda applyxo
 cmp #kand
 bne @27
 lda #ku8
 jsr zlit
 sta applyxnt
;   if (o == MOD && (c & 1)) { cv--; nt = lit(U8); cv++; }
@27 lda applyxo
 cmp #kmod
 bne @28
 lda applyxc
 and #1
 tay
 beq @28
 ldaxi zcv
 jsr wpp8
 .word 65535
 lda #ku8
 jsr zlit
 sta applyxnt
 ldaxi zcv
 jsr wpp8
 .word 1
;   if (o == SHR && (c & 1) && z != 1) {
@28 lda applyxo
 cmp #kshr
 jne @37
 lda applyxc
 and #1
 tay
 beq @37
 lda applyxz
 cmp #1
 beq @37
;     nt = z * 8 <= cv ? 0 : (u8)(z * 8) - (u8)cv;
 lda applyxz
 ldx #8
 jsr bmlw
 jsr wexu
 jsr wlb8
 .word zcv
 jsr qurc
 bcc @29
 lda #0
 jmp @30
@29 lda applyxz
 ldx #8
 jsr bmlw
 sec
 sbc zcv
@30 sta applyxnt
;     if (nt <= 8) nt = U8;
 cmp #9
 bcs @31
 lda #ku8
 sta applyxnt
 jmp @36
;     else if (nt <= 16) nt = U16;
@31 lda applyxnt
 cmp #17
 bcs @32
 lda #ku16
 sta applyxnt
 jmp @35
;     else if (nt <= 32) nt = U16 + 2;
@32 lda applyxnt
 cmp #33
 bcs @33
 lda #5
 sta applyxnt
 jmp @34
;     else nt = 0;
@33 lda #0
 sta applyxnt
@34
@35
@36
@37
; /* a sum may have lost its top bit, and what is made from it too */
; if ((o >= ADD && o <= SHL || o < AND && (note == SUM || k == ACC && lnote == SUM)) && z != 8 && pt == 0 && d == 0) nt = SUM;
@38 lda applyxo
 cmp #kadd
 bcc @39
 lda applyxo
 cmp #7
 bcc @41
@39 lda applyxo
 cmp #kand
 bcs @42
 lda znote
 cmp #ksum
 beq @40
 lda applyxk
 cmp #kacc
 bne @42
 lda zlnote
 cmp #ksum
 bne @42
@40
@41 lda applyxz
 cmp #8
 beq @42
 lda applyxpt
 bne @42
 ldax applyxd
 jsr rucmc
 .word 0
 bne @42
 lda #ksum
 sta applyxnt
; r = 0;
@42 lda #0
 sta applyxr
; if (k == CST) {
 lda applyxk
 cmp #kcst
 jne @58
;   /* number - value, and so on */
;   if (sh == 0 && (vk == MEM || vk == ADR) && vt == c) {
 lda applyxsh
 bne @44
 lda zvk
 cmp #kmem
 beq @43
 lda zvk
 cmp #kadr
 bne @44
@43 lda zvt
 cmp applyxc
 bne @44
;     swapv();
 jsr zswapv
;     loadc(z);
 lda applyxz
 jsr zloadc
;     swapv();
 jsr zswapv
;     pend = pcode(c);
 lda applyxc
 jsr zpcode
 sta zpend
;     t = c;
 lda applyxc
 sta applyxt
 jmp @57
;   else {
;     if (sh == 0) conv(c);
@44 lda applyxsh
 bne @45
 lda applyxc
 jsr zconv
 jmp @48
;     else conv(z == 2 ? U16 : U8);
@45 lda applyxz
 cmp #2
 bne @46
 lda #ku16
 jmp @47
@46 lda #ku8
@47 jsr zconv
;     load();
@48 jsr zload
;     if (z == 1) e(" tax");
 lda applyxz
 cmp #1
 bne @49
 jsr rstr
 .text " tax",0
 jsr ze
 jmp @53
;     else if (z > 2) e(sh ? " sta rq+3" : " jsr wtob");
@49 lda applyxz
 cmp #3
 bcc @52
 lda applyxsh
 beq @50
 jsr rstr
 .text " sta rq+3",0
 jmp @51
@50 jsr rstr
 .text " jsr wtob",0
@51 jsr ze
@52
;     swapv();
@53 jsr zswapv
;     if (z == 2) e(" jsr rswp\n .word %c");
 lda applyxz
 cmp #2
 bne @54
 jsr rstr
 .text " jsr rswp",13," .word %c",0
 jsr ze
 jmp @55
;     else loadc(z);
@54 lda applyxz
 jsr zloadc
;     if (sh && z > 2) e(" ldx rq+3");
@55 lda applyxsh
 beq @56
 lda applyxz
 cmp #3
 bcc @56
 jsr rstr
 .text " ldx rq+3",0
 jsr ze
;     r = 1;
@56 lda #1
 sta applyxr
@57
; if (r) ;
@58 lda applyxr
 jne @88
; else if (sh && z > 2) {
 lda applyxsh
 jeq @63
 lda applyxz
 cmp #3
 jcc @63
;   if (vk == CST) { pend = 0; e1(" ldx #%n", (u8)cv); }
 lda zvk
 cmp #kcst
 bne @59
 lda #0
 sta zpend
 jsr rstr
 .text " ldx #%n",0
 phax
 lda zcv
 ldx #0
 jsr ze1
 jmp @62
;   else {
;     conv(U8);
@59 lda #ku8
 jsr zconv
;     load();
 jsr zload
;     e(" sta rq+3");
 jsr rstr
 .text " sta rq+3",0
 jsr ze
;     if (z == 4) e(" jsr wp4u\n ldx rq+3");
 lda applyxz
 cmp #4
 bne @60
 jsr rstr
 .text " jsr wp4u",13," ldx rq+3",0
 jsr ze
 jmp @61
;     else e(" jsr wp8\n ldx rq+3");
@60 jsr rstr
 .text " jsr wp8",13," ldx rq+3",0
 jsr ze
@61
;   r = 1;
@62 lda #1
 sta applyxr
 jmp @87
; else {
;   if (sh && vk == MEM && z == 1) vt = c;
@63 lda applyxsh
 beq @64
 lda zvk
 cmp #kmem
 bne @64
 lda applyxz
 cmp #1
 bne @64
 lda applyxc
 sta zvt
;   if (sh && vk == MEM && vt == S8) vt = U8;
@64 lda applyxsh
 beq @65
 lda zvk
 cmp #kmem
 bne @65
 lda zvt
 cmp #ks8
 bne @65
 lda #ku8
 sta zvt
;   if (sh && vk == MEM && vt == S16) vt = U16;
@65 lda applyxsh
 beq @66
 lda zvk
 cmp #kmem
 bne @66
 lda zvt
 cmp #ks16
 bne @66
 lda #ku16
 sta zvt
;   if (pend && (vk == CST || vk == ADR && z == 2 || vk == MEM && (vt == c || z == 2 && (vt == U8 || sizeoft(vt) == 2)))) {
@66 lda zpend
 jeq @71
 lda zvk
 cmp #kcst
 beq @68
 lda zvk
 cmp #kadr
 bne @67
 lda applyxz
 cmp #2
 beq @68
@67 lda zvk
 cmp #kmem
 jne @71
 lda zvt
 cmp applyxc
 beq @68
 lda applyxz
 cmp #2
 jne @71
 lda zvt
 cmp #ku8
 beq @68
 lda zvt
 jsr zsizeoft
 jsr rucmc
 .word 2
 bne @71
;     pend = 0;
@68 lda #0
 sta zpend
;     convacc(t, c);
 lda applyxt
 phax
 lda applyxc
 jsr zconvacc
;     if (z > 2) {
 lda applyxz
 cmp #3
 jcc @86
;       if (vk == CST) { e1(" jsr wcb%n", z); cwords(z); }
 lda zvk
 cmp #kcst
 bne @69
 jsr rstr
 .text " jsr wcb%n",0
 phax
 lda applyxz
 ldx #0
 jsr ze1
 lda applyxz
 jsr zcwords
 jmp @70
;       else e1(" jsr wlb%n\n .word %m", z);
@69 jsr rstr
 .text " jsr wlb%n",13," .word %m",0
 phax
 lda applyxz
 ldx #0
 jsr ze1
;       r = 1;
@70 lda #1
 sta applyxr
 jmp @86
;   else {
;     if (sh) conv(z == 2 ? U16 : U8);
@71 lda applyxsh
 beq @74
 lda applyxz
 cmp #2
 bne @72
 lda #ku16
 jmp @73
@72 lda #ku8
@73 jsr zconv
 jmp @75
;     else conv(c);
@74 lda applyxc
 jsr zconv
;     load();
@75 jsr zload
;     if (z == 1) { e(" jsr rp1"); r = 1; }
 lda applyxz
 cmp #1
 bne @76
 jsr rstr
 .text " jsr rp1",0
 jsr ze
 lda #1
 sta applyxr
 jmp @85
;     else if (z == 2) {
@76 lda applyxz
 cmp #2
 bne @79
;       if (sizeoft(t) == 1) { e((t & 1) ? " jsr rp1u" : " jsr rp1s"); r = 1; }
 lda applyxt
 jsr zsizeoft
 jsr rucmc
 .word 1
 jne @84
 lda applyxt
 and #1
 tay
 beq @77
 jsr rstr
 .text " jsr rp1u",0
 jmp @78
@77 jsr rstr
 .text " jsr rp1s",0
@78 jsr ze
 lda #1
 sta applyxr
 jmp @84
;     else {
;       os(" jsr wp"); on(sizeoft(t));
@79 jsr rstr
 .text " jsr wp",0
 jsr zos
 lda applyxt
 jsr zsizeoft
 jsr zon
;       if (sizeoft(t) != 8) oc((t & 1) || t >= PTR ? 'u' : 's');
 lda applyxt
 jsr zsizeoft
 jsr rucmc
 .word 8
 beq @83
 lda applyxt
 and #1
 tay
 bne @80
 lda applyxt
 cmp #kptr
 bcc @81
@80 lda #'u'
 jmp @82
@81 lda #'s'
@82 jsr zoc
;       oc(CR);
@83 lda #kcr
 jsr zoc
;       r = 1;
 lda #1
 sta applyxr
@84
@85
@86
@87
; /* the operation */
; if (z == 1) {
@88 lda applyxz
 cmp #1
 bne @90
;   if (h == HURC && r == 0 && vk == CST && cv < 255) { cv++; h = HUCM; f ^= 1; }
 lda applyxh
 cmp #khurc
 bne @89
 lda applyxr
 bne @89
 lda zvk
 cmp #kcst
 bne @89
 jsr wld8
 .word zcv
 jsr wcb8
 .word 255,0,0,0
 jsr qucm
 bcs @89
 ldaxi zcv
 jsr wpp8
 .word 1
 lda #khucm
 sta applyxh
 lda applyxf
 eor #1
 sta applyxf
;   byteop(o, h, r);
@89 lda applyxo
 phax
 lda applyxh
 phax
 lda applyxr
 jsr zbyteop
 jmp @105
; else if (z == 2 && r == 0 && h == HAND && vk == CST && cv < 256) e(" and %o\n ldx #0");
@90 lda applyxz
 cmp #2
 bne @91
 lda applyxr
 bne @91
 lda applyxh
 cmp #khand
 bne @91
 lda zvk
 cmp #kcst
 bne @91
 jsr wld8
 .word zcv
 jsr wcb8
 .word 256,0,0,0
 jsr qucm
 bcs @91
 jsr rstr
 .text " and %o",13," ldx #0",0
 jsr ze
 jmp @104
; else {
;   math(z, h);
@91 lda applyxz
 phax
 lda applyxh
 jsr zmath
;   if (z > 2) e("");
 lda applyxz
 cmp #3
 bcc @92
 jsr rstr
 .text 0
 jsr ze
 jmp @103
;   else if (r) e("t");
@92 lda applyxr
 beq @93
 jsr rstr
 .text "t",0
 jsr ze
 jmp @102
;   else if (vk == CST) e("c\n .word %c");
@93 lda zvk
 cmp #kcst
 bne @94
 jsr rstr
 .text "c",13," .word %c",0
 jsr ze
 jmp @101
;   else if (vk == ADR) e("c\n .word %m");
@94 lda zvk
 cmp #kadr
 bne @95
 jsr rstr
 .text "c",13," .word %m",0
 jsr ze
 jmp @100
;   else if (vk == ACC) e("s");
@95 lda zvk
 cmp #kacc
 bne @96
 jsr rstr
 .text "s",0
 jsr ze
 jmp @99
;   else if (vt == U8) e("b\n .word %m");
@96 lda zvt
 cmp #ku8
 bne @97
 jsr rstr
 .text "b",13," .word %m",0
 jsr ze
 jmp @98
;   else e("m\n .word %m");
@97 jsr rstr
 .text "m",13," .word %m",0
 jsr ze
@98
@99
@100
@101
@102
@103
@104
; vk = ACC;
@105 lda #kacc
 sta zvk
; note = 0;
 lda #0
 sta znote
; if (f != NOF) { vk = FLG; vv = f; vt = U8; return; }
 lda applyxf
 cmp #knof
 beq @106
 lda #kflg
 sta zvk
 lda applyxf
 ldx #0
 stax zvv
 lda #ku8
 sta zvt
 jmp @118
; if (d) {
@106 lda applyxd
 ora applyxd+1
 beq @107
;   vt = U16;
 lda #ku16
 sta zvt
;   if (d > 1) { math(2, HUDV); e1("c\n .word %n", d); }
 ldax applyxd
 jsr rurcc
 .word 1
 jcs @118
 lda #2
 phax
 lda #khudv
 jsr zmath
 jsr rstr
 .text "c",13," .word %n",0
 phax
 ldax applyxd
 jsr ze1
;   return;
 jmp @118
; if (pt) { vt = pt; return; }
@107 lda applyxpt
 beq @108
 lda applyxpt
 sta zvt
 jmp @118
; vt = c;
@108 lda applyxc
 sta zvt
; note = nt;
 lda applyxnt
 sta znote
; if (h == HMLW || h == HSMW) vt = c + 2;
 lda applyxh
 cmp #khmlw
 beq @109
 lda applyxh
 cmp #khsmw
 bne @110
@109 lda applyxc
 clc
 adc #2
 sta zvt
; c &= 1;
@110 lda applyxc
 and #1
 sta applyxc
; if (o == ADD) cflag = c ? 1 : 3;
 lda applyxo
 cmp #kadd
 bne @113
 lda applyxc
 beq @111
 lda #1
 jmp @112
@111 lda #3
@112 sta zcflag
 jmp @118
; else if (o == SUB) cflag = c ? 2 : 3;
@113 lda applyxo
 cmp #ksub
 bne @116
 lda applyxc
 beq @114
 lda #2
 jmp @115
@114 lda #3
@115 sta zcflag
 jmp @118
; else if (h == HMUC) cflag = 1;
@116 lda applyxh
 cmp #khmuc
 bne @117
 lda #1
 sta zcflag
 jmp @118
; else if (h == HMSC) cflag = 4;
@117 lda applyxh
 cmp #khmsc
 bne @118
 lda #4
 sta zcflag
@118 jsr rrest
 .word applyxo
 .byte 17
@119 jsr rsave
 .word applyxo
 .byte 17
; ----------------------------------
; store the value in a variable, or at the address on the stack.
; c and v stay as they are
; void store(u8 k, u8 t, u16 s, u16 v)
zstore
 jsr @18
 jsr rargs
 .byte 8
 .word storexk
; z = (u8)sizeoft(t);
 lda storext
 jsr zsizeoft
 sta storexz
; if (k == IDX) {
 lda storexk
 cmp #kidx
 bne @4
;   vt = t;
 lda storext
 sta zvt
;   if (pend && (vk == CST || vk == MEM)) { pend = 0; e(" tay\n lda %o"); }
 lda zpend
 beq @2
 lda zvk
 cmp #kcst
 beq @1
 lda zvk
 cmp #kmem
 bne @2
@1 lda #0
 sta zpend
 jsr rstr
 .text " tay",13," lda %o",0
 jsr ze
 jmp @3
;   else { load(); e(" jsr rp1\n tay\n txa"); }
@2 jsr zload
 jsr rstr
 .text " jsr rp1",13," tay",13," txa",0
 jsr ze
;   c = 0;
@3 lda #0
 sta storexc
 jmp @5
; else {
;   load();
@4 jsr zload
;   c = cflag;
 lda zcflag
 sta storexc
; vk = ACC;
@5 lda #kacc
 sta zvk
; if (k == MEM || k == IDX) {
 lda storexk
 cmp #kmem
 beq @6
 lda storexk
 cmp #kidx
 jne @12
;   vs = s;
@6 ldax storexs
 stax zvs
;   vv = v;
 ldax storexv
 stax zvv
;   if (k == IDX) e(" sta %m,y");
 lda storexk
 cmp #kidx
 bne @7
 jsr rstr
 .text " sta %m,y",0
 jsr ze
 jmp @17
;   else {
;     if (z > 2) e1(" jsr wst%n\n .word %m", z);
@7 lda storexz
 cmp #3
 bcc @8
 jsr rstr
 .text " jsr wst%n",13," .word %m",0
 phax
 lda storexz
 ldx #0
 jsr ze1
 jmp @11
;     else if (z == 2) e(" sta %m\n stx %h");
@8 lda storexz
 cmp #2
 bne @9
 jsr rstr
 .text " sta %m",13," stx %h",0
 jsr ze
 jmp @10
;     else e(" sta %m");
@9 jsr rstr
 .text " sta %m",0
 jsr ze
@10
;     vk = MEM;
@11 lda #kmem
 sta zvk
 jmp @17
; else if (z > 2) e1(" jsr wsi%n", z);
@12 lda storexz
 cmp #3
 bcc @13
 jsr rstr
 .text " jsr wsi%n",0
 phax
 lda storexz
 ldx #0
 jsr ze1
 jmp @16
; else e(z == 1 ? " jsr rstb" : " jsr rstw");
@13 lda storexz
 cmp #1
 bne @14
 jsr rstr
 .text " jsr rstb",0
 jmp @15
@14 jsr rstr
 .text " jsr rstw",0
@15 jsr ze
@16
; vt = t;
@17 lda storext
 sta zvt
; note = 0;
 lda #0
 sta znote
; cflag = c;
 lda storexc
 sta zcflag
 jsr rrest
 .word storexk
 .byte 10
@18 jsr rsave
 .word storexk
 .byte 10
; ----------------------------------
; x++ and x--
; void postinc(u8 d)
zpostinc
 jsr @20
 sta postincxd
; unidx();
 jsr zunidx
; note = 0;
 lda #0
 sta znote
; t = vt;
 lda zvt
 sta postincxt
; z = (u8)sizeoft(t);
 jsr zsizeoft
 sta postincxz
; n = 1;
 ldaxi 1
 stax postincxn
; if (t >= PTR) n = sizeoft(t - PTR);
 lda postincxt
 cmp #kptr
 bcc @1
 lda postincxt
 sec
 sbc #kptr
 jsr zsizeoft
 stax postincxn
; if (d == DEC) n = 0 - n;
@1 lda postincxd
 cmp #kdec
 bne @2
 ldaxi 0
 jsr rsubm
 .word postincxn
 stax postincxn
; u = vctx && (tok == ';' || tok == ')');
@2 lda zvctx
 beq @4
 lda ztok
 cmp #59
 beq @3
 lda ztok
 cmp #')'
 bne @4
@3 lda #1
 .byte $2c
@4 lda #0
 sta postincxu
; if (vk != MEM && vk != IND) error("not a variable");
 lda zvk
 cmp #kmem
 beq @5
 lda zvk
 cmp #kind
 beq @5
 jsr rstr
 .text "not a variable",0
 jsr zerror
 jmp @19
; else if (z > 2) {
@5 lda postincxz
 cmp #3
 bcc @8
;   wide = 1;
 lda #1
 sta zwide
;   if (vk == IND) settle();
 lda zvk
 cmp #kind
 bne @6
 jsr zsettle
 jmp @7
;   else e(" lda #<%m\n ldx #>%m");
@6 jsr rstr
 .text " lda #<%m",13," ldx #>%m",0
 jsr ze
;   e1(" jsr wpp%n", z);
@7 jsr rstr
 .text " jsr wpp%n",0
 phax
 lda postincxz
 ldx #0
 jsr ze1
;   os(" .word "); onl(n);
 jsr rstr
 .text " .word ",0
 jsr zos
 ldax postincxn
 jsr zonl
 jmp @18
; else if (vk == MEM) {
@8 lda zvk
 cmp #kmem
 jne @14
;   if (u == 0) load();
 lda postincxu
 bne @9
 jsr zload
;   if (z == 1) e(d == INC ? " inc %m" : " dec %m");
@9 lda postincxz
 cmp #1
 bne @12
 lda postincxd
 cmp #kinc
 bne @10
 jsr rstr
 .text " inc %m",0
 jmp @11
@10 jsr rstr
 .text " dec %m",0
@11 jsr ze
 jmp @17
;   else if (n == 1) e(" inc %m\n bne *+5\n inc %h");
@12 ldax postincxn
 jsr rucmc
 .word 1
 bne @13
 jsr rstr
 .text " inc %m",13," bne *+5",13," inc %h",0
 jsr ze
 jmp @17
;   else e1(" jsr rincm\n .word %m,%n", n);
@13 jsr rstr
 .text " jsr rincm",13," .word %m,%n",0
 phax
 ldax postincxn
 jsr ze1
 jmp @17
; else {
;   settle();
@14 jsr zsettle
;   e1(z == 1 ? " jsr rpib\n .word %n" : " jsr rpiw\n .word %n", n);
 lda postincxz
 cmp #1
 bne @15
 jsr rstr
 .text " jsr rpib",13," .word %n",0
 jmp @16
@15 jsr rstr
 .text " jsr rpiw",13," .word %n",0
@16 phax
 ldax postincxn
 jsr ze1
@17
@18
; vk = ACC;
@19 lda #kacc
 sta zvk
; vt = t;
 lda postincxt
 sta zvt
 jsr rrest
 .word postincxd
 .byte 7
@20 jsr rsave
 .word postincxd
 .byte 7
; ----------------------------------
; an lvalue is current: carry out  op= right side
; void assignto(u8 o)
zassignto
 jsr @12
 sta assigntoxo
; vctx = 0;
 lda #0
 sta zvctx
; if (o) unidx();
 lda assigntoxo
 beq @1
 jsr zunidx
; k = vk;
@1 lda zvk
 sta assigntoxk
; t = vt;
 lda zvt
 sta assigntoxt
; s = vs;
 ldax zvs
 stax assigntoxs
; v = vv;
 ldax zvv
 stax assigntoxv
; if (k != MEM && k != IND && k != IDX) error("cannot assign to this");
 lda assigntoxk
 cmp #kmem
 beq @2
 lda assigntoxk
 cmp #kind
 beq @2
 lda assigntoxk
 cmp #kidx
 beq @2
 jsr rstr
 .text "cannot assign to this",0
 jsr zerror
; if (k == IND) { settle(); pend = 1; }
@2 lda assigntoxk
 cmp #kind
 bne @3
 jsr zsettle
 lda #1
 sta zpend
; if (k == IDX) pend = 2;
@3 lda assigntoxk
 cmp #kidx
 bne @4
 lda #2
 sta zpend
; if (o) {
@4 lda assigntoxo
 jeq @10
;   if (k == IND) { pend = 0; e(" jsr rdup"); }
 lda assigntoxk
 cmp #kind
 bne @5
 lda #0
 sta zpend
 jsr rstr
 .text " jsr rdup",0
 jsr ze
;   load();
@5 jsr zload
;   pend = pcode(t);
 lda assigntoxt
 jsr zpcode
 sta zpend
;   assign();
 jsr zassign
;   if (t < PTR && o != SHL && o != SHR) {
 lda assigntoxt
 cmp #kptr
 bcs @9
 lda assigntoxo
 cmp #kshl
 beq @9
 lda assigntoxo
 cmp #kshr
 beq @9
;     if (vk == CST && vt == LIT && cneg && o >= AND) ;
 lda zvk
 cmp #kcst
 bne @6
 lda zvt
 cmp #klit
 bne @6
 lda zcneg
 beq @6
 lda assigntoxo
 cmp #kand
 bcs @7
;     else check(t);
@6 lda assigntoxt
 jsr zcheck
;     if (vk == CST) vt = LIT;
@7 lda zvk
 cmp #kcst
 bne @8
 lda #klit
 sta zvt
@8
;   mulm = 2;
@9 lda #2
 sta zmulm
;   lnote = 0;
 lda #0
 sta zlnote
;   apply(o, ACC, t);
 lda assigntoxo
 phax
 lda #kacc
 phax
 lda assigntoxt
 jsr zapply
 jmp @11
; else {
;   assign();
@10 jsr zassign
;   check(t);
 lda assigntoxt
 jsr zcheck
;   conv(t);
 lda assigntoxt
 jsr zconv
; store(k, t, s, v);
@11 lda assigntoxk
 phax
 lda assigntoxt
 phax
 ldax assigntoxs
 phax
 ldax assigntoxv
 jsr zstore
 jsr rrest
 .word assigntoxo
 .byte 8
@12 jsr rsave
 .word assigntoxo
 .byte 8
; ----------------------------------
; ++x and --x, d is the token
; void preinc(u8 d)
zpreinc
 jsr @11
 sta preincxd
; unidx();
 jsr zunidx
; k = vk;
 lda zvk
 sta preincxk
; t = vt;
 lda zvt
 sta preincxt
; s = vs;
 ldax zvs
 stax preincxs
; if (k == MEM && t < PTR && (t < U16 || d == INC && t <= S16)) {
 lda preincxk
 cmp #kmem
 jne @5
 lda preincxt
 cmp #kptr
 bcs @5
 lda preincxt
 cmp #ku16
 bcc @1
 lda preincxd
 cmp #kinc
 bne @5
 lda preincxt
 cmp #5
 bcs @5
;   if (t >= U16) e(" inc %m\n bne *+5\n inc %h");
@1 lda preincxt
 cmp #ku16
 bcc @2
 jsr rstr
 .text " inc %m",13," bne *+5",13," inc %h",0
 jsr ze
 jmp @10
;   else e(d == INC ? " inc %m" : " dec %m");
@2 lda preincxd
 cmp #kinc
 bne @3
 jsr rstr
 .text " inc %m",0
 jmp @4
@3 jsr rstr
 .text " dec %m",0
@4 jsr ze
;   return;
 jmp @10
; if (k != MEM && k != IND) error("not a variable");
@5 lda preincxk
 cmp #kmem
 beq @6
 lda preincxk
 cmp #kind
 beq @6
 jsr rstr
 .text "not a variable",0
 jsr zerror
; if (k == IND) { settle(); e(" jsr rdup"); }
@6 lda preincxk
 cmp #kind
 bne @7
 jsr zsettle
 jsr rstr
 .text " jsr rdup",0
 jsr ze
; v = vv;
@7 ldax zvv
 stax preincxv
; load();
 jsr zload
; pend = pcode(t);
 lda preincxt
 jsr zpcode
 sta zpend
; vk = CST;
 lda #kcst
 sta zvk
; vt = LIT;
 lda #klit
 sta zvt
; cv = 1;
 jsr wlc8
 .word 1,0,0,0
 jsr wst8
 .word zcv
; cneg = 0;
 lda #0
 sta zcneg
; lnote = 0;
 lda #0
 sta zlnote
; apply(d == INC ? ADD : SUB, ACC, t);
 lda preincxd
 cmp #kinc
 bne @8
 lda #kadd
 jmp @9
@8 lda #ksub
@9 phax
 lda #kacc
 phax
 lda preincxt
 jsr zapply
; store(k, t, s, v);
 lda preincxk
 phax
 lda preincxt
 phax
 ldax preincxs
 phax
 ldax preincxv
 jsr zstore
@10 jsr rrest
 .word preincxd
 .byte 8
@11 jsr rsave
 .word preincxd
 .byte 8
