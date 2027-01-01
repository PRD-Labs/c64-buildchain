; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: statements
; ----------------------------------
; ------------------------------------------------ statements
; void test()
ztest
; need('(');
 lda #'('
 jsr zneed
; vctx = 0;
 lda #0
 sta zvctx
; expr();
 jsr zexpr
; need(')');
 lda #')'
 jmp zneed
; ----------------------------------
; void statement()
zstatement
 jsr @31
; switch (tok) {
 lda ztok
 ldx #0
 jmp @28
;   case '{':
;     a = nsym;
@1 ldax znsym
 stax statementxa
;     b = frame;
 ldax zframe
 stax statementxb
;     next();
 jsr znext
;     while (tok != '}' && tok != 0) statement();
@2 lda ztok
 cmp #125
 beq @3
 lda ztok
 beq @3
 jsr zstatement
 jmp @2
;     forget(a);
@3 ldax statementxa
 jsr zforget
;     frame = b;
 ldax statementxb
 stax zframe
;     next();
 jsr znext
;     return;
 jmp @30
;   case ';':
;     next();
@4 jsr znext
;     return;
 jmp @30
;   case KASM:
;     rawasm();
@5 jsr zrawasm
;     next();
 jsr znext
;     return;
 jmp @30
;   case KIF:
;     next();
@6 jsr znext
;     test();
 jsr ztest
;     a = ifalse();
 jsr zifalse
 stax statementxa
;     statement();
 jsr zstatement
;     if (accept(KELSE)) {
 lda #kkelse
 jsr zaccept
 tay
 beq @7
;       b = newlab();
 jsr znewlab
 stax statementxb
;       jump(b);
 jsr zjump
;       place(a);
 ldax statementxa
 jsr zplace
;       statement();
 jsr zstatement
;       place(b);
 ldax statementxb
 jsr zplace
 jmp @30
;     else place(a);
@7 ldax statementxa
 jsr zplace
;     return;
 jmp @30
;   case KWHILE:
;     c = brk;
@8 ldax zbrk
 stax statementxc
;     d = cont;
 ldax zcont
 stax statementxd
;     next();
 jsr znext
;     cont = newlab();
 jsr znewlab
 stax zcont
;     place(cont);
 jsr zplace
;     test();
 jsr ztest
;     brk = ifalse();
 jsr zifalse
 stax zbrk
;     statement();
 jsr zstatement
;     jump(cont);
 ldax zcont
 jsr zjump
;     place(brk);
 ldax zbrk
 jsr zplace
;     brk = c;
 ldax statementxc
 stax zbrk
;     cont = d;
 ldax statementxd
 stax zcont
;     return;
 jmp @30
;   case KDO:
;     c = brk;
@9 ldax zbrk
 stax statementxc
;     d = cont;
 ldax zcont
 stax statementxd
;     next();
 jsr znext
;     a = newlab();
 jsr znewlab
 stax statementxa
;     cont = newlab();
 jsr znewlab
 stax zcont
;     b = newlab();
 jsr znewlab
 stax statementxb
;     brk = b;
 stax zbrk
;     place(a);
 ldax statementxa
 jsr zplace
;     statement();
 jsr zstatement
;     place(cont);
 ldax zcont
 jsr zplace
;     need(KWHILE);
 lda #kkwhile
 jsr zneed
;     test();
 jsr ztest
;     need(';');
 lda #59
 jsr zneed
;     iftrue(a);
 ldax statementxa
 jsr ziftrue
;     place(b);
 ldax statementxb
 jsr zplace
;     brk = c;
 ldax statementxc
 stax zbrk
;     cont = d;
 ldax statementxd
 stax zcont
;     return;
 jmp @30
;   case KFOR:
;     c = brk;
@10 ldax zbrk
 stax statementxc
;     d = cont;
 ldax zcont
 stax statementxd
;     next();
 jsr znext
;     need('(');
 lda #'('
 jsr zneed
;     vctx = 1;
 lda #1
 sta zvctx
;     if (tok != ';') expr();
 lda ztok
 cmp #59
 beq @11
 jsr zexpr
;     need(';');
@11 lda #59
 jsr zneed
;     a = newlab();
 jsr znewlab
 stax statementxa
;     place(a);
 jsr zplace
;     vk = CST;
 lda #kcst
 sta zvk
;     cv = 1;
 jsr wlc8
 .word 1,0,0,0
 jsr wst8
 .word zcv
;     vctx = 0;
 lda #0
 sta zvctx
;     if (tok != ';') expr();
 lda ztok
 cmp #59
 beq @12
 jsr zexpr
;     brk = ifalse();
@12 jsr zifalse
 stax zbrk
;     need(';');
 lda #59
 jsr zneed
;     b = newlab();
 jsr znewlab
 stax statementxb
;     cont = newlab();
 jsr znewlab
 stax zcont
;     jump(b);
 ldax statementxb
 jsr zjump
;     place(cont);
 ldax zcont
 jsr zplace
;     vctx = 1;
 lda #1
 sta zvctx
;     if (tok != ')') expr();
 lda ztok
 cmp #')'
 beq @13
 jsr zexpr
;     need(')');
@13 lda #')'
 jsr zneed
;     jump(a);
 ldax statementxa
 jsr zjump
;     place(b);
 ldax statementxb
 jsr zplace
;     statement();
 jsr zstatement
;     jump(cont);
 ldax zcont
 jsr zjump
;     place(brk);
 ldax zbrk
 jsr zplace
;     brk = c;
 ldax statementxc
 stax zbrk
;     cont = d;
 ldax statementxd
 stax zcont
;     return;
 jmp @30
;   case KSWITCH:
;     switchst();
@14 jsr zswitchst
;     return;
 jmp @30
;   case KCASE:
;     next();
@15 jsr znext
;     constant();
 jsr zconstant
;     if (cfits(swt) == 0) error("number does not fit");
 lda zswt
 jsr zcfits
 cmp #0
 bne @16
 jsr rstr
 .text "number does not fit",0
 jsr zerror
;     need(':');
@16 lda #':'
 jsr zneed
;     cval[ncase] = (u16)cv;
 lda zncase
 ldx #0
 jsr rplu2
 .word zcval
 phax
 ldax zcv
 jsr rstw
;     clab[ncase] = newlab();
 lda zncase
 ldx #0
 jsr rplu2
 .word zclab
 phax
 jsr znewlab
 jsr rstw
;     place(label);
 ldax zlabel
 jsr zplace
;     if (++ncase == MAXCASE) { error("too many cases"); ncase = 0; }
 inc zncase
 lda zncase
 cmp #kmaxcase
 jne @30
 jsr rstr
 .text "too many cases",0
 jsr zerror
 lda #0
 sta zncase
;     return;
 jmp @30
;   case KDEFAULT:
;     next();
@17 jsr znext
;     need(':');
 lda #':'
 jsr zneed
;     deflab = newlab();
 jsr znewlab
 stax zdeflab
;     place(deflab);
 jsr zplace
;     return;
 jmp @30
;   case KBREAK:
;     next();
@18 jsr znext
;     if (brk == 0) error("nothing to leave");
 ldax zbrk
 jsr rucmc
 .word 0
 bne @19
 jsr rstr
 .text "nothing to leave",0
 jsr zerror
;     jump(brk);
@19 ldax zbrk
 jsr zjump
;     break;
 jmp @29
;   case KCONT:
;     next();
@20 jsr znext
;     jump(cont);
 ldax zcont
 jsr zjump
;     break;
 jmp @29
;   case KRETURN:
;     next();
@21 jsr znext
;     if (tok != ';') {
 lda ztok
 cmp #59
 beq @24
;       vctx = 0;
 lda #0
 sta zvctx
;       expr();
 jsr zexpr
;       if (rtype == 0) error("a void function");
 lda zrtype
 bne @22
 jsr rstr
 .text "a void function",0
 jsr zerror
 jmp @23
;       else { check(rtype); conv(rtype); load(); }
@22 lda zrtype
 jsr zcheck
 lda zrtype
 jsr zconv
 jsr zload
@23
;     os(" jmp r"); opf(); onl(curfn);
@24 jsr rstr
 .text " jmp r",0
 jsr zos
 jsr zopf
 lda zcurfn
 ldx #0
 jsr zonl
;     break;
 jmp @29
;   default:
;     if (istype()) { local(basetype()); return; }
@25 jsr zistype
 tay
 beq @26
 jsr zbasetype
 jsr zlocal
 jmp @30
;     vctx = 1;
@26 lda #1
 sta zvctx
;     expr();
 jsr zexpr
;     if (vk == LOG) place(vv);
 lda zvk
 cmp #klog
 bne @27
 ldax zvv
 jsr zplace
;     pend = 0;
@27 lda #0
 sta zpend
 jmp @29
@28 jsr rsw
 .byte 13
 .word kkreturn,@21
 .word kkcont,@20
 .word kkbreak,@18
 .word kkdefault,@17
 .word kkcase,@15
 .word kkswitch,@14
 .word kkfor,@10
 .word kkdo,@9
 .word kkwhile,@8
 .word kkif,@6
 .word kkasm,@5
 .word 59,@4
 .word 123,@1
 .word @25
; need(';');
@29 lda #59
 jsr zneed
@30 jsr rrest
 .word statementxa
 .byte 8
@31 jsr rsave
 .word statementxa
 .byte 8
; ----------------------------------
; void switchst()
zswitchst
 jsr @6
; next();
 jsr znext
; test();
 jsr ztest
; load();
 jsr zload
; t = swt;
 lda zswt
 sta switchstxt
; swt = vt;
 lda zvt
 sta zswt
; if (sizeoft(vt) > 2) badtypes(vt, S16, "needs a cast");
 lda zvt
 jsr zsizeoft
 jsr rurcc
 .word 2
 bcs @1
 lda zvt
 phax
 lda #ks16
 phax
 jsr rstr
 .text "needs a cast",0
 jsr zbadtypes
; convacc(vt, (vt & 1) ? U16 : S16);
@1 lda zvt
 phax
 lda zvt
 and #1
 tay
 beq @2
 lda #ku16
 jmp @3
@2 lda #ks16
@3 jsr zconvacc
; a = newlab();
 jsr znewlab
 stax switchstxa
; b = brk;
 ldax zbrk
 stax switchstxb
; c = deflab;
 ldax zdeflab
 stax switchstxc
; d = ncase;
 lda zncase
 sta switchstxd
; brk = newlab();
 jsr znewlab
 stax zbrk
; deflab = brk;
 stax zdeflab
; jump(a);
 ldax switchstxa
 jsr zjump
; statement();
 jsr zstatement
; jump(brk);
 ldax zbrk
 jsr zjump
; place(a);
 ldax switchstxa
 jsr zplace
; /* the runtime looks the value up in this table */
; e1(" jsr rsw\n .byte %n", (u8)(ncase - d));
 jsr rstr
 .text " jsr rsw",13," .byte %n",0
 phax
 lda zncase
 sec
 sbc switchstxd
 ldx #0
 jsr ze1
; while (ncase > d) {
@4 lda zncase
 ldx switchstxd
 sta rl
 cpx rl
 bcs @5
;   ncase--;
 dec zncase
;   os(" .word "); on(cval[ncase]); oc(','); olab(clab[ncase]); oc(CR);
 jsr rstr
 .text " .word ",0
 jsr zos
 lda zncase
 ldx #0
 jsr rplu2
 .word zcval
 jsr rldw
 jsr zon
 lda #44
 jsr zoc
 lda zncase
 ldx #0
 jsr rplu2
 .word zclab
 jsr rldw
 jsr zolab
 lda #kcr
 jsr zoc
 jmp @4
; os(" .word "); olab(deflab); oc(CR);
@5 jsr rstr
 .text " .word ",0
 jsr zos
 ldax zdeflab
 jsr zolab
 lda #kcr
 jsr zoc
; place(brk);
 ldax zbrk
 jsr zplace
; brk = b;
 ldax switchstxb
 stax zbrk
; deflab = c;
 ldax switchstxc
 stax zdeflab
; swt = t;
 lda switchstxt
 sta zswt
 jsr rrest
 .word switchstxa
 .byte 8
@6 jsr rsave
 .word switchstxa
 .byte 8
; ----------------------------------
; void function(u16 s)
zfunction
 stax functionxs
; n = 0;
 lda #0
 sta functionxn
; t = 0;
 lda #0
 sta functionxt
; frame = 0;
 ldaxi 0
 stax zframe
; k = nsym;
 ldax znsym
 stax functionxk
; f = (u8)sval[s];
 ldax functionxs
 jsr rplu2
 .word zsval
 jsr rldb
 sta functionxf
; new = sdim[s] == NONE;
 ldax functionxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rucmc
 .word knone
 jsr rflg0
 sta functionxnew
; if (new) fpar[f] = npar;
 lda functionxnew
 beq @1
 lda functionxf
 ldx #0
 jsr rplu2
 .word zfpar
 phax
 ldax znpar
 jsr rstw
; while (tok != ')') {
@1
@2 lda ztok
 cmp #')'
 jeq @11
;   if (tok == KVOID && line[lp] == ')') { next(); break; }
 lda ztok
 cmp #kkvoid
 bne @3
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #')'
 bne @3
 jsr znext
 jmp @11
;   t = stars(basetype());
@3 jsr zbasetype
 jsr zstars
 sta functionxt
;   if (tok == ID) { find(0); add(CLOC, t, frame, 0); next(); }
 lda ztok
 cmp #kid
 bne @4
 lda #0
 jsr zfind
 lda #kcloc
 phax
 lda functionxt
 phax
 ldax zframe
 phax
 lda #0
 jsr zadd
 jsr znext
;   if (accept('[')) { need(']'); t += PTR; stype[nsym] = t; }
@4 lda #'['
 jsr zaccept
 tay
 beq @5
 lda #']'
 jsr zneed
 lda functionxt
 clc
 adc #kptr
 sta functionxt
 ldax znsym
 jsr rplus
 .word zstype
 phax
 lda functionxt
 jsr rstb
;   z = sizeoft(t);
@5 lda functionxt
 jsr zsizeoft
 stax functionxz
;   if (z == 1) z = 2;
 jsr rucmc
 .word 1
 bne @6
 ldaxi 2
 stax functionxz
;   frame += z;
@6 ldax zframe
 jsr raddm
 .word functionxz
 stax zframe
;   if (new) {
 lda functionxnew
 beq @7
;     ptype[npar++] = t;
 ldax znpar
 incw znpar
 jsr rplus
 .word zptype
 phax
 lda functionxt
 jsr rstb
;     if (npar == MAXPAR) fatal("too many arguments");
 ldax znpar
 jsr rucmc
 .word kmaxpar
 jne @10
 jsr rstr
 .text "too many arguments",0
 jsr zfatal
 jmp @10
;   else if (n < sdim[s]) { if (ptype[fpar[f] + n] != t) error("arguments differ from before"); }
@7 lda functionxn
 pha
 ldax functionxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rp1u
 jsr rucmt
 bcs @9
 lda functionxf
 ldx #0
 jsr rplu2
 .word zfpar
 jsr rldw
 jsr raddb
 .word functionxn
 jsr rplus
 .word zptype
 jsr rldb
 cmp functionxt
 beq @8
 jsr rstr
 .text "arguments differ from before",0
 jsr zerror
@8
@9
;   n++;
@10 inc functionxn
;   if (accept(',') == 0) break;
 lda #44
 jsr zaccept
 cmp #0
 jne @2
; need(')');
@11 lda #')'
 jsr zneed
; if (new == 0 && sdim[s] != n) error("arguments differ from before");
 lda functionxnew
 bne @12
 ldax functionxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rucmb
 .word functionxn
 beq @12
 jsr rstr
 .text "arguments differ from before",0
 jsr zerror
; sdim[s] = n;
@12 ldax functionxs
 jsr rplu2
 .word zsdim
 phax
 lda functionxn
 ldx #0
 jsr rstw
; if (tok == ASG) {
 lda ztok
 cmp #kasg
 bne @13
;   /* a routine at a fixed address */
;   next();
 jsr znext
;   z = smallcon();
 jsr zsmallcon
 stax functionxz
;   vs = s;
 ldax functionxs
 stax zvs
;   oname(0);
 ldaxi 0
 jsr zoname
;   os(" = "); onl(z);
 jsr rstr
 .text " = ",0
 jsr zos
 ldax functionxz
 jsr zonl
;   sflag[s] |= FDEF;
 ldax functionxs
 jsr rplus
 .word zsflag
 jsr rdup
 jsr rldb
 ora #kfdef
 jsr rstb
; if (tok != '{') { forget(k); need(';'); return; }
@13 lda ztok
 cmp #123
 beq @14
 ldax functionxk
 jsr zforget
 lda #59
 jmp zneed
; if (sflag[s] & FDEF) error("defined twice");
@14 ldax functionxs
 jsr rplus
 .word zsflag
 jsr rldb
 and #kfdef
 tay
 beq @15
 jsr rstr
 .text "defined twice",0
 jsr zerror
; sflag[s] |= FDEF;
@15 ldax functionxs
 jsr rplus
 .word zsflag
 jsr rdup
 jsr rldb
 ora #kfdef
 jsr rstb
; if (islib) {
 lda zislib
 beq @18
;   /* it is left out if nobody calls it */
;   unless(s);
 ldax functionxs
 jsr zunless
;   z = 0;
 ldaxi 0
 stax functionxz
;   while (z < 92) hused[z++] = 0;
@16 ldax functionxz
 jsr rucmc
 .word 92
 bcs @17
 ldax functionxz
 incw functionxz
 jsr rplus
 .word zhused
 phax
 lda #0
 jsr rstb
 jmp @16
;   wide = 0;
@17 lda #0
 sta zwide
; curfn = f;
@18 lda functionxf
 sta zcurfn
; rtype = stype[s];
 ldax functionxs
 jsr rplus
 .word zstype
 jsr rldb
 sta zrtype
; maxframe = frame;
 ldax zframe
 stax zmaxframe
; fedge = nedge;
 ldax znedge
 stax zfedge
; brk = cont = 0;
 ldaxi 0
 stax zcont
 stax zbrk
; oc('z'); os(pool + sname[s]); oc(CR);
 lda #'z'
 jsr zoc
 ldaxi zpool
 phax
 ldax functionxs
 jsr rplu2
 .word zsname
 jsr rldw
 jsr radds
 jsr zos
 lda #kcr
 jsr zoc
; os(" jsr s"); opf(); onl(curfn);
 jsr rstr
 .text " jsr s",0
 jsr zos
 jsr zopf
 lda zcurfn
 ldx #0
 jsr zonl
; z = sizeoft(t);
 lda functionxt
 jsr zsizeoft
 stax functionxz
; vs = nsym;
 ldax znsym
 stax zvs
; vv = 0;
 ldaxi 0
 stax zvv
; if (n == 1 && z < 3) e(z == 1 ? " sta %m" : " sta %m\n stx %h");
 lda functionxn
 cmp #1
 bne @21
 ldax functionxz
 jsr rucmc
 .word 3
 bcs @21
 ldax functionxz
 jsr rucmc
 .word 1
 bne @19
 jsr rstr
 .text " sta %m",0
 jmp @20
@19 jsr rstr
 .text " sta %m",13," stx %h",0
@20 jsr ze
 jmp @25
; else if (n) {
@21 lda functionxn
 beq @24
;   e1(z > 2 ? " jsr rargw\n .byte %n" : " jsr rargs\n .byte %n", frame);
 ldax functionxz
 jsr rurcc
 .word 2
 bcs @22
 jsr rstr
 .text " jsr rargw",13," .byte %n",0
 jmp @23
@22 jsr rstr
 .text " jsr rargs",13," .byte %n",0
@23 phax
 ldax zframe
 jsr ze1
;   os(" .word f"); opf(); onl(curfn);
 jsr rstr
 .text " .word f",0
 jsr zos
 jsr zopf
 lda zcurfn
 ldx #0
 jsr zonl
@24
; next();
@25 jsr znext
; while (tok != '}' && tok != 0) statement();
@26 lda ztok
 cmp #125
 beq @27
 lda ztok
 beq @27
 jsr zstatement
 jmp @26
; os(" jmp r"); opf(); onl(curfn);
@27 jsr rstr
 .text " jmp r",0
 jsr zos
 jsr zopf
 lda zcurfn
 ldx #0
 jsr zonl
; forget(k);
 ldax functionxk
 jsr zforget
; fsize[curfn] = maxframe;
 lda zcurfn
 ldx #0
 jsr rplu2
 .word zfsize
 phax
 ldax zmaxframe
 jsr rstw
; if (islib) {
 lda zislib
 beq @29
;   if (maxframe) { oc('f'); opf(); on(curfn); fill(maxframe); }
 lda zmaxframe
 ora zmaxframe+1
 beq @28
 lda #'f'
 jsr zoc
 jsr zopf
 lda zcurfn
 ldx #0
 jsr zon
 ldax zmaxframe
 jsr zfill
;   needs();
@28 jsr zneeds
;   os(" .endif\n");
 jsr rstr
 .text " .endif",13,0
 jsr zos
; /* only now, as there may be directives before the next word */
; next();
@29 jmp znext
; ----------------------------------
; void external()
zexternal
; isext = 0;
 lda #0
 sta zisext
; if (tok == KENUM) { enumdef(); return; }
 lda ztok
 cmp #kkenum
 jeq zenumdef
; if (tok == KASM) { rawasm(); next(); return; }
 lda ztok
 cmp #kkasm
 bne @1
 jsr zrawasm
 jmp znext
; b = basetype();
@1 jsr zbasetype
 sta externalxb
; if (accept(';')) return;
 lda #59
 jsr zaccept
 tay
 beq @2
 rts
; do {
@2
;   t = stars(b);
@3 lda externalxb
 jsr zstars
 sta externalxt
;   if (tok != ID) { error("name expected"); next(); return; }
 lda ztok
 cmp #kid
 beq @4
 jsr rstr
 .text "name expected",0
 jsr zerror
 jmp znext
;   s = find(0);
@4 lda #0
 jsr zfind
 stax externalxs
;   if (s == 0) { s = add(CGLO, t, 0, 0); sflag[s] = isext; }
 jsr rucmc
 .word 0
 bne @5
 lda #kcglo
 phax
 lda externalxt
 phax
 ldaxi 0
 phax
 lda #0
 jsr zadd
 stax externalxs
 jsr rplus
 .word zsflag
 phax
 lda zisext
 jsr rstb
 jmp @11
;   else {
;     if (stype[s] != t) badtypes(stype[s], t, "not the same as before");
@5 ldax externalxs
 jsr rplus
 .word zstype
 jsr rldb
 cmp externalxt
 beq @6
 ldax externalxs
 jsr rplus
 .word zstype
 jsr rldb
 phax
 lda externalxt
 phax
 jsr rstr
 .text "not the same as before",0
 jsr zbadtypes
;     if (sclass[s] == CGLO) {
@6 ldax externalxs
 jsr rplus
 .word zsclass
 jsr rldb
 cmp #kcglo
 bne @10
;       if (sflag[s] & FEXT) sflag[s] = isext;
 ldax externalxs
 jsr rplus
 .word zsflag
 jsr rldb
 and #kfext
 tay
 beq @7
 ldax externalxs
 jsr rplus
 .word zsflag
 phax
 lda zisext
 jsr rstb
 jmp @9
;       else if (isext == 0) error("defined twice");
@7 lda zisext
 bne @8
 jsr rstr
 .text "defined twice",0
 jsr zerror
@8
@9
@10
;   next();
@11 jsr znext
;   if (accept('(')) {
 lda #'('
 jsr zaccept
 tay
 jeq @14
;     if (sclass[s] != CFUN) {
 ldax externalxs
 jsr rplus
 .word zsclass
 jsr rldb
 cmp #kcfun
 jeq @13
;       sclass[s] = CFUN;
 ldax externalxs
 jsr rplus
 .word zsclass
 phax
 lda #kcfun
 jsr rstb
;       sflag[s] = 0;
 ldax externalxs
 jsr rplus
 .word zsflag
 phax
 lda #0
 jsr rstb
;       sval[s] = nfn;
 ldax externalxs
 jsr rplu2
 .word zsval
 phax
 lda znfn
 ldx #0
 jsr rstw
;       fsym[nfn] = s;
 lda znfn
 ldx #0
 jsr rplu2
 .word zfsym
 phax
 ldax externalxs
 jsr rstw
;       sdim[s] = NONE;
 ldax externalxs
 jsr rplu2
 .word zsdim
 phax
 ldaxi 65535
 jsr rstw
;       if (++nfn == MAXFN) fatal("too many functions");
 inc znfn
 lda znfn
 cmp #kmaxfn
 bne @12
 jsr rstr
 .text "too many functions",0
 jsr zfatal
@12
;     function(s);
@13 ldax externalxs
 jmp zfunction
;     return;
;   if (t == 0) error("void variable");
@14 lda externalxt
 bne @15
 jsr rstr
 .text "void variable",0
 jsr zerror
;   if (accept('[')) {
@15 lda #'['
 jsr zaccept
 tay
 beq @17
;     sdim[s] = NONE;
 ldax externalxs
 jsr rplu2
 .word zsdim
 phax
 ldaxi 65535
 jsr rstw
;     if (tok != ']') sdim[s] = smallcon();
 lda ztok
 cmp #']'
 beq @16
 ldax externalxs
 jsr rplu2
 .word zsdim
 phax
 jsr zsmallcon
 jsr rstw
;     need(']');
@16 lda #']'
 jsr zneed
;   if (tok == ASG) { next(); initial(s); }
@17 lda ztok
 cmp #kasg
 bne @18
 jsr znext
 ldax externalxs
 jsr zinitial
@18 lda #44
 jsr zaccept
 tay
 jne @3
; } while (accept(','));
; need(';');
 lda #59
 jmp zneed
; ----------------------------------
; void enumdef()
zenumdef
; next();
 jsr znext
; need('{');
 lda #123
 jsr zneed
; cv = 0;
 jsr wlc8
 .word 0,0,0,0
 jsr wst8
 .word zcv
; cneg = 0;
 lda #0
 sta zcneg
; while (tok == ID) {
@1 lda ztok
 cmp #kid
 bne @4
;   find(0);
 lda #0
 jsr zfind
;   s = add(CCON, LIT, 0, 0);
 lda #kccon
 phax
 lda #klit
 phax
 ldaxi 0
 phax
 lda #0
 jsr zadd
 stax enumdefxs
;   next();
 jsr znext
;   if (tok == ASG) { next(); constant(); }
 lda ztok
 cmp #kasg
 bne @2
 jsr znext
 jsr zconstant
;   setcon(s);
@2 ldax enumdefxs
 jsr zsetcon
;   cv++;
 ldaxi zcv
 jsr wpp8
 .word 1
;   if (cv == 0) cneg = 0;
 jsr wld8
 .word zcv
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 bne @3
 lda #0
 sta zcneg
;   accept(',');
@3 lda #44
 jsr zaccept
 jmp @1
; need('}');
@4 lda #125
 jsr zneed
; need(';');
 lda #59
 jmp zneed
