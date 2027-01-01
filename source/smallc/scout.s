; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: output and messages
; ----------------------------------
; codes a c64 keyboard can type for { } | ~
; u8 fixch(u8 c)
zfixch
 sta fixchxc
; if (c == 0xdb) return 0x7b;
 cmp #219
 bne @1
 lda #123
 rts
; if (c == 0xdd) return 0x7d;
@1 lda fixchxc
 cmp #221
 bne @2
 lda #125
 rts
; if (c == 0xdc) return 0x7c;
@2 lda fixchxc
 cmp #220
 bne @3
 lda #124
 rts
; if (c == 0xde || c == 255) return 0x7e;
@3 lda fixchxc
 cmp #222
 beq @4
 lda fixchxc
 cmp #255
 bne @5
@4 lda #126
 rts
; return c;
@5 lda fixchxc
 rts
; ----------------------------------
; u8 tochar(u8 c)
ztochar
 sta tocharxc
; return c;
 rts
; ----------------------------------
; ------------------------------------------------ output
; void flushout()
zflushout
; if (op) {
 lda zop
 beq @2
;   if (dwrite(3, obuf, op) != op) { print("disk error\n"); quit(1); }
 lda #3
 phax
 ldaxi zobuf
 phax
 lda zop
 ldx #0
 jsr zdwrite
 jsr rucmb
 .word zop
 beq @1
 jsr rstr
 .text "disk error",13,0
 jsr zprint
 lda #1
 jsr zquit
@1
; nout += op;
@2 jsr wld4
 .word znout
 jsr wph4
 lda zop
 ldx #0
 jsr wexu
 jsr wp4u
 jsr dadd
 jsr wst4
 .word znout
; op = 0;
 lda #0
 sta zop
 rts
; ----------------------------------
; void oc(u8 c)
zoc
 sta ocxc
; if (mute) return;
 lda zmute
 beq @1
 rts
; obuf[op++] = c;
@1 lda zop
 inc zop
 tay
 lda ocxc
 sta zobuf,y
; if (op == 254) flushout();
 lda zop
 cmp #254
 bne @2
 jsr zflushout
@2 rts
; ----------------------------------
; void os(u8 *s)
zos
 stax osxs
; while (*s) oc(*s++);
@1 ldax osxs
 jsr rldb
 beq @2
 ldax osxs
 incw osxs
 jsr rldb
 jsr zoc
 jmp @1
@2 rts
; ----------------------------------
; void on(u16 n)
zon
 jsr @2
 stax onxn
; if (n > 9) on(n / 10);
 jsr rurcc
 .word 9
 bcs @1
 ldax onxn
 jsr rudvc
 .word 10
 jsr zon
; oc((u8)(n % 10) + '0');
@1 ldax onxn
 jsr rumdc
 .word 10
 clc
 adc #'0'
 jsr zoc
 jsr rrest
 .word onxn
 .byte 2
@2 jsr rsave
 .word onxn
 .byte 2
; ----------------------------------
; void onl(u16 n)
zonl
 jsr @1
 stax onlxn
; on(n); oc(CR);
 jsr zon
 lda #kcr
 jsr zoc
 jsr rrest
 .word onlxn
 .byte 2
@1 jsr rsave
 .word onlxn
 .byte 2
; ----------------------------------
; void opf()
zopf
; oc(pf);
 lda zpf
 jsr zoc
; if (pf2) oc(pf2);
 lda zpf2
 beq @1
 lda zpf2
 jsr zoc
@1 rts
; ----------------------------------
; void olab(u16 n)
zolab
 jsr @1
 stax olabxn
; oc('l'); opf(); on(n);
 lda #'l'
 jsr zoc
 jsr zopf
 ldax olabxn
 jsr zon
 jsr rrest
 .word olabxn
 .byte 2
@1 jsr rsave
 .word olabxn
 .byte 2
; ----------------------------------
; name of the variable vs, plus offset n
; void oname(u16 n)
zoname
 jsr @6
 stax onamexn
; c = sclass[vs];
 ldax zvs
 jsr rplus
 .word zsclass
 jsr rldb
 sta onamexc
; if (c == CLOC) { oc('f'); opf(); on(curfn); n = n + sval[vs]; }
 cmp #kcloc
 bne @1
 lda #'f'
 jsr zoc
 jsr zopf
 lda zcurfn
 ldx #0
 jsr zon
 ldax onamexn
 phax
 ldax zvs
 jsr rplu2
 .word zsval
 jsr rldw
 jsr radds
 stax onamexn
 jmp @4
; else if (c == CSTA) olab(sval[vs]);
@1 lda onamexc
 cmp #kcsta
 bne @2
 ldax zvs
 jsr rplu2
 .word zsval
 jsr rldw
 jsr zolab
 jmp @3
; else { oc('z'); os(pool + sname[vs]); }
@2 lda #'z'
 jsr zoc
 ldaxi zpool
 phax
 ldax zvs
 jsr rplu2
 .word zsname
 jsr rldw
 jsr radds
 jsr zos
@3
; if (n) { oc('+'); on(n); }
@4 lda onamexn
 ora onamexn+1
 beq @5
 lda #'+'
 jsr zoc
 ldax onamexn
 jsr zon
@5 jsr rrest
 .word onamexn
 .byte 3
@6 jsr rsave
 .word onamexn
 .byte 3
; ----------------------------------
; void flushp()
zflushp
; p = pend;
 lda zpend
 sta flushpxp
; pend = 0;
 lda #0
 sta zpend
; if (p == 1) os(" pha\n txa\n pha\n");
 lda flushpxp
 cmp #1
 bne @1
 jsr rstr
 .text " pha",13," txa",13," pha",13,0
 jmp zos
; else if (p == 2) os(" pha\n");
@1 lda flushpxp
 cmp #2
 bne @2
 jsr rstr
 .text " pha",13,0
 jmp zos
; else if (p == 3) os(" jsr wph4\n");
@2 lda flushpxp
 cmp #3
 bne @3
 jsr rstr
 .text " jsr wph4",13,0
 jmp zos
; else if (p == 4) os(" jsr wph8\n");
@3 lda flushpxp
 cmp #4
 bne @4
 jsr rstr
 .text " jsr wph8",13,0
 jsr zos
@4 rts
; ----------------------------------
; one or more instructions. in s: %m operand, %h its high byte, %o
; operand or constant or register, %n the number en, %l label en,
; %c the low 16 bits of the constant
; void e(u8 *s)
ze
 jsr @12
 stax exs
; if (pend) flushp();
 lda zpend
 beq @1
 jsr zflushp
; cflag = 0;
@1 lda #0
 sta zcflag
; while (c = *s++) {
@2 ldax exs
 incw exs
 jsr rldb
 sta exc
 lda exc
 jeq @11
;   if (c != '%') oc(c);
 lda exc
 cmp #'%'
 beq @3
 lda exc
 jsr zoc
 jmp @2
;   else {
;     c = *s++;
@3 ldax exs
 incw exs
 jsr rldb
 sta exc
;     if (c == 'o') {
 cmp #'o'
 bne @6
;       if (vk == CST) { oc('#'); on((u8)cv); }
 lda zvk
 cmp #kcst
 bne @4
 lda #'#'
 jsr zoc
 lda zcv
 ldx #0
 jsr zon
 jmp @2
;       else if (vk == REG) os("rt");
@4 lda zvk
 cmp #kreg
 bne @5
 jsr rstr
 .text "rt",0
 jsr zos
 jmp @2
;       else oname(vv);
@5 ldax zvv
 jsr zoname
 jmp @2
;     else if (c == 'm') oname(vv);
@6 lda exc
 cmp #'m'
 bne @7
 ldax zvv
 jsr zoname
 jmp @2
;     else if (c == 'h') oname(vv + 1);
@7 lda exc
 cmp #'h'
 bne @8
 ldax zvv
 jsr raddc
 .word 1
 jsr zoname
 jmp @2
;     else if (c == 'c') on((u16)cv);
@8 lda exc
 cmp #'c'
 bne @9
 ldax zcv
 jsr zon
 jmp @2
;     else if (c == 'n') on(en);
@9 lda exc
 cmp #'n'
 bne @10
 ldax zen
 jsr zon
 jmp @2
;     else olab(en);
@10 ldax zen
 jsr zolab
 jmp @2
; oc(CR);
@11 lda #kcr
 jsr zoc
 jsr rrest
 .word exs
 .byte 3
@12 jsr rsave
 .word exs
 .byte 3
; ----------------------------------
; void e1(u8 *s, u16 n)
ze1
 jsr @1
 jsr rargs
 .byte 4
 .word e1xs
; en = n;
 ldax e1xn
 stax zen
; e(s);
 ldax e1xs
 jsr ze
 jsr rrest
 .word e1xs
 .byte 4
@1 jsr rsave
 .word e1xs
 .byte 4
; ----------------------------------
; void jump(u16 n)
zjump
 jsr @1
 stax jumpxn
; e1(" jmp %l", n);
 jsr rstr
 .text " jmp %l",0
 phax
 ldax jumpxn
 jsr ze1
 jsr rrest
 .word jumpxn
 .byte 2
@1 jsr rsave
 .word jumpxn
 .byte 2
; ----------------------------------
; void place(u16 n)
zplace
 jsr @2
 stax placexn
; if (pend) flushp();
 lda zpend
 beq @1
 jsr zflushp
; cflag = 0;
@1 lda #0
 sta zcflag
; olab(n);
 ldax placexn
 jsr zolab
; oc(CR);
 lda #kcr
 jsr zoc
 jsr rrest
 .word placexn
 .byte 2
@2 jsr rsave
 .word placexn
 .byte 2
; ----------------------------------
; n bytes of the constant
; void cwords(u8 n)
zcwords
 jsr @3
 sta cwordsxn
; p = (u16 *)&cv;
 ldaxi zcv
 stax cwordsxp
; os(" .word ");
 jsr rstr
 .text " .word ",0
 jsr zos
; while (1) {
;   on(*p++);
@1 ldax cwordsxp
 jsr rincm
 .word cwordsxp,2
 jsr rldw
 jsr zon
;   n -= 2;
 lda cwordsxn
 sec
 sbc #2
 sta cwordsxn
;   if (n == 0) break;
 cmp #0
 beq @2
;   oc(',');
 lda #44
 jsr zoc
 jmp @1
; oc(CR);
@2 lda #kcr
 jsr zoc
 jsr rrest
 .word cwordsxn
 .byte 4
@3 jsr rsave
 .word cwordsxn
 .byte 4
; ----------------------------------
; void where()
zwhere
; errors++;
 inc zerrors
; print(files + depth * 17);
 ldaxi zfiles
 phax
 lda zdepth
 ldx #17
 jsr bmlw
 jsr radds
 jsr zprint
; print(" ");
 jsr rstr
 .text " ",0
 jsr zprint
; putdec(lineno);
 ldax zlineno
 jsr zputdec
; print(": ");
 jsr rstr
 .text ": ",0
 jmp zprint
; ----------------------------------
; void enough()
zenough
; putch(CR);
 lda #kcr
 jsr zputch
; if (errors > 20) { flushout(); quit(1); }
 lda zerrors
 cmp #21
 bcc @1
 jsr zflushout
 lda #1
 jsr zquit
@1 rts
; ----------------------------------
; void error(u8 *s)
zerror
 stax errorxs
; where();
 jsr zwhere
; print(s);
 ldax errorxs
 jsr zprint
; print(" ");
 jsr rstr
 .text " ",0
 jsr zprint
; if (tok == ID) print(name);
 lda ztok
 cmp #kid
 bne @1
 ldaxi zname
 jsr zprint
; enough();
@1 jmp zenough
; ----------------------------------
; void fatal(u8 *s)
zfatal
 stax fatalxs
; error(s);
 jsr zerror
; quit(1);
 lda #1
 jmp zquit
; ----------------------------------
; u16 sizeoft(u8 t)
zsizeoft
 sta sizeoftxt
; if (t >= PTR) return 2;
 cmp #kptr
 bcc @1
 ldaxi 2
 rts
; if (t > S64) return ssize[t];
@1 lda sizeoftxt
 cmp #9
 bcc @2
 lda sizeoftxt
 ldx #0
 jsr rplu2
 .word zssize
 jsr rldw
 rts
; return tsize[t];
@2 lda sizeoftxt
 tay
 lda ztsize,y
 ldx #0
 rts
; ----------------------------------
; void tname(u8 t)
ztname
 sta tnamext
; if (t >= PTR) print("pointer");
 cmp #kptr
 bcc @1
 jsr rstr
 .text "pointer",0
 jmp zprint
; else if (t > S64) print("struct");
@1 lda tnamext
 cmp #9
 bcc @2
 jsr rstr
 .text "struct",0
 jmp zprint
; else if (t == 0) print("void");
@2 lda tnamext
 bne @3
 jsr rstr
 .text "void",0
 jmp zprint
; else {
;   if (t & 1) putch('u');
@3 lda tnamext
 and #1
 tay
 beq @4
 lda #'u'
 jsr zputch
 jmp @5
;   else putch('s');
@4 lda #'s'
 jsr zputch
;   putdec(tsize[t] * 8);
@5 lda tnamext
 tay
 lda ztsize,y
 ldx #8
 jsr bmlw
 jmp zputdec
; ----------------------------------
; void badtypes(u8 a, u8 b, u8 *s)
zbadtypes
 jsr rargs
 .byte 6
 .word badtypesxa
; where();
 jsr zwhere
; tname(a);
 lda badtypesxa
 jsr ztname
; print(*s == 'n' ? " to " : " and ");
 ldax badtypesxs
 jsr rldb
 cmp #'n'
 bne @1
 jsr rstr
 .text " to ",0
 jmp @2
@1 jsr rstr
 .text " and ",0
@2 jsr zprint
; tname(b);
 lda badtypesxb
 jsr ztname
; print(": ");
 jsr rstr
 .text ": ",0
 jsr zprint
; print(s);
 ldax badtypesxs
 jsr zprint
; enough();
 jmp zenough
