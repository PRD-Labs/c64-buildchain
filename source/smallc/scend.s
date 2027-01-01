; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: the end, and main
; ----------------------------------
; a function needs its variables saved if it can be entered again
; before it is done. take away what cannot be part of a circle
; void circles()
zcircles
; i = 0;
 lda #0
 sta circlesxi
; while (i < nfn) fmark[i++] = 1;
@1 lda circlesxi
 cmp znfn
 bcs @2
 lda circlesxi
 inc circlesxi
 tay
 lda #1
 sta zfmark,y
 jmp @1
; do {
@2
;   i = 0;
@3 lda #0
 sta circlesxi
;   while (i < nfn) { fmark[i] &= 1; i++; }
@4 lda circlesxi
 cmp znfn
 bcs @5
 lda circlesxi
 ldx #0
 jsr rplus
 .word zfmark
 jsr rdup
 jsr rldb
 and #1
 jsr rstb
 inc circlesxi
 jmp @4
;   j = 0;
@5 ldaxi 0
 stax circlesxj
;   while (j < nedge) {
@6 ldax circlesxj
 jsr rucmm
 .word znedge
 jcs @7
;     f = ecall[j];
 ldax circlesxj
 jsr rplus
 .word zecall
 jsr rldb
 sta circlesxf
;     n = edest[j++];
 ldax circlesxj
 incw circlesxj
 jsr rplus
 .word zedest
 jsr rldb
 sta circlesxn
;     if (fmark[f] & 1 && fmark[n] & 1) {
 lda circlesxf
 tay
 lda zfmark,y
 and #1
 tay
 beq @6
 lda circlesxn
 tay
 lda zfmark,y
 and #1
 tay
 beq @6
;       fmark[f] |= 2;
 lda circlesxf
 ldx #0
 jsr rplus
 .word zfmark
 jsr rdup
 jsr rldb
 ora #2
 jsr rstb
;       fmark[n] |= 4;
 lda circlesxn
 ldx #0
 jsr rplus
 .word zfmark
 jsr rdup
 jsr rldb
 ora #4
 jsr rstb
 jmp @6
;   n = 0;
@7 lda #0
 sta circlesxn
;   i = 0;
 lda #0
 sta circlesxi
;   while (i < nfn) {
@8 lda circlesxi
 cmp znfn
 bcs @10
;     f = fmark[i];
 lda circlesxi
 tay
 lda zfmark,y
 sta circlesxf
;     if (f & 1 && f != 7) { fmark[i] = 0; n = 1; }
 and #1
 tay
 beq @9
 lda circlesxf
 cmp #7
 beq @9
 lda circlesxi
 tay
 lda #0
 sta zfmark,y
 lda #1
 sta circlesxn
;     i++;
@9 inc circlesxi
 jmp @8
@10 lda circlesxn
 jne @3
 rts
; ----------------------------------
; void hook(u8 *s, u8 c, u8 i)
zhook
 jsr rargs
 .byte 6
 .word hookxs
; oc(c); opf(); on(i);
 lda hookxc
 jsr zoc
 jsr zopf
 lda hookxi
 ldx #0
 jsr zon
; if (fmark[i] == 0 || fsize[i] == 0) { os(" = rrts\n"); return; }
 lda hookxi
 tay
 lda zfmark,y
 beq @1
 lda hookxi
 ldx #0
 jsr rplu2
 .word zfsize
 jsr rldw
 jsr rucmc
 .word 0
 bne @2
@1 jsr rstr
 .text " = rrts",13,0
 jmp zos
; os(" jsr "); os(s);
@2 jsr rstr
 .text " jsr ",0
 jsr zos
 ldax hookxs
 jsr zos
; os("\n .word f"); opf(); on(i);
 jsr rstr
 .text 13," .word f",0
 jsr zos
 jsr zopf
 lda hookxi
 ldx #0
 jsr zon
; os("\n .byte "); onl(fsize[i]);
 jsr rstr
 .text 13," .byte ",0
 jsr zos
 lda hookxi
 ldx #0
 jsr rplu2
 .word zfsize
 jsr rldw
 jsr zonl
; if (fsize[i] > 255) { tok = 0; print(pool + sname[fsym[i]]); error(" is recursive, and has over 255 bytes of variables"); }
 lda hookxi
 ldx #0
 jsr rplu2
 .word zfsize
 jsr rldw
 jsr rurcc
 .word 255
 bcs @3
 lda #0
 sta ztok
 ldaxi zpool
 phax
 lda hookxi
 ldx #0
 jsr rplu2
 .word zfsym
 jsr rldw
 jsr rplu2
 .word zsname
 jsr rldw
 jsr radds
 jsr zprint
 jsr rstr
 .text " is recursive, and has over 255 bytes of variables",0
 jsr zerror
@3 rts
; ----------------------------------
; void incl(u8 *s)
zincl
 stax inclxs
; os(" .include \""); os(s); os("\"\n");
 jsr rstr
 .text " .include ",34,0
 jsr zos
 ldax inclxs
 jsr zos
 jsr rstr
 .text 34,13,0
 jmp zos
; ----------------------------------
; .ifdef uname
; void unless(u16 s)
zunless
 stax unlessxs
; os(" .ifdef u"); os(pool + sname[s]); oc(CR);
 jsr rstr
 .text " .ifdef u",0
 jsr zos
 ldaxi zpool
 phax
 ldax unlessxs
 jsr rplu2
 .word zsname
 jsr rldw
 jsr radds
 jsr zos
 lda #kcr
 jmp zoc
; ----------------------------------
; void used(u16 s)
zused
 stax usedxs
; oc('u'); os(pool + sname[s]); os(" .set 1\n");
 lda #'u'
 jsr zoc
 ldaxi zpool
 phax
 ldax usedxs
 jsr rplu2
 .word zsname
 jsr rldw
 jsr radds
 jsr zos
 jsr rstr
 .text " .set 1",13,0
 jmp zos
; ----------------------------------
; the math routines that were called
; void needs()
zneeds
; r = 0;
 lda #0
 sta needsxr
; while (r < 4) {
@1 lda needsxr
 cmp #4
 jcs @10
;   any = 0;
 lda #0
 sta needsxany
;   h = 0;
 lda #0
 sta needsxh
;   while (h < NH) {
@2 lda needsxh
 cmp #knh
 jcs @7
;     i = (u8)(r * NH) + h;
 lda needsxr
 ldx #knh
 jsr bmlw
 clc
 adc needsxh
 sta needsxi
;     if (hused[i] || allmath & (1 << r)) {
 tay
 lda zhused,y
 bne @3
 lda zallmath
 pha
 lda needsxr
 tax
 lda #1
 jsr bshl
 jsr rp1
 stx rt
 and rt
 tay
 beq @6
;       any = 1;
@3 lda #1
 sta needsxany
;       oc('n'); oc(hlet[r]);
 lda #'n'
 jsr zoc
 lda needsxr
 tay
 lda zhlet,y
 jsr zoc
;       i = (u8)(h * 3);
 lda needsxh
 ldx #3
 jsr bmlw
 sta needsxi
;       k = 0;
 lda #0
 sta needsxk
;       while (k++ < 3) oc(hname[i++]);
@4 lda needsxk
 inc needsxk
 cmp #3
 bcs @5
 lda needsxi
 inc needsxi
 tay
 lda zhname,y
 jsr zoc
 jmp @4
;       os(" .set 1\n");
@5 jsr rstr
 .text " .set 1",13,0
 jsr zos
;     h++;
@6 inc needsxh
 jmp @2
;   if (any) {
@7 lda needsxany
 beq @9
;     os("nmath"); on((u8)(8 << r)); os(" .set 1\n");
 jsr rstr
 .text "nmath",0
 jsr zos
 lda needsxr
 tax
 lda #8
 jsr bshl
 ldx #0
 jsr zon
 jsr rstr
 .text " .set 1",13,0
 jsr zos
;     if (r > 1) wide = 1;
 lda needsxr
 cmp #2
 bcc @8
 lda #1
 sta zwide
@8
;   r++;
@9 inc needsxr
 jmp @1
; if (wide) os("nwide .set 1\n");
@10 lda zwide
 beq @11
 jsr rstr
 .text "nwide .set 1",13,0
 jsr zos
@11 rts
; ----------------------------------
; void inclif(u8 *n, u8 *s)
zinclif
 jsr rargs
 .byte 4
 .word inclifxn
; os(" .ifdef "); os(n); oc(CR);
 jsr rstr
 .text " .ifdef ",0
 jsr zos
 ldax inclifxn
 jsr zos
 lda #kcr
 jsr zoc
; incl(s);
 ldax inclifxs
 jsr zincl
; os(" .endif\n");
 jsr rstr
 .text " .endif",13,0
 jmp zos
; ----------------------------------
; the libraries. the lists of who needs whom (name.n) come first
; void mathlibs()
zmathlibs
; needs();
 jsr zneeds
; k = 2;                                /* twice, as they may use each other */
 lda #2
 sta mathlibsxk
; do {
;   i = 0;
@1 lda #0
 sta mathlibsxi
;   while (i < nlib) {
@2 lda mathlibsxi
 cmp znlib
 jcs @5
;     p = pool + libs[i++];
 ldaxi zpool
 phax
 lda mathlibsxi
 inc mathlibsxi
 ldx #0
 jsr rplu2
 .word zlibs
 jsr rldw
 jsr radds
 stax mathlibsxp
;     while (*p) p++;
@3 ldax mathlibsxp
 jsr rldb
 beq @4
 incw mathlibsxp
 jmp @3
;     if ((*(p - 1) == 'n') == (k != 0)) incl(pool + libs[(u16)i - 1]);
@4 ldax mathlibsxp
 jsr rsubc
 .word 1
 jsr rldb
 cmp #'n'
 jsr rflg0
 pha
 lda mathlibsxk
 cmp #0
 jsr rflg1
 jsr rp1
 stx rt
 cmp rt
 bne @2
 ldaxi zpool
 phax
 lda mathlibsxi
 ldx #0
 jsr rsubc
 .word 1
 jsr rplu2
 .word zlibs
 jsr rldw
 jsr radds
 jsr zincl
 jmp @2
@5 lda mathlibsxk
 dec mathlibsxk
 tay
 jne @1
; } while (k--);
; inclif("nmath8", "math8.s");
 jsr rstr
 .text "nmath8",0
 phax
 jsr rstr
 .text "math8.s",0
 jsr zinclif
; incl("math16.s");
 jsr rstr
 .text "math16.s",0
 jsr zincl
; inclif("nwide", "wide.s");
 jsr rstr
 .text "nwide",0
 phax
 jsr rstr
 .text "wide.s",0
 jsr zinclif
; inclif("nmath32", "math32.s");
 jsr rstr
 .text "nmath32",0
 phax
 jsr rstr
 .text "math32.s",0
 jsr zinclif
; inclif("nmath64", "math64.s");
 jsr rstr
 .text "nmath64",0
 phax
 jsr rstr
 .text "math64.s",0
 jsr zinclif
 rts
; ----------------------------------
; the variables. high: the large arrays that fit in high memory, or
; if it is 0 all that are left
; void globals(u8 high)
zglobals
 sta globalsxhigh
; room = HIGHEND - HIGH;
 ldaxi 12160
 stax globalsxroom
; s = 1;
 ldaxi 1
 stax globalsxs
; while (s <= nsym) {
@1 ldax globalsxs
 jsr rurcm
 .word znsym
 jcc @8
;   if (sclass[s] == CGLO && (sflag[s] & (FEXT | FDATA)) == 0) {
 ldax globalsxs
 jsr rplus
 .word zsclass
 jsr rldb
 cmp #kcglo
 jne @7
 ldax globalsxs
 jsr rplus
 .word zsflag
 jsr rldb
 and #12
 cmp #0
 jne @7
;     n = sizeoft(stype[s]);
 ldax globalsxs
 jsr rplus
 .word zstype
 jsr rldb
 jsr zsizeoft
 stax globalsxn
;     if (sdim[s]) n = (u16)(n * sdim[s]);
 ldax globalsxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stx rt
 ora rt
 beq @2
 ldax globalsxn
 phax
 ldax globalsxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rmuls
 stax globalsxn
;     if (high == 0 || sdim[s] != 0 && n > 255 && n <= room) {
@2 lda globalsxhigh
 beq @3
 ldax globalsxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rucmc
 .word 0
 jeq @6
 ldax globalsxn
 jsr rurcc
 .word 255
 bcs @6
 ldax globalsxn
 jsr rurcm
 .word globalsxroom
 bcc @6
;       vs = s;
@3 ldax globalsxs
 stax zvs
;       oname(0);
 ldaxi 0
 jsr zoname
;       if (islib) fill(n);
 lda zislib
 beq @4
 ldax globalsxn
 jsr zfill
 jmp @5
;       else { os(" .ds "); onl(n); }
@4 jsr rstr
 .text " .ds ",0
 jsr zos
 ldax globalsxn
 jsr zonl
;       room -= n;
@5 ldax globalsxroom
 jsr rsubm
 .word globalsxn
 stax globalsxroom
;       sflag[s] |= FDATA;              /* it has its place */
 ldax globalsxs
 jsr rplus
 .word zsflag
 jsr rdup
 jsr rldb
 ora #kfdata
 jsr rstb
@6
;   s++;
@7 incw globalsxs
 jmp @1
@8 rts
; ----------------------------------
; void finish()
zfinish
; circles();
 jsr zcircles
; i = 0;
 lda #0
 sta finishxi
; while (i < nfn) {
@1 lda finishxi
 cmp znfn
 jcs @6
;   s = fsym[i];
 lda finishxi
 ldx #0
 jsr rplu2
 .word zfsym
 jsr rldw
 stax finishxs
;   if (sflag[s] & FDEF) {
 jsr rplus
 .word zsflag
 jsr rldb
 and #kfdef
 tay
 beq @3
;     if (islib) unless(s);
 lda zislib
 beq @2
 ldax finishxs
 jsr zunless
;     hook("rsave", 's', i);
@2 jsr rstr
 .text "rsave",0
 phax
 lda #'s'
 phax
 lda finishxi
 jsr zhook
;     hook("rrest", 'r', i);
 jsr rstr
 .text "rrest",0
 phax
 lda #'r'
 phax
 lda finishxi
 jsr zhook
;     if (islib) os(" .endif\n");
 lda zislib
 beq @5
 jsr rstr
 .text " .endif",13,0
 jsr zos
 jmp @5
;   else if (sflag[s] & FUSED && ovl == 0 && islib == 0) used(s);
@3 ldax finishxs
 jsr rplus
 .word zsflag
 jsr rldb
 and #kfused
 tay
 beq @4
 ldax zovl
 jsr rucmc
 .word 0
 bne @4
 lda zislib
 bne @4
 ldax finishxs
 jsr zused
@4
;   i++;
@5 inc finishxi
 jmp @1
; if (islib) { globals(0); return; }
@6 lda zislib
 beq @7
 lda #0
 jmp zglobals
; if (ovl == 0) mathlibs();
@7 ldax zovl
 jsr rucmc
 .word 0
 bne @8
 jsr zmathlibs
; if (allram) {
@8 lda zallram
 beq @9
;   os(" .var "); onl(HIGH);
 jsr rstr
 .text " .var ",0
 jsr zos
 ldaxi 53248
 jsr zonl
;   os("ahigh .ds 0\n");
 jsr rstr
 .text "ahigh .ds 0",13,0
 jsr zos
;   globals(1);
 lda #1
 jsr zglobals
;   os("thigh .ds 0\n");
 jsr rstr
 .text "thigh .ds 0",13,0
 jsr zos
; os("e"); opf(); os("nd\n .var e"); opf(); os("nd\n");
@9 jsr rstr
 .text "e",0
 jsr zos
 jsr zopf
 jsr rstr
 .text "nd",13," .var e",0
 jsr zos
 jsr zopf
 jsr rstr
 .text "nd",13,0
 jsr zos
; i = 0;
 lda #0
 sta finishxi
; while (i < nfn) {
@10 lda finishxi
 cmp znfn
 bcs @12
;   if (fsize[i]) { oc('f'); opf(); on(i); os(" .ds "); onl(fsize[i]); }
 lda finishxi
 ldx #0
 jsr rplu2
 .word zfsize
 jsr rldw
 stx rt
 ora rt
 beq @11
 lda #'f'
 jsr zoc
 jsr zopf
 lda finishxi
 ldx #0
 jsr zon
 jsr rstr
 .text " .ds ",0
 jsr zos
 lda finishxi
 ldx #0
 jsr rplu2
 .word zfsize
 jsr rldw
 jsr zonl
;   i++;
@11 inc finishxi
 jmp @10
; globals(0);
@12 lda #0
 jsr zglobals
; oc('t'); opf(); os("top .ds 0\n");
 lda #'t'
 jsr zoc
 jsr zopf
 jsr rstr
 .text "top .ds 0",13,0
 jsr zos
; if (ovl == 0) os(" .if tatop>sbase\n .error \"program too big\"\n .endif\n");
 ldax zovl
 jsr rucmc
 .word 0
 bne @13
 jsr rstr
 .text " .if tatop>sbase",13," .error ",34,"program too big",34,13," .endif",13,0
 jsr zos
@13 rts
; ----------------------------------
; the second file of a library. those who call come after those who are
; called, so it starts at the end. twice, for calls the other way
; void whoneeds()
zwhoneeds
; os("; who needs whom\n");
 jsr rstr
 .text "; who needs whom",13,0
 jsr zos
; k = 2;
 lda #2
 sta whoneedsxk
; while (k--) {
@1 lda whoneedsxk
 dec whoneedsxk
 tay
 jeq @7
;   i = nfn;
 lda znfn
 sta whoneedsxi
;   while (i--) {
@2 lda whoneedsxi
 dec whoneedsxi
 tay
 beq @1
;     any = 0;
 lda #0
 sta whoneedsxany
;     j = 0;
 ldaxi 0
 stax whoneedsxj
;     while (j < nedge) {
@3 ldax whoneedsxj
 jsr rucmm
 .word znedge
 bcs @6
;       if (ecall[j] == i && edest[j] != i) {
 ldax whoneedsxj
 jsr rplus
 .word zecall
 jsr rldb
 cmp whoneedsxi
 bne @5
 ldax whoneedsxj
 jsr rplus
 .word zedest
 jsr rldb
 cmp whoneedsxi
 beq @5
;         if (any == 0) unless(fsym[i]);
 lda whoneedsxany
 bne @4
 lda whoneedsxi
 ldx #0
 jsr rplu2
 .word zfsym
 jsr rldw
 jsr zunless
;         any = 1;
@4 lda #1
 sta whoneedsxany
;         used(fsym[edest[j]]);
 ldax whoneedsxj
 jsr rplus
 .word zedest
 jsr rldb
 ldx #0
 jsr rplu2
 .word zfsym
 jsr rldw
 jsr zused
;       j++;
@5 incw whoneedsxj
 jmp @3
;     if (any) os(" .endif\n");
@6 lda whoneedsxany
 jeq @2
 jsr rstr
 .text " .endif",13,0
 jsr zos
 jmp @2
@7 rts
; ----------------------------------
; the output file
; void openout(u8 *s)
zopenout
 stax openoutxs
; if (dopen(3, s, 1)) { print("cannot write "); print(s); quit(1); }
 lda #3
 phax
 ldax openoutxs
 phax
 lda #1
 jsr zdopen
 tay
 beq @1
 jsr rstr
 .text "cannot write ",0
 jsr zprint
 ldax openoutxs
 jsr zprint
 lda #1
 jsr zquit
@1 rts
; ----------------------------------
; void init()
zinit
; k = "void u8 s8 u16 s16 u32 s32 u64 s64 char int unsigned struct static extern const if else while do for return break continue switch case default sizeof enum carry overflow ";
 jsr rstr
 .text "void u8 s8 u16 s16 u32 s32 u64 s64 char int unsigned struct static extern const if else while do for return break continue switch case default sizeof enum carry overflow ",0
 stax initxk
; i = KW;
 lda #kkw
 sta initxi
; while (*k) {
@1 ldax initxk
 jsr rldb
 beq @4
;   n = 0;
 lda #0
 sta initxn
;   while (*k != ' ') name[n++] = *k++;
@2 ldax initxk
 jsr rldb
 cmp #32
 beq @3
 lda initxn
 inc initxn
 pha
 ldax initxk
 incw initxk
 jsr rldb
 jsr rp1
 tay
 txa
 sta zname,y
 jmp @2
;   k++;
@3 incw initxk
;   name[n] = 0;
 lda initxn
 tay
 lda #0
 sta zname,y
;   find(0);
 lda #0
 jsr zfind
;   add(CKEY, 0, i++, 0);
 lda #kckey
 phax
 lda #0
 phax
 lda initxi
 inc initxi
 ldx #0
 phax
 lda #0
 jsr zadd
 jmp @1
; nstruct = S64;
@4 lda #ks64
 sta znstruct
; pf = 'a';
 lda #'a'
 sta zpf
 rts
; ----------------------------------
; int main()
zmain
; print("prd labs small c\nsource: ");
 jsr rstr
 .text "prd labs small c",13,"source: ",0
 jsr zprint
; gets(files, 16);
 ldaxi zfiles
 phax
 lda #16
 jsr zgets
; print("masm source: ");
 jsr rstr
 .text "masm source: ",0
 jsr zprint
; gets(sbuf, 16);
 ldaxi zsbuf
 phax
 lda #16
 jsr zgets
; init();
 jsr zinit
; openin();
 jsr zopenin
; openout(sbuf);
 ldaxi zsbuf
 jsr zopenout
; os("; made by cc from "); os(files); oc(CR);
 jsr rstr
 .text "; made by cc from ",0
 jsr zos
 ldaxi zfiles
 jsr zos
 lda #kcr
 jsr zoc
; tok = 0;
 lda #0
 sta ztok
; next();
 jsr znext
; if (ovl == 0 && islib == 0) os(" .include \"crt.s\"\n");
 ldax zovl
 jsr rucmc
 .word 0
 bne @1
 lda zislib
 bne @1
 jsr rstr
 .text " .include ",34,"crt.s",34,13,0
 jsr zos
; while (tok) external();
@1
@2 lda ztok
 beq @3
 jsr zexternal
 jmp @2
; finish();
@3 jsr zfinish
; flushout();
 jsr zflushout
; dclose(3);
 lda #3
 jsr zdclose
; if (islib) {
 lda zislib
 beq @4
;   openout(pool + libn);
 ldaxi zpool
 jsr raddm
 .word zlibn
 jsr zopenout
;   whoneeds();
 jsr zwhoneeds
;   flushout();
 jsr zflushout
;   dclose(3);
 lda #3
 jsr zdclose
; putbig(nout);
@4 jsr wld4
 .word znout
 jsr wx4u
 jsr wph8
 jsr zputbig
; print(" bytes, ");
 jsr rstr
 .text " bytes, ",0
 jsr zprint
; putdec(errors);
 lda zerrors
 ldx #0
 jsr zputdec
; print(" errors\n");
 jsr rstr
 .text " errors",13,0
 jsr zprint
; return errors != 0;
 lda zerrors
 cmp #0
 jsr rflg1
 ldx #0
 rts
