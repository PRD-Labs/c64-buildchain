; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: expressions
; ----------------------------------
; ------------------------------------------------ expressions
; u8 istype()
zistype
; return tok >= KVOID && tok <= KCONST;
 lda ztok
 cmp #kkvoid
 bcc @1
 lda ztok
 cmp #176
 bcs @1
 lda #1
 .byte $2c
@1 lda #0
 rts
; ----------------------------------
; u8 basetype()
zbasetype
 jsr @19
; isstat = 0;
 lda #0
 sta zisstat
; while (tok == KSTATIC || tok == KEXTERN || tok == KCONST) {
@1 lda ztok
 cmp #kkstatic
 beq @2
 lda ztok
 cmp #kkextern
 beq @2
 lda ztok
 cmp #kkconst
 bne @5
;   if (tok == KEXTERN) isext = FEXT;
@2 lda ztok
 cmp #kkextern
 bne @3
 lda #kfext
 sta zisext
;   if (tok == KSTATIC) isstat = 1;
@3 lda ztok
 cmp #kkstatic
 bne @4
 lda #1
 sta zisstat
;   next();
@4 jsr znext
 jmp @1
; if (tok == KSTRUCT) {
@5 lda ztok
 cmp #kkstruct
 jne @9
;   next();
 jsr znext
;   s = find(1);
 lda #1
 jsr zfind
 stax basetypexs
;   if (s == 0) {
 jsr rucmc
 .word 0
 bne @7
;     if (++nstruct == LIT) fatal("too many structs");
 inc znstruct
 lda znstruct
 cmp #klit
 bne @6
 jsr rstr
 .text "too many structs",0
 jsr zfatal
;     s = add(CTAG, 0, nstruct, 1);
@6 lda #kctag
 phax
 lda #0
 phax
 lda znstruct
 ldx #0
 phax
 lda #1
 jsr zadd
 stax basetypexs
;   t = (u8)sval[s];
@7 ldax basetypexs
 jsr rplu2
 .word zsval
 jsr rldb
 sta basetypext
;   next();
 jsr znext
;   if (tok == '{') structdef(t);
 lda ztok
 cmp #123
 bne @8
 lda basetypext
 jsr zstructdef
;   return t;
@8 lda basetypext
 jmp @18
; t = S16;
@9 lda #ks16
 sta basetypext
; if (tok >= KVOID && tok <= KS64) t = tok - KVOID;
 lda ztok
 cmp #kkvoid
 bcc @10
 lda ztok
 cmp #169
 bcs @10
 lda ztok
 sec
 sbc #kkvoid
 sta basetypext
 jmp @17
; else if (tok == KCHAR) t = U8;
@10 lda ztok
 cmp #kkchar
 bne @11
 lda #ku8
 sta basetypext
 jmp @16
; else if (tok == KUNS) {
@11 lda ztok
 cmp #kkuns
 bne @13
;   t = U16;
 lda #ku16
 sta basetypext
;   next();
 jsr znext
;   if (tok == KCHAR) t = U8;
 lda ztok
 cmp #kkchar
 bne @12
 lda #ku8
 sta basetypext
 jmp @15
;   else if (tok != KINT) return t;
@12 lda ztok
 cmp #kkint
 beq @15
 lda basetypext
 jmp @18
; else if (tok != KINT) error("type expected");
@13 lda ztok
 cmp #kkint
 beq @14
 jsr rstr
 .text "type expected",0
 jsr zerror
@14
@15
@16
; next();
@17 jsr znext
; return t;
 lda basetypext
@18 jsr rrest
 .word basetypext
 .byte 3
@19 jsr rsave
 .word basetypext
 .byte 3
; ----------------------------------
; u8 stars(u8 t)
zstars
 jsr @3
 sta starsxt
; while (accept(OPR + MUL)) t += PTR;
@1 lda #129
 jsr zaccept
 tay
 beq @2
 lda starsxt
 clc
 adc #kptr
 sta starsxt
 jmp @1
; return t;
@2 lda starsxt
 jsr rrest
 .word starsxt
 .byte 2
@3 jsr rsave
 .word starsxt
 .byte 2
; ----------------------------------
; a member of the struct type t of the current value
; void member(u8 t)
zmember
 jsr @6
 sta memberxt
; if (tok != ID || t <= S64 || t >= PTR) { error("member expected"); next(); return; }
 lda ztok
 cmp #kid
 bne @1
 lda memberxt
 cmp #9
 bcc @1
 lda memberxt
 cmp #kptr
 bcc @2
@1 jsr rstr
 .text "member expected",0
 jsr zerror
 jsr znext
 jmp @5
; s = find(t);
@2 lda memberxt
 jsr zfind
 stax memberxs
; if (s == 0) { error("no such member"); next(); return; }
 jsr rucmc
 .word 0
 bne @3
 jsr rstr
 .text "no such member",0
 jsr zerror
 jsr znext
 jmp @5
; next();
@3 jsr znext
; note = 0;
 lda #0
 sta znote
; vv += sval[s];
 ldax zvv
 phax
 ldax memberxs
 jsr rplu2
 .word zsval
 jsr rldw
 jsr radds
 stax zvv
; vt = stype[s];
 ldax memberxs
 jsr rplus
 .word zstype
 jsr rldb
 sta zvt
; arr = sdim[s];
 ldax memberxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stax zarr
; if (arr) {
 lda zarr
 ora zarr+1
 beq @5
;   vt += PTR;
 lda zvt
 clc
 adc #kptr
 sta zvt
;   if (vk == MEM) vk = ADR;
 lda zvk
 cmp #kmem
 bne @4
 lda #kadr
 sta zvk
 jmp @5
;   else { settle(); vk = ACC; }
@4 jsr zsettle
 lda #kacc
 sta zvk
@5 jsr rrest
 .word memberxt
 .byte 4
@6 jsr rsave
 .word memberxt
 .byte 4
; ----------------------------------
; void call(u16 f)
zcall
 jsr @13
 stax callxf
; s = vs;
 ldax zvs
 stax callxs
; n = 0;
 lda #0
 sta callxn
; t = 0;
 lda #0
 sta callxt
; d = (u8)sval[f];
 ldax callxf
 jsr rplu2
 .word zsval
 jsr rldb
 sta callxd
; if (tok != ')') {
 lda ztok
 cmp #')'
 jeq @6
;   do {
;     vctx = 0;
@1 lda #0
 sta zvctx
;     assign();
 jsr zassign
;     t = U8;
 lda #ku8
 sta callxt
;     if (n < sdim[f]) t = ptype[fpar[d] + n];
 lda callxn
 pha
 ldax callxf
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rp1u
 jsr rucmt
 bcs @2
 lda callxd
 ldx #0
 jsr rplu2
 .word zfpar
 jsr rldw
 jsr raddb
 .word callxn
 jsr rplus
 .word zptype
 jsr rldb
 sta callxt
;     check(t);
@2 lda callxt
 jsr zcheck
;     conv(t);
 lda callxt
 jsr zconv
;     load();
 jsr zload
;     n++;
 inc callxn
;     if (sizeoft(t) > 2) pend = pcode(t);
 lda callxt
 jsr zsizeoft
 jsr rurcc
 .word 2
 bcs @3
 lda callxt
 jsr zpcode
 sta zpend
 jmp @5
;     else if (tok == ',') pend = 1;
@3 lda ztok
 cmp #44
 bne @4
 lda #1
 sta zpend
@4
@5 lda #44
 jsr zaccept
 tay
 jne @1
;   } while (accept(','));
; need(')');
@6 lda #')'
 jsr zneed
; if (n != sdim[f]) error("wrong number of arguments");
 lda callxn
 pha
 ldax callxf
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rp1u
 jsr rucmt
 beq @7
 jsr rstr
 .text "wrong number of arguments",0
 jsr zerror
; vs = s;
@7 ldax callxs
 stax zvs
; vv = 0;
 ldaxi 0
 stax zvv
; e(" jsr %m");
 jsr rstr
 .text " jsr %m",0
 jsr ze
; if (mute == 0) {
 lda zmute
 jne @12
;   sflag[f] |= FUSED;
 ldax callxf
 jsr rplus
 .word zsflag
 jsr rdup
 jsr rldb
 ora #kfused
 jsr rstb
;   /* remember who calls whom, once */
;   s = fedge;
 ldax zfedge
 stax callxs
;   ecall[nedge] = curfn;
 ldax znedge
 jsr rplus
 .word zecall
 phax
 lda zcurfn
 jsr rstb
;   edest[nedge] = d;
 ldax znedge
 jsr rplus
 .word zedest
 phax
 lda callxd
 jsr rstb
;   while (edest[s] != d) s++;
@8 ldax callxs
 jsr rplus
 .word zedest
 jsr rldb
 cmp callxd
 beq @9
 incw callxs
 jmp @8
;   if (s == nedge) nedge++;
@9 ldax callxs
 jsr rucmm
 .word znedge
 bne @10
 incw znedge
;   if (nedge == MAXEDGE) fatal("too many calls");
@10 ldax znedge
 jsr rucmc
 .word kmaxedge
 bne @11
 jsr rstr
 .text "too many calls",0
 jsr zfatal
@11
; vk = ACC;
@12 lda #kacc
 sta zvk
; vt = stype[f];
 ldax callxf
 jsr rplus
 .word zstype
 jsr rldb
 sta zvt
; note = 0;
 lda #0
 sta znote
; arr = 0;
 ldaxi 0
 stax zarr
 jsr rrest
 .word callxf
 .byte 7
@13 jsr rsave
 .word callxf
 .byte 7
; ----------------------------------
; void index()
zindex
 jsr @15
; k = vk;
 lda zvk
 sta indexxk
; t = vt;
 lda zvt
 sta indexxt
; s = vs;
 ldax zvs
 stax indexxs
; v = vv;
 ldax zvv
 stax indexxv
; if (t < PTR) error("not an array");
 lda indexxt
 cmp #kptr
 bcs @1
 jsr rstr
 .text "not an array",0
 jsr zerror
; t -= PTR;
@1 lda indexxt
 sec
 sbc #kptr
 sta indexxt
; z = sizeoft(t);
 jsr zsizeoft
 stax indexxz
; if (k != ADR) { load(); pend = 1; }
 lda indexxk
 cmp #kadr
 beq @2
 jsr zload
 lda #1
 sta zpend
; expr();
@2 jsr zexpr
; need(']');
 lda #']'
 jsr zneed
; if (vk == CST) {
 lda zvk
 cmp #kcst
 bne @4
;   vv = (u16)((u16)cv * z);
 ldax zcv
 jsr rmulm
 .word indexxz
 stax zvv
;   if (k == ADR) { vv += v; vs = s; vk = MEM; }
 lda indexxk
 cmp #kadr
 bne @3
 ldax zvv
 jsr raddm
 .word indexxv
 stax zvv
 ldax indexxs
 stax zvs
 lda #kmem
 sta zvk
 jmp @14
;   else { pend = 0; vk = IND; }
@3 lda #0
 sta zpend
 lda #kind
 sta zvk
 jmp @14
; else if (k == ADR) {
@4 lda indexxk
 cmp #kadr
 jne @12
;   if (note == SUM && sizeoft(vt) == 1) sumerr();
 lda znote
 cmp #ksum
 bne @5
 lda zvt
 jsr zsizeoft
 jsr rucmc
 .word 1
 bne @5
 jsr zsumerr
;   if (z == 1 && vt == U8) {
@5 ldax indexxz
 jsr rucmc
 .word 1
 bne @6
 lda zvt
 cmp #ku8
 bne @6
;     load();
 jsr zload
;     vk = IDX;
 lda #kidx
 sta zvk
 jmp @9
;   else {
;     if (sizeoft(vt) > 2) badtypes(vt, U16, "needs a cast");
@6 lda zvt
 jsr zsizeoft
 jsr rurcc
 .word 2
 bcs @7
 lda zvt
 phax
 lda #ku16
 phax
 jsr rstr
 .text "needs a cast",0
 jsr zbadtypes
;     conv(U16);
@7 lda #ku16
 jsr zconv
;     if (z != 2) scale(z);
 ldax indexxz
 jsr rucmc
 .word 2
 beq @8
 ldax indexxz
 jsr zscale
;     load();
@8 jsr zload
;     vk = IND;
 lda #kind
 sta zvk
;   vs = s;
@9 ldax indexxs
 stax zvs
;   vv = v;
 ldax indexxv
 stax zvv
;   if (vk == IND) { e(z == 2 ? " jsr rplu2\n .word %m" : " jsr rplus\n .word %m"); vv = 0; }
 lda zvk
 cmp #kind
 jne @13
 ldax indexxz
 jsr rucmc
 .word 2
 bne @10
 jsr rstr
 .text " jsr rplu2",13," .word %m",0
 jmp @11
@10 jsr rstr
 .text " jsr rplus",13," .word %m",0
@11 jsr ze
 ldaxi 0
 stax zvv
 jmp @13
; else {
;   lnote = 0;
@12 lda #0
 sta zlnote
;   apply(ADD, ACC, t + PTR);
 lda #kadd
 phax
 lda #kacc
 phax
 lda indexxt
 clc
 adc #kptr
 jsr zapply
;   vk = IND;
 lda #kind
 sta zvk
;   vv = 0;
 ldaxi 0
 stax zvv
@13
; vt = t;
@14 lda indexxt
 sta zvt
; note = 0;
 lda #0
 sta znote
; arr = 0;
 ldaxi 0
 stax zarr
 jsr rrest
 .word indexxk
 .byte 8
@15 jsr rsave
 .word indexxk
 .byte 8
; ----------------------------------
; void primary()
zprimary
 jsr @17
; note = 0;
 lda #0
 sta znote
; arr = 0;
 ldaxi 0
 stax zarr
; if (tok == NUM) {
 lda ztok
 cmp #knum
 bne @1
;   vk = CST;
 lda #kcst
 sta zvk
;   vt = LIT;
 lda #klit
 sta zvt
;   cv = tnum;
 jsr wld8
 .word ztnum
 jsr wst8
 .word zcv
;   cneg = tneg;
 lda ztneg
 sta zcneg
;   next();
 jsr znext
;   return;
 jmp @16
; if (tok == STR) {
@1 lda ztok
 cmp #kstr
 bne @2
;   e(" jsr rstr");
 jsr rstr
 .text " jsr rstr",0
 jsr ze
;   arr = textout();
 jsr ztextout
 ldx #0
 stax zarr
;   next();
 jsr znext
;   vk = ACC;
 lda #kacc
 sta zvk
;   vt = U8 + PTR;
 lda #33
 sta zvt
;   return;
 jmp @16
; if (tok == KCARRY || tok == KOVER) {
@2 lda ztok
 cmp #kkcarry
 beq @3
 lda ztok
 cmp #kkover
 jne @10
;   vk = FLG;
@3 lda #kflg
 sta zvk
;   vv = 2;
 ldaxi 2
 stax zvv
;   vt = U8;
 lda #ku8
 sta zvt
;   if (tok == KCARRY) {
 lda ztok
 cmp #kkcarry
 bne @6
;     if (cflag == 0 || cflag > 2) error("no carry here");
 lda zcflag
 beq @4
 lda zcflag
 cmp #3
 bcc @5
@4 jsr rstr
 .text "no carry here",0
 jsr zerror
;     if (cflag == 2) vv = 3;
@5 lda zcflag
 cmp #2
 bne @9
 ldaxi 3
 stax zvv
 jmp @9
;   else {
;     if (cflag < 3) error("no overflow here");
@6 lda zcflag
 cmp #3
 bcs @7
 jsr rstr
 .text "no overflow here",0
 jsr zerror
;     if (cflag == 3) vv = 4;
@7 lda zcflag
 cmp #3
 bne @8
 ldaxi 4
 stax zvv
@8
;   next();
@9 jsr znext
;   return;
 jmp @16
; if (tok != ID) {
@10 lda ztok
 cmp #kid
 beq @11
;   error("expression expected");
 jsr rstr
 .text "expression expected",0
 jsr zerror
;   vk = CST;
 lda #kcst
 sta zvk
;   cv = 0;
 jsr wlc8
 .word 0,0,0,0
 jsr wst8
 .word zcv
;   cneg = 0;
 lda #0
 sta zcneg
;   vt = LIT;
 lda #klit
 sta zvt
;   next();
 jsr znext
;   return;
 jmp @16
; s = find(0);
@11 lda #0
 jsr zfind
 stax primaryxs
; if (s == 0) {
 jsr rucmc
 .word 0
 bne @12
;   error("not declared");
 jsr rstr
 .text "not declared",0
 jsr zerror
;   s = add(CGLO, S16, 0, 0);
 lda #kcglo
 phax
 lda #ks16
 phax
 ldaxi 0
 phax
 lda #0
 jsr zadd
 stax primaryxs
; next();
@12 jsr znext
; vs = s;
 ldax primaryxs
 stax zvs
; vv = 0;
 ldaxi 0
 stax zvv
; vt = stype[s];
 ldax primaryxs
 jsr rplus
 .word zstype
 jsr rldb
 sta zvt
; vk = MEM;
 lda #kmem
 sta zvk
; if (sclass[s] == CFUN) {
 ldax primaryxs
 jsr rplus
 .word zsclass
 jsr rldb
 cmp #kcfun
 bne @14
;   if (accept('(')) call(s);
 lda #'('
 jsr zaccept
 tay
 beq @13
 ldax primaryxs
 jsr zcall
 jmp @15
;   else { vk = ADR; vt = PTR; if (mute == 0) sflag[s] |= FUSED; }
@13 lda #kadr
 sta zvk
 lda #kptr
 sta zvt
 lda zmute
 bne @15
 ldax primaryxs
 jsr rplus
 .word zsflag
 jsr rdup
 jsr rldb
 ora #kfused
 jsr rstb
 jmp @16
; else if (sdim[s]) { vk = ADR; vt += PTR; arr = sdim[s]; }
@14 ldax primaryxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stx rt
 ora rt
 beq @16
 lda #kadr
 sta zvk
 lda zvt
 clc
 adc #kptr
 sta zvt
 ldax primaryxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stax zarr
@15
@16 jsr rrest
 .word primaryxs
 .byte 2
@17 jsr rsave
 .word primaryxs
 .byte 2
; ----------------------------------
; void postops()
zpostops
; while (1) {
;   if (accept('[')) { vctx = 0; index(); }
@1 lda #'['
 jsr zaccept
 tay
 beq @2
 lda #0
 sta zvctx
 jsr zindex
 jmp @1
;   else if (accept('.')) member(vt);
@2 lda #'.'
 jsr zaccept
 tay
 beq @3
 lda zvt
 jsr zmember
 jmp @1
;   else if (accept(ARROW)) {
@3 lda #karrow
 jsr zaccept
 tay
 beq @7
;     if (vk == ADR) vk = MEM;
 lda zvk
 cmp #kadr
 bne @4
 lda #kmem
 sta zvk
 jmp @5
;     else { load(); vk = IND; vv = 0; }
@4 jsr zload
 lda #kind
 sta zvk
 ldaxi 0
 stax zvv
;     if (vt < PTR) error("not a pointer");
@5 lda zvt
 cmp #kptr
 bcs @6
 jsr rstr
 .text "not a pointer",0
 jsr zerror
;     vt -= PTR;
@6 lda zvt
 sec
 sbc #kptr
 sta zvt
;     member(vt);
 jsr zmember
 jmp @1
;   else if (accept(INC)) postinc(INC);
@7 lda #kinc
 jsr zaccept
 tay
 beq @8
 lda #kinc
 jsr zpostinc
 jmp @1
;   else if (accept(DEC)) postinc(DEC);
@8 lda #kdec
 jsr zaccept
 tay
 beq @9
 lda #kdec
 jsr zpostinc
 jmp @1
;   else return;
@9 rts
; ----------------------------------
; - and ~
; void negate(u8 t)
znegate
 jsr @15
 sta negatext
; if (vk == CST) {
 lda zvk
 cmp #kcst
 bne @3
;   if (t == '~') { cv = ~cv; cneg ^= 1; }
 lda negatext
 cmp #126
 bne @1
 jsr wld8
 .word zcv
 jsr qnot
 jsr wst8
 .word zcv
 lda zcneg
 eor #1
 sta zcneg
 jmp @2
;   else { z = vt; lcv = 0; lneg = 0; fold(SUB); vt = z; }
@1 lda zvt
 sta negatexz
 jsr wlc8
 .word 0,0,0,0
 jsr wst8
 .word zlcv
 lda #0
 sta zlneg
 lda #ksub
 jsr zfold
 lda negatexz
 sta zvt
;   if (vt != LIT) trunc(vt);
@2 lda zvt
 cmp #klit
 jeq @14
 lda zvt
 jsr ztrunc
;   return;
 jmp @14
; if (vt == 0 || vt > S64) badtypes(vt, S16, "do not mix");
@3 lda zvt
 beq @4
 lda zvt
 cmp #9
 bcc @5
@4 lda zvt
 phax
 lda #ks16
 phax
 jsr rstr
 .text "do not mix",0
 jsr zbadtypes
 jmp @7
; else if (t != '~' && (vt & 1)) error("cast to a signed type first");
@5 lda negatext
 cmp #126
 beq @6
 lda zvt
 and #1
 tay
 beq @6
 jsr rstr
 .text "cast to a signed type first",0
 jsr zerror
@6
; load();
@7 jsr zload
; z = (u8)sizeoft(vt);
 lda zvt
 jsr zsizeoft
 sta negatexz
; if (z == 1) e(t == '~' ? " eor #255" : " eor #255\n clc\n adc #1");
 cmp #1
 bne @10
 lda negatext
 cmp #126
 bne @8
 jsr rstr
 .text " eor #255",0
 jmp @9
@8 jsr rstr
 .text " eor #255",13," clc",13," adc #1",0
@9 jsr ze
 jmp @13
; else { math(z, t == '~' ? HNOT : HNEG); e(""); }
@10 lda negatexz
 phax
 lda negatext
 cmp #126
 bne @11
 lda #khnot
 jmp @12
@11 lda #khneg
@12 jsr zmath
 jsr rstr
 .text 0
 jsr ze
; if (note != SUM) note = 0;
@13 lda znote
 cmp #ksum
 beq @14
 lda #0
 sta znote
@14 jsr rrest
 .word negatext
 .byte 3
@15 jsr rsave
 .word negatext
 .byte 3
; ----------------------------------
; after the word sizeof: a type in brackets, or any value. that is read as
; always, but nothing is written or called
; u16 sizeofst()
zsizeofst
 jsr @8
; p = pend;
 lda zpend
 sta sizeofstxp
; w = wide;
 lda zwide
 sta sizeofstxw
; f = cflag;
 lda zcflag
 sta sizeofstxf
; m = mute;
 lda zmute
 sta sizeofstxm
; pend = 0;
 lda #0
 sta zpend
; mute = 1;
 lda #1
 sta zmute
; vctx = 0;
 lda #0
 sta zvctx
; if (accept('(')) {
 lda #'('
 jsr zaccept
 tay
 beq @2
;   if (istype()) {
 jsr zistype
 tay
 beq @1
;     n = sizeoft(stars(basetype()));
 jsr zbasetype
 jsr zstars
 jsr zsizeoft
 stax sizeofstxn
;     need(')');
 lda #')'
 jsr zneed
;     pend = p;
 lda sizeofstxp
 sta zpend
;     mute = m;
 lda sizeofstxm
 sta zmute
;     return n;
 ldax sizeofstxn
 jmp @7
;   expr();
@1 jsr zexpr
;   need(')');
 lda #')'
 jsr zneed
;   postops();
 jsr zpostops
 jmp @3
; else unary();
@2 jsr zunary
; if (vt == LIT) vt = lit(LIT);
@3 lda zvt
 cmp #klit
 bne @4
 lda #klit
 jsr zlit
 sta zvt
; n = arr ? (u16)(sizeoft(vt - PTR) * arr) : sizeoft(vt);
@4 lda zarr
 ora zarr+1
 beq @5
 lda zvt
 sec
 sbc #kptr
 jsr zsizeoft
 jsr rmulm
 .word zarr
 jmp @6
@5 lda zvt
 jsr zsizeoft
@6 stax sizeofstxn
; pend = p;
 lda sizeofstxp
 sta zpend
; cflag = f;
 lda sizeofstxf
 sta zcflag
; wide = w;
 lda sizeofstxw
 sta zwide
; mute = m;
 lda sizeofstxm
 sta zmute
; return n;
 ldax sizeofstxn
@7 jsr rrest
 .word sizeofstxp
 .byte 6
@8 jsr rsave
 .word sizeofstxp
 .byte 6
; ----------------------------------
; void unary()
zunary
 jsr @32
; t = tok;
 lda ztok
 sta unaryxt
; if (t == '!') {
 cmp #'!'
 jne @4
;   vctx = 0;
 lda #0
 sta zvctx
;   next();
 jsr znext
;   unary();
 jsr zunary
;   truth();
 jsr ztruth
;   if (vk == CST) { cv = vv == 0; cneg = 0; vt = LIT; return; }
 lda zvk
 cmp #kcst
 bne @1
 ldax zvv
 jsr rucmc
 .word 0
 jsr rflg0
 ldx #0
 jsr wexu
 jsr wst8
 .word zcv
 lda #0
 sta zcneg
 lda #klit
 sta zvt
 jmp @31
;   if (vk == FLG) vv ^= 1;
@1 lda zvk
 cmp #kflg
 bne @2
 ldax zvv
 jsr rxorc
 .word 1
 stax zvv
 jmp @3
;   else { l = newlab(); jump(l); place(vv); vv = l; }
@2 jsr znewlab
 stax unaryxl
 jsr zjump
 ldax zvv
 jsr zplace
 ldax unaryxl
 stax zvv
;   vt = U8;
@3 lda #ku8
 sta zvt
;   note = 0;
 lda #0
 sta znote
 jmp @30
; else if (t == OPR + SUB || t == '~') {
@4 lda unaryxt
 cmp #133
 beq @5
 lda unaryxt
 cmp #126
 bne @6
;   vctx = 0;
@5 lda #0
 sta zvctx
;   next();
 jsr znext
;   unary();
 jsr zunary
;   negate(t);
 lda unaryxt
 jsr znegate
 jmp @29
; else if (t == OPR + MUL) {
@6 lda unaryxt
 cmp #129
 bne @10
;   vctx = 0;
 lda #0
 sta zvctx
;   next();
 jsr znext
;   unary();
 jsr zunary
;   if (vt < PTR) error("not a pointer");
 lda zvt
 cmp #kptr
 bcs @7
 jsr rstr
 .text "not a pointer",0
 jsr zerror
;   if (vk == ADR) vk = MEM;
@7 lda zvk
 cmp #kadr
 bne @8
 lda #kmem
 sta zvk
 jmp @9
;   else { load(); vk = IND; vv = 0; }
@8 jsr zload
 lda #kind
 sta zvk
 ldaxi 0
 stax zvv
;   vt -= PTR;
@9 lda zvt
 sec
 sbc #kptr
 sta zvt
;   note = 0;
 lda #0
 sta znote
 jmp @28
; else if (t == OPR + AND) {
@10 lda unaryxt
 cmp #142
 bne @16
;   vctx = 0;
 lda #0
 sta zvctx
;   next();
 jsr znext
;   unary();
 jsr zunary
;   if (vk == ADR) { arr = 0; return; }
 lda zvk
 cmp #kadr
 bne @11
 ldaxi 0
 stax zarr
 jmp @31
;   unidx();
@11 jsr zunidx
;   if (vk == MEM) vk = ADR;
 lda zvk
 cmp #kmem
 bne @12
 lda #kadr
 sta zvk
 jmp @15
;   else if (vk == IND) { settle(); vk = ACC; }
@12 lda zvk
 cmp #kind
 bne @13
 jsr zsettle
 lda #kacc
 sta zvk
 jmp @14
;   else error("no address");
@13 jsr rstr
 .text "no address",0
 jsr zerror
@14
;   vt += PTR;
@15 lda zvt
 clc
 adc #kptr
 sta zvt
 jmp @27
; else if (t == INC || t == DEC) {
@16 lda unaryxt
 cmp #kinc
 beq @17
 lda unaryxt
 cmp #kdec
 bne @18
;   next();
@17 jsr znext
;   unary();
 jsr zunary
;   preinc(t);
 lda unaryxt
 jsr zpreinc
 jmp @26
; else if (t == KSIZEOF) {
@18 lda unaryxt
 cmp #kksizeof
 bne @19
;   next();
 jsr znext
;   cv = sizeofst();
 jsr zsizeofst
 jsr wexu
 jsr wst8
 .word zcv
;   vk = CST;
 lda #kcst
 sta zvk
;   vt = LIT;
 lda #klit
 sta zvt
;   cneg = 0;
 lda #0
 sta zcneg
;   note = 0;
 lda #0
 sta znote
 jmp @25
; else if (t == '(') {
@19 lda unaryxt
 cmp #'('
 jne @23
;   /* a cast? */
;   next();
 jsr znext
;   if (istype()) {
 jsr zistype
 tay
 beq @22
;     t = stars(basetype());
 jsr zbasetype
 jsr zstars
 sta unaryxt
;     need(')');
 lda #')'
 jsr zneed
;     want = 0;
 lda #0
 sta zwant
;     if (tok == '(') want = (u8)sizeoft(t);
 lda ztok
 cmp #'('
 bne @20
 lda unaryxt
 jsr zsizeoft
 sta zwant
;     unary();
@20 jsr zunary
;     if (t > S64 && t < PTR) error("not to a struct");
 lda unaryxt
 cmp #9
 bcc @21
 lda unaryxt
 cmp #kptr
 bcs @21
 jsr rstr
 .text "not to a struct",0
 jsr zerror
;     conv(t);
@21 lda unaryxt
 jsr zconv
 jmp @24
;   else {
;     vctx = 0;
@22 lda #0
 sta zvctx
;     expr();
 jsr zexpr
;     need(')');
 lda #')'
 jsr zneed
;     postops();
 jsr zpostops
;     return;
 jmp @31
; else { primary(); postops(); return; }
@23 jsr zprimary
 jsr zpostops
 jmp @31
@24
@25
@26
@27
@28
@29
; arr = 0;
@30 ldaxi 0
 stax zarr
@31 jsr rrest
 .word unaryxt
 .byte 3
@32 jsr rsave
 .word unaryxt
 .byte 3
; ----------------------------------
; void binary(u8 p)
zbinary
 jsr @13
 sta binaryxp
; w = want;
 lda zwant
 sta binaryxw
; want = 0;
 lda #0
 sta zwant
; unary();
 jsr zunary
; while (tok > OPR && tok <= OPR + LOR) {
@1 lda ztok
 cmp #129
 jcc @12
 lda ztok
 cmp #147
 jcs @11
;   o = tok - OPR;
 lda ztok
 sec
 sbc #kopr
 sta binaryxo
;   if (prec[o] < p) return;
 tay
 lda zprec,y
 cmp binaryxp
 jcc @12
;   vctx = 0;
 lda #0
 sta zvctx
;   next();
 jsr znext
;   if (o == LAND) {
 lda binaryxo
 cmp #kland
 bne @2
;     l = ifalse();
 jsr zifalse
 stax binaryxl
;     binary(3);
 lda #3
 jsr zbinary
;     falseto(l);
 ldax binaryxl
 jsr zfalseto
;     vk = LOG;
 lda #klog
 sta zvk
;     vv = l;
 ldax binaryxl
 stax zvv
;     vt = U8;
 lda #ku8
 sta zvt
;     note = 0;
 lda #0
 sta znote
 jmp @10
;   else if (o == LOR) {
@2 lda binaryxo
 cmp #klor
 bne @3
;     l = newlab();
 jsr znewlab
 stax binaryxl
;     iftrue(l);
 jsr ziftrue
;     binary(2);
 lda #2
 jsr zbinary
;     vv = ifalse();
 jsr zifalse
 stax zvv
;     place(l);
 ldax binaryxl
 jsr zplace
;     vk = LOG;
 lda #klog
 sta zvk
;     vt = U8;
 lda #ku8
 sta zvt
;     note = 0;
 lda #0
 sta znote
 jmp @9
;   else {
;     /* left operand to the registers, to be pushed if the right
;        one needs them */
;     if (vk != CST) { load(); pend = pcode(vt); }
@3 lda zvk
 cmp #kcst
 beq @4
 jsr zload
 lda zvt
 jsr zpcode
 sta zpend
;     k = vk;
@4 lda zvk
 sta binaryxk
;     t = vt;
 lda zvt
 sta binaryxt
;     v = cv;
 jsr wld8
 .word zcv
 jsr wst8
 .word binaryxv
;     n = cneg;
 lda zcneg
 sta binaryxn
;     g = note;
 lda znote
 sta binaryxg
;     binary(prec[o] + 1);
 lda binaryxo
 tay
 lda zprec,y
 clc
 adc #1
 jsr zbinary
;     lcv = v;
 jsr wld8
 .word binaryxv
 jsr wst8
 .word zlcv
;     lneg = n;
 lda binaryxn
 sta zlneg
;     lnote = g;
 lda binaryxg
 sta zlnote
;     /* only the low part of (type)(a * b) */
;     if (o == MUL && w != 0 && tok == ')') {
 lda binaryxo
 cmp #kmul
 bne @8
 lda binaryxw
 beq @8
 lda ztok
 cmp #')'
 bne @8
;       l = 1;
 ldaxi 1
 stax binaryxl
;       if (t <= S64) l = sizeoft(t);
 lda binaryxt
 cmp #9
 bcs @5
 lda binaryxt
 jsr zsizeoft
 stax binaryxl
;       if (vk != CST && sizeoft(vt) > l) l = sizeoft(vt);
@5 lda zvk
 cmp #kcst
 beq @6
 lda zvt
 jsr zsizeoft
 jsr rurcm
 .word binaryxl
 bcs @6
 lda zvt
 jsr zsizeoft
 stax binaryxl
;       if (w <= l) mulm = 1;
@6 lda binaryxw
 ldx #0
 jsr rurcm
 .word binaryxl
 bcc @7
 lda #1
 sta zmulm
@7
;     apply(o, k, t);
@8 lda binaryxo
 phax
 lda binaryxk
 phax
 lda binaryxt
 jsr zapply
@9
;   arr = 0;
@10 ldaxi 0
 stax zarr
 jmp @1
@11
@12 jsr rrest
 .word binaryxp
 .byte 18
@13 jsr rsave
 .word binaryxp
 .byte 18
; ----------------------------------
; the types of both sides of a ? : . t, and constant lcv if it had one
; u8 both(u8 k, u8 t)
zboth
 jsr rargs
 .byte 4
 .word bothxk
; if (k == CST && vk == CST) {
 lda bothxk
 cmp #kcst
 jne @12
 lda zvk
 cmp #kcst
 jne @12
;   /* with a cast they keep their type */
;   if (t != LIT) { if (vt == t || vt == LIT && cfits(t)) return t; }
 lda bothxt
 cmp #klit
 beq @2
 lda zvt
 cmp bothxt
 beq @1
 lda zvt
 cmp #klit
 bne @5
 lda bothxt
 jsr zcfits
 tay
 beq @5
@1 lda bothxt
 rts
;   else if (vt != LIT) {
@2 lda zvt
 cmp #klit
 beq @4
;     swapv();
 jsr zswapv
;     k = cfits(vt);
 lda zvt
 jsr zcfits
 sta bothxk
;     swapv();
 jsr zswapv
;     if (k) return vt;
 lda bothxk
 beq @3
 lda zvt
 rts
@3
@4
;   s = (cneg || lneg) ? S8 : U8;
@5 lda zcneg
 bne @6
 lda zlneg
 beq @7
@6 lda #ks8
 jmp @8
@7 lda #ku8
@8 sta bothxs
;   while (s < U64) {
@9 lda bothxs
 cmp #ku64
 bcs @11
;     if (cfits(s)) {
 lda bothxs
 jsr zcfits
 tay
 beq @10
;       swapv();
 jsr zswapv
;       k = cfits(s);
 lda bothxs
 jsr zcfits
 sta bothxk
;       swapv();
 jsr zswapv
;       if (k) break;
 lda bothxk
 bne @11
;     s += 2;
@10 lda bothxs
 clc
 adc #2
 sta bothxs
 jmp @9
;   return s;
@11 lda bothxs
 rts
; if (t >= PTR) { check(t); return t; }
@12 lda bothxt
 cmp #kptr
 bcc @13
 lda bothxt
 jsr zcheck
 lda bothxt
 rts
; if (vt >= PTR) {
@13 lda zvt
 cmp #kptr
 bcc @16
;   if (k != CST || lcv != 0) badtypes(t, vt, "do not mix");
 lda bothxk
 cmp #kcst
 bne @14
 jsr wld8
 .word zlcv
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 beq @15
@14 lda bothxt
 phax
 lda zvt
 phax
 jsr rstr
 .text "do not mix",0
 jsr zbadtypes
;   return vt;
@15 lda zvt
 rts
; return join(k, t);
@16 lda bothxk
 phax
 lda bothxt
 jsr zjoin
 rts
; ----------------------------------
; void assign()
zassign
 jsr @12
; binary(1);
 lda #1
 jsr zbinary
; if (tok == ASG) {
 lda ztok
 cmp #kasg
 bne @1
;   t = tokv;
 lda ztokv
 sta assignxt
;   next();
 jsr znext
;   assignto(t);
 lda assignxt
 jsr zassignto
;   arr = 0;
 ldaxi 0
 stax zarr
 jmp @11
; else if (tok == '?') {
@1 lda ztok
 cmp #63
 jne @11
;   vctx = 0;
 lda #0
 sta zvctx
;   next();
 jsr znext
;   l = ifalse();
 jsr zifalse
 stax assignxl
;   m = newlab();
 jsr znewlab
 stax assignxm
;   assign();
 jsr zassign
;   k = vk;
 lda zvk
 sta assignxk
;   t = vt;
 lda zvt
 sta assignxt
;   v = cv;
 jsr wld8
 .word zcv
 jsr wst8
 .word assignxv
;   n = cneg;
 lda zcneg
 sta assignxn
;   g = note;
 lda znote
 sta assignxg
;   load();
 jsr zload
;   jump(m);
 ldax assignxm
 jsr zjump
;   place(l);
 ldax assignxl
 jsr zplace
;   need(':');
 lda #':'
 jsr zneed
;   assign();
 jsr zassign
;   lcv = v;
 jsr wld8
 .word assignxv
 jsr wst8
 .word zlcv
;   lneg = n;
 lda assignxn
 sta zlneg
;   lnote = g;
 lda assignxg
 sta zlnote
;   n = both(k, t);
 lda assignxk
 phax
 lda assignxt
 jsr zboth
 sta assignxn
;   g = 0;
 lda #0
 sta assignxg
;   if (k == CST) {
 lda assignxk
 cmp #kcst
 bne @6
;     swapv();
 jsr zswapv
;     if (t == LIT) t = lit(LIT);       /* as it was loaded */
 lda assignxt
 cmp #klit
 bne @2
 lda #klit
 jsr zlit
 sta assignxt
;     if (vk == CST && vt == LIT && n < U64 && (n & 1) && cfits(n + 1)) g = n + 1;
@2 lda zvk
 cmp #kcst
 bne @3
 lda zvt
 cmp #klit
 bne @3
 lda assignxn
 cmp #ku64
 bcs @3
 lda assignxn
 and #1
 tay
 beq @3
 lda assignxn
 clc
 adc #1
 jsr zcfits
 tay
 beq @3
 lda assignxn
 clc
 adc #1
 sta assignxg
;     swapv();
@3 jsr zswapv
;     if (g != 0) { if (cfits(g) == 0) g = 0; }
 lda assignxg
 beq @5
 lda assignxg
 jsr zcfits
 cmp #0
 bne @4
 lda #0
 sta assignxg
@4
@5
;   if (note == SUM || lnote == SUM) g = SUM;
@6 lda znote
 cmp #ksum
 beq @7
 lda zlnote
 cmp #ksum
 bne @8
@7 lda #ksum
 sta assignxg
;   conv(n);
@8 lda assignxn
 jsr zconv
;   load();
 jsr zload
;   if (sizeoft(n) > sizeoft(t)) {
 lda assignxn
 jsr zsizeoft
 phax
 lda assignxt
 jsr zsizeoft
 jsr rurcs
 bcs @9
;     q = newlab();
 jsr znewlab
 stax assignxq
;     jump(q);
 jsr zjump
;     place(m);
 ldax assignxm
 jsr zplace
;     convacc(t, n);
 lda assignxt
 phax
 lda assignxn
 jsr zconvacc
;     place(q);
 ldax assignxq
 jsr zplace
 jmp @10
;   else place(m);
@9 ldax assignxm
 jsr zplace
;   note = g;                           /* two numbers fit in s.. too */
@10 lda assignxg
 sta znote
;   arr = 0;
 ldaxi 0
 stax zarr
@11 jsr rrest
 .word assignxl
 .byte 18
@12 jsr rsave
 .word assignxl
 .byte 18
; ----------------------------------
; void expr()
zexpr
; assign();
 jsr zassign
; while (accept(',')) { assign(); arr = 0; }
@1 lda #44
 jsr zaccept
 tay
 beq @2
 jsr zassign
 ldaxi 0
 stax zarr
 jmp @1
@2 rts
; ----------------------------------
; void constant()
zconstant
; binary(1);
 lda #1
 jsr zbinary
; if (vk != CST) { error("constant expected"); vk = CST; cv = 0; cneg = 0; vt = LIT; }
 lda zvk
 cmp #kcst
 beq @1
 jsr rstr
 .text "constant expected",0
 jsr zerror
 lda #kcst
 sta zvk
 jsr wlc8
 .word 0,0,0,0
 jsr wst8
 .word zcv
 lda #0
 sta zcneg
 lda #klit
 sta zvt
@1 rts
; ----------------------------------
; a constant for a size or an address
; u16 smallcon()
zsmallcon
; constant();
 jsr zconstant
; check(U16);
 lda #ku16
 jsr zcheck
; return (u16)cv;
 ldax zcv
 rts
