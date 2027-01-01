; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: values
; ----------------------------------
; the string in sbuf as data. returns its length
; u8 textout()
ztextout
 jsr @15
; q = 0;
 lda #0
 sta textoutxq
; i = 0;
 lda #0
 sta textoutxi
; n = 1;
 lda #1
 sta textoutxn
; os(" .text ");
 jsr rstr
 .text " .text ",0
 jsr zos
; while (i < slen) {
@1 lda textoutxi
 cmp zslen
 jcs @13
;   c = sbuf[i++];
 lda textoutxi
 inc textoutxi
 tay
 lda zsbuf,y
 sta textoutxc
;   n++;
 inc textoutxn
;   if (c == '\\') {
 lda textoutxc
 cmp #92
 bne @8
;     c = sbuf[i++];
 lda textoutxi
 inc textoutxi
 tay
 lda zsbuf,y
 sta textoutxc
;     if (c == 'n' || c == 'r') c = CR;
 cmp #'n'
 beq @2
 lda textoutxc
 cmp #'r'
 bne @3
@2 lda #kcr
 sta textoutxc
 jmp @7
;     else if (c == '0') c = 0;
@3 lda textoutxc
 cmp #'0'
 bne @4
 lda #0
 sta textoutxc
 jmp @6
;     else if (c == 't') c = 9;
@4 lda textoutxc
 cmp #'t'
 bne @5
 lda #9
 sta textoutxc
@5
@6
@7
;   if (c < ' ' || c == '"') {
@8 lda textoutxc
 cmp #32
 bcc @9
 lda textoutxc
 cmp #34
 bne @11
;     if (q) os("\",");
@9 lda textoutxq
 beq @10
 jsr rstr
 .text 34,",",0
 jsr zos
;     q = 0;
@10 lda #0
 sta textoutxq
;     on(c);
 lda textoutxc
 ldx #0
 jsr zon
;     oc(',');
 lda #44
 jsr zoc
 jmp @1
;   else {
;     if (q == 0) oc('"');
@11 lda textoutxq
 bne @12
 lda #34
 jsr zoc
;     q = 1;
@12 lda #1
 sta textoutxq
;     oc(c);
 lda textoutxc
 jsr zoc
 jmp @1
; if (q) os("\",");
@13 lda textoutxq
 beq @14
 jsr rstr
 .text 34,",",0
 jsr zos
; oc('0');
@14 lda #'0'
 jsr zoc
; oc(CR);
 lda #kcr
 jsr zoc
; return n;
 lda textoutxn
 jsr rrest
 .word textoutxi
 .byte 4
@15 jsr rsave
 .word textoutxi
 .byte 4
; ----------------------------------
; the letter for size z: b r d q
; u8 zrow(u8 z)
zzrow
 sta zrowxz
; if (z == 1) return 0;
 cmp #1
 bne @1
 lda #0
 rts
; if (z == 2) return 1;
@1 lda zrowxz
 cmp #2
 bne @2
 lda #1
 rts
; if (z == 4) return 2;
@2 lda zrowxz
 cmp #4
 bne @3
 lda #2
 rts
; return 3;
@3 lda #3
 rts
; ----------------------------------
; call math routine h for size z. e() has to go on after the name
; void math(u8 z, u8 h)
zmath
 jsr rargs
 .byte 4
 .word mathxz
; if (pend) flushp();
 lda zpend
 beq @1
 jsr zflushp
; r = zrow(z);
@1 lda mathxz
 jsr zzrow
 sta mathxr
; if (mute == 0) hused[(u16)(r * NH) + h] = 1;
 lda zmute
 bne @2
 lda mathxr
 ldx #knh
 jsr bmlw
 jsr raddb
 .word mathxh
 jsr rplus
 .word zhused
 phax
 lda #1
 jsr rstb
; os(" jsr ");
@2 jsr rstr
 .text " jsr ",0
 jsr zos
; oc(hlet[r]);
 lda mathxr
 tay
 lda zhlet,y
 jsr zoc
; h = (u8)(h * 3);
 lda mathxh
 ldx #3
 jsr bmlw
 sta mathxh
; i = 0;
 lda #0
 sta mathxi
; while (i++ < 3) oc(hname[h++]);
@3 lda mathxi
 inc mathxi
 cmp #3
 bcs @4
 lda mathxh
 inc mathxh
 tay
 lda zhname,y
 jsr zoc
 jmp @3
@4 rts
; ----------------------------------
; the code for a value of size z
; u8 pcode(u8 t)
zpcode
 sta pcodext
; z = (u8)sizeoft(t);
 jsr zsizeoft
 sta pcodexz
; if (z == 1) return 2;
 cmp #1
 bne @1
 lda #2
 rts
; if (z == 2) return 1;
@1 lda pcodexz
 cmp #2
 bne @2
 lda #1
 rts
; wide = 1;
@2 lda #1
 sta zwide
; if (z == 4) return 3;
 lda pcodexz
 cmp #4
 bne @3
 lda #3
 rts
; return 4;
@3 lda #4
 rts
; ----------------------------------
; load the constant as z bytes
; void loadc(u8 z)
zloadc
 jsr @4
 sta loadcxz
; if (z == 1) e1(" lda #%n", (u8)cv);
 cmp #1
 bne @1
 jsr rstr
 .text " lda #%n",0
 phax
 lda zcv
 ldx #0
 jsr ze1
 jmp @3
; else if (z == 2) {
@1 lda loadcxz
 cmp #2
 bne @2
;   e1(" lda #%n", (u8)cv);
 jsr rstr
 .text " lda #%n",0
 phax
 lda zcv
 ldx #0
 jsr ze1
;   e1(" ldx #%n", (u8)(cv >> 8));
 jsr rstr
 .text " ldx #%n",0
 phax
 jsr wld8
 .word zcv
 ldx #8
 jsr qusr
 lda wa
 ldx #0
 jsr ze1
 jmp @3
; else {
;   wide = 1;
@2 lda #1
 sta zwide
;   e1(" jsr wlc%n", z);
 jsr rstr
 .text " jsr wlc%n",0
 phax
 lda loadcxz
 ldx #0
 jsr ze1
;   cwords(z);
 lda loadcxz
 jsr zcwords
@3 jsr rrest
 .word loadcxz
 .byte 2
@4 jsr rsave
 .word loadcxz
 .byte 2
; ----------------------------------
; get the value into a, or a and x, or wa
; void load()
zload
 jsr @26
; k = vk;
 lda zvk
 sta loadxk
; if (k == CST) { if (vt == LIT) vt = lit(LIT); }
 cmp #kcst
 bne @2
 lda zvt
 cmp #klit
 bne @1
 lda #klit
 jsr zlit
 sta zvt
@1
; vk = ACC;
@2 lda #kacc
 sta zvk
; if (k == ACC) return;
 lda loadxk
 cmp #kacc
 jeq @25
; if (vt == 0) { error("has no value"); return; }
 lda zvt
 bne @3
 jsr rstr
 .text "has no value",0
 jsr zerror
 jmp @25
; if (vt > S64 && vt < PTR) { error("struct used as a value"); return; }
@3 lda zvt
 cmp #9
 bcc @4
 lda zvt
 cmp #kptr
 bcs @4
 jsr rstr
 .text "struct used as a value",0
 jsr zerror
 jmp @25
; z = (u8)sizeoft(vt);
@4 lda zvt
 jsr zsizeoft
 sta loadxz
; if (z > 2) wide = 1;
 cmp #3
 bcc @5
 lda #1
 sta zwide
; if (k == CST) loadc(z);
@5 lda loadxk
 cmp #kcst
 bne @6
 lda loadxz
 jsr zloadc
 jmp @25
; else if (k == ADR) e(" lda #<%m\n ldx #>%m");
@6 lda loadxk
 cmp #kadr
 bne @7
 jsr rstr
 .text " lda #<%m",13," ldx #>%m",0
 jsr ze
 jmp @25
; else if (k == MEM) {
@7 lda loadxk
 cmp #kmem
 bne @10
;   if (z > 2) e1(" jsr wld%n\n .word %m", z);
 lda loadxz
 cmp #3
 bcc @8
 jsr rstr
 .text " jsr wld%n",13," .word %m",0
 phax
 lda loadxz
 ldx #0
 jsr ze1
 jmp @24
;   else if (z == 1) e(" lda %m");
@8 lda loadxz
 cmp #1
 bne @9
 jsr rstr
 .text " lda %m",0
 jsr ze
 jmp @24
;   else e(" lda %m\n ldx %h");
@9 jsr rstr
 .text " lda %m",13," ldx %h",0
 jsr ze
 jmp @25
; else if (k == IND) {
@10 lda loadxk
 cmp #kind
 jne @20
;   if (z > 2 || vv > 254) settle();
 lda loadxz
 cmp #3
 bcs @11
 ldax zvv
 jsr rurcc
 .word 254
 bcs @12
@11 jsr zsettle
;   if (z > 2) e1(" jsr wli%n", z);
@12 lda loadxz
 cmp #3
 bcc @13
 jsr rstr
 .text " jsr wli%n",0
 phax
 lda loadxz
 ldx #0
 jsr ze1
 jmp @23
;   else {
;     if (vv) e1(" ldy #%n", vv);
@13 lda zvv
 ora zvv+1
 beq @14
 jsr rstr
 .text " ldy #%n",0
 phax
 ldax zvv
 jsr ze1
;     if (z == 1) e(vv ? " jsr rldby" : " jsr rldb");
@14 lda loadxz
 cmp #1
 bne @17
 lda zvv
 ora zvv+1
 beq @15
 jsr rstr
 .text " jsr rldby",0
 jmp @16
@15 jsr rstr
 .text " jsr rldb",0
@16 jsr ze
 jmp @23
;     else e(vv ? " jsr rldwy" : " jsr rldw");
@17 lda zvv
 ora zvv+1
 beq @18
 jsr rstr
 .text " jsr rldwy",0
 jmp @19
@18 jsr rstr
 .text " jsr rldw",0
@19 jsr ze
 jmp @25
; else if (k == IDX) e(" tay\n lda %m,y");
@20 lda loadxk
 cmp #kidx
 bne @21
 jsr rstr
 .text " tay",13," lda %m,y",0
 jsr ze
 jmp @25
; else if (k == FLG) e1(" jsr rflg%n", vv);
@21 lda loadxk
 cmp #kflg
 bne @22
 jsr rstr
 .text " jsr rflg%n",0
 phax
 ldax zvv
 jsr ze1
 jmp @25
; else {
;   e(" lda #1\n .byte $2c");
@22 jsr rstr
 .text " lda #1",13," .byte $2c",0
 jsr ze
;   place(vv);
 ldax zvv
 jsr zplace
;   e(" lda #0");
 jsr rstr
 .text " lda #0",0
 jsr ze
@23
@24
@25 jsr rrest
 .word loadxk
 .byte 2
@26 jsr rsave
 .word loadxk
 .byte 2
; ----------------------------------
; the value is in the registers: from type f to type t
; void convacc(u8 f, u8 t)
zconvacc
 jsr @13
 jsr rargs
 .byte 4
 .word convaccxf
; a = (u8)sizeoft(f);
 lda convaccxf
 jsr zsizeoft
 sta convaccxa
; b = (u8)sizeoft(t);
 lda convaccxt
 jsr zsizeoft
 sta convaccxb
; if (b <= a) {
 ldx convaccxa
 sta rl
 cpx rl
 bcc @2
;   if (a > 2) {
 lda convaccxa
 cmp #3
 jcc @12
;     if (b == 1) e(" lda wa");
 lda convaccxb
 cmp #1
 bne @1
 jsr rstr
 .text " lda wa",0
 jsr ze
 jmp @12
;     else if (b == 2) e(" lda wa\n ldx wa+1");
@1 lda convaccxb
 cmp #2
 jne @12
 jsr rstr
 .text " lda wa",13," ldx wa+1",0
 jsr ze
;   return;
 jmp @12
; s = f < PTR && (f & 1) == 0;
@2 lda convaccxf
 cmp #kptr
 bcs @3
 lda convaccxf
 and #1
 cmp #0
 bne @3
 lda #1
 .byte $2c
@3 lda #0
 sta convaccxs
; if (a == 1) e(s ? " jsr rsxt" : " ldx #0");
 lda convaccxa
 cmp #1
 bne @6
 lda convaccxs
 beq @4
 jsr rstr
 .text " jsr rsxt",0
 jmp @5
@4 jsr rstr
 .text " ldx #0",0
@5 jsr ze
; if (b > 2) {
@6 lda convaccxb
 cmp #3
 bcc @12
;   wide = 1;
 lda #1
 sta zwide
;   if (a < 4) e(s ? " jsr wexs" : " jsr wexu");
 lda convaccxa
 cmp #4
 bcs @9
 lda convaccxs
 beq @7
 jsr rstr
 .text " jsr wexs",0
 jmp @8
@7 jsr rstr
 .text " jsr wexu",0
@8 jsr ze
 jmp @12
;   else e(s ? " jsr wx4s" : " jsr wx4u");
@9 lda convaccxs
 beq @10
 jsr rstr
 .text " jsr wx4s",0
 jmp @11
@10 jsr rstr
 .text " jsr wx4u",0
@11 jsr ze
@12 jsr rrest
 .word convaccxf
 .byte 7
@13 jsr rsave
 .word convaccxf
 .byte 7
; ----------------------------------
; make the value one of type t, as a cast does
; void conv(u8 t)
zconv
 jsr @6
 sta convxt
; f = vt;
 lda zvt
 sta convxf
; note = 0;
 lda #0
 sta znote
; if (vk == CST) { trunc(t); vt = t; return; }
 lda zvk
 cmp #kcst
 bne @1
 lda convxt
 jsr ztrunc
 lda convxt
 sta zvt
 jmp @5
; if (f == 0) load();
@1 lda convxf
 bne @2
 jsr zload
; a = sizeoft(f);
@2 lda convxf
 jsr zsizeoft
 stax convxa
; b = sizeoft(t);
 lda convxt
 jsr zsizeoft
 stax convxb
; if (b > a || a > b && vk != MEM && vk != IND) { load(); convacc(f, t); }
 jsr rurcm
 .word convxa
 bcc @3
 ldax convxa
 jsr rurcm
 .word convxb
 bcs @4
 lda zvk
 cmp #kmem
 beq @4
 lda zvk
 cmp #kind
 beq @4
@3 jsr zload
 lda convxf
 phax
 lda convxt
 jsr zconvacc
; vt = t;
@4 lda convxt
 sta zvt
@5 jsr rrest
 .word convxt
 .byte 7
@6 jsr rsave
 .word convxt
 .byte 7
; ----------------------------------
; an address in ax plus vv becomes a plain pointer value
; void settle()
zsettle
; if (vv) e1(" jsr rplus\n .word %n", vv);
 lda zvv
 ora zvv+1
 beq @1
 jsr rstr
 .text " jsr rplus",13," .word %n",0
 phax
 ldax zvv
 jsr ze1
; vv = 0;
@1 ldaxi 0
 stax zvv
 rts
; ----------------------------------
; a%y: to an address
; void unidx()
zunidx
; if (vk == IDX) {
 lda zvk
 cmp #kidx
 bne @1
;   e(" ldx #0\n jsr rplus\n .word %m");
 jsr rstr
 .text " ldx #0",13," jsr rplus",13," .word %m",0
 jsr ze
;   vk = IND;
 lda #kind
 sta zvk
;   vv = 0;
 ldaxi 0
 stax zvv
@1 rts
; ----------------------------------
; u16 newlab()
znewlab
; return ++label;
 incw zlabel
 ldax zlabel
 rts
; ----------------------------------
; make the value a condition
; void truth()
ztruth
 jsr @10
; if (vk == CST) { vv = cv != 0; return; }
 lda zvk
 cmp #kcst
 bne @1
 jsr wld8
 .word zcv
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 jsr rflg1
 ldx #0
 stax zvv
 jmp @9
; if (vk == FLG || vk == LOG) return;
@1 lda zvk
 cmp #kflg
 jeq @9
 lda zvk
 cmp #klog
 jeq @9
; z = (u8)sizeoft(vt);
 lda zvt
 jsr zsizeoft
 sta truthxz
; if (vk == MEM && z == 2) e(" lda %m\n ora %h");
 lda zvk
 cmp #kmem
 bne @2
 lda truthxz
 cmp #2
 bne @2
 jsr rstr
 .text " lda %m",13," ora %h",0
 jsr ze
 jmp @8
; else {
;   k = vk;
@2 lda zvk
 sta truthxk
;   load();
 jsr zload
;   if (z > 2) e1(" jsr wts%n", z);
 lda truthxz
 cmp #3
 bcc @3
 jsr rstr
 .text " jsr wts%n",0
 phax
 lda truthxz
 ldx #0
 jsr ze1
 jmp @7
;   else if (z == 2) e(" stx rt\n ora rt");
@3 lda truthxz
 cmp #2
 bne @4
 jsr rstr
 .text " stx rt",13," ora rt",0
 jsr ze
 jmp @6
;   else if (k == ACC) e(" tay");
@4 lda truthxk
 cmp #kacc
 bne @5
 jsr rstr
 .text " tay",0
 jsr ze
@5
@6
@7
; vk = FLG;
@8 lda #kflg
 sta zvk
; vv = 1;
 ldaxi 1
 stax zvv
@9 jsr rrest
 .word truthxk
 .byte 2
@10 jsr rsave
 .word truthxk
 .byte 2
; ----------------------------------
; void branch(u8 b)
zbranch
 sta branchxb
; if (b == 0) os(" beq");
 cmp #0
 bne @1
 jsr rstr
 .text " beq",0
 jsr zos
 jmp @10
; else if (b == 1) os(" bne");
@1 lda branchxb
 cmp #1
 bne @2
 jsr rstr
 .text " bne",0
 jsr zos
 jmp @9
; else if (b == 2) os(" bcs");
@2 lda branchxb
 cmp #2
 bne @3
 jsr rstr
 .text " bcs",0
 jsr zos
 jmp @8
; else if (b == 3) os(" bcc");
@3 lda branchxb
 cmp #3
 bne @4
 jsr rstr
 .text " bcc",0
 jsr zos
 jmp @7
; else if (b == 4) os(" bvs");
@4 lda branchxb
 cmp #4
 bne @5
 jsr rstr
 .text " bvs",0
 jsr zos
 jmp @6
; else os(" bvc");
@5 jsr rstr
 .text " bvc",0
 jsr zos
@6
@7
@8
@9
; os(" *+5\n");
@10 jsr rstr
 .text " *+5",13,0
 jmp zos
; ----------------------------------
; go on if true. returns the label where false goes
; u16 ifalse()
zifalse
 jsr @6
; truth();
 jsr ztruth
; if (vk == LOG) return vv;
 lda zvk
 cmp #klog
 bne @1
 ldax zvv
 jmp @5
; l = newlab();
@1 jsr znewlab
 stax ifalsexl
; if (vk == CST) {
 lda zvk
 cmp #kcst
 bne @3
;   if (vv == 0) jump(l);
 ldax zvv
 jsr rucmc
 .word 0
 bne @2
 ldax ifalsexl
 jsr zjump
;   return l;
@2 ldax ifalsexl
 jmp @5
; if (pend) flushp();
@3 lda zpend
 beq @4
 jsr zflushp
; branch((u8)vv);
@4 lda zvv
 jsr zbranch
; jump(l);
 ldax ifalsexl
 jsr zjump
; return l;
 ldax ifalsexl
@5 jsr rrest
 .word ifalsexl
 .byte 2
@6 jsr rsave
 .word ifalsexl
 .byte 2
; ----------------------------------
; void iftrue(u16 l)
ziftrue
 jsr @6
 stax iftruexl
; truth();
 jsr ztruth
; if (vk == LOG) { jump(l); place(vv); }
 lda zvk
 cmp #klog
 bne @1
 ldax iftruexl
 jsr zjump
 ldax zvv
 jsr zplace
 jmp @5
; else if (vk == CST) { if (vv) jump(l); }
@1 lda zvk
 cmp #kcst
 bne @2
 lda zvv
 ora zvv+1
 beq @4
 ldax iftruexl
 jsr zjump
 jmp @5
; else {
;   if (pend) flushp();
@2 lda zpend
 beq @3
 jsr zflushp
;   branch((u8)vv ^ 1);
@3 lda zvv
 eor #1
 jsr zbranch
;   jump(l);
 ldax iftruexl
 jsr zjump
@4
@5 jsr rrest
 .word iftruexl
 .byte 2
@6 jsr rsave
 .word iftruexl
 .byte 2
; ----------------------------------
; false goes to l
; void falseto(u16 l)
zfalseto
 jsr @1
 stax falsetoxl
; m = ifalse();
 jsr zifalse
 stax falsetoxm
; n = newlab();
 jsr znewlab
 stax falsetoxn
; jump(n);
 jsr zjump
; place(m);
 ldax falsetoxm
 jsr zplace
; jump(l);
 ldax falsetoxl
 jsr zjump
; place(n);
 ldax falsetoxn
 jsr zplace
 jsr rrest
 .word falsetoxl
 .byte 6
@1 jsr rsave
 .word falsetoxl
 .byte 6
; ----------------------------------
; multiply the 16 bit value by a constant
; void scale(u16 n)
zscale
 jsr @3
 stax scalexn
; if (n == 1) return;
 jsr rucmc
 .word 1
 beq @2
; load();
 jsr zload
; if (n == 2) e(" jsr rdbl");
 ldax scalexn
 jsr rucmc
 .word 2
 bne @1
 jsr rstr
 .text " jsr rdbl",0
 jsr ze
 jmp @2
; else {
;   math(2, HMUL);
@1 lda #2
 phax
 lda #khmul
 jsr zmath
;   e1("c\n .word %n", n);
 jsr rstr
 .text "c",13," .word %n",0
 phax
 ldax scalexn
 jsr ze1
@2 jsr rrest
 .word scalexn
 .byte 2
@3 jsr rsave
 .word scalexn
 .byte 2
