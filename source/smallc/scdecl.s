; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: declarations
; ----------------------------------
; ------------------------------------------------ declarations
; void structdef(u8 id)
zstructdef
 jsr @5
 sta structdefxid
; z = 0;
 ldaxi 0
 stax structdefxz
; next();
 jsr znext
; while (tok != '}' && tok != 0) {
@1 lda ztok
 cmp #125
 jeq @4
 lda ztok
 jeq @4
;   b = basetype();
 jsr zbasetype
 sta structdefxb
;   do {
;     t = stars(b);
@2 lda structdefxb
 jsr zstars
 sta structdefxt
;     find(id);
 lda structdefxid
 jsr zfind
;     s = add(CMEM, t, z, id);
 lda #kcmem
 phax
 lda structdefxt
 phax
 ldax structdefxz
 phax
 lda structdefxid
 jsr zadd
 stax structdefxs
;     next();
 jsr znext
;     n = sizeoft(t);
 lda structdefxt
 jsr zsizeoft
 stax structdefxn
;     if (accept('[')) { sdim[s] = smallcon(); n = (u16)(n * sdim[s]); need(']'); }
 lda #'['
 jsr zaccept
 tay
 beq @3
 ldax structdefxs
 jsr rplu2
 .word zsdim
 phax
 jsr zsmallcon
 jsr rstw
 ldax structdefxn
 phax
 ldax structdefxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rmuls
 stax structdefxn
 lda #']'
 jsr zneed
;     z += n;
@3 ldax structdefxz
 jsr raddm
 .word structdefxn
 stax structdefxz
 lda #44
 jsr zaccept
 tay
 jne @2
;   } while (accept(','));
;   need(';');
 lda #59
 jsr zneed
 jmp @1
; next();
@4 jsr znext
; ssize[id] = z;
 lda structdefxid
 ldx #0
 jsr rplu2
 .word zssize
 phax
 ldax structdefxz
 jsr rstw
 jsr rrest
 .word structdefxid
 .byte 10
@5 jsr rsave
 .word structdefxid
 .byte 10
; ----------------------------------
; void fill(u16 n)
zfill
 jsr @1
 stax fillxn
; os(" .fill "); onl(n);
 jsr rstr
 .text " .fill ",0
 jsr zos
 ldax fillxn
 jsr zonl
 jsr rrest
 .word fillxn
 .byte 2
@1 jsr rsave
 .word fillxn
 .byte 2
; ----------------------------------
; the values of an array of d, or as many as there are. returns how many
; u16 iarray(u8 t, u16 d)
ziarray
 jsr @10
 jsr rargs
 .byte 4
 .word iarrayxt
; n = 0;
 ldaxi 0
 stax iarrayxn
; if (tok == STR && t == U8) {
 lda ztok
 cmp #kstr
 bne @1
 lda iarrayxt
 cmp #ku8
 bne @1
;   n = textout();
 jsr ztextout
 ldx #0
 stax iarrayxn
;   next();
 jsr znext
 jmp @6
; else {
;   i = accept('{');
@1 lda #123
 jsr zaccept
 sta iarrayxi
;   while (1) {
;     if (n) { if (accept(',') == 0) break; }
@2 lda iarrayxn
 ora iarrayxn+1
 beq @3
 lda #44
 jsr zaccept
 cmp #0
 beq @4
;     if (tok == '}') break;
@3 lda ztok
 cmp #125
 beq @4
;     ival(t);
 lda iarrayxt
 jsr zival
;     if (++n == d) break;
 incw iarrayxn
 ldax iarrayxn
 jsr rucmm
 .word iarrayxd
 bne @2
;   if (i) { accept(','); need('}'); }
@4 lda iarrayxi
 beq @5
 lda #44
 jsr zaccept
 lda #125
 jsr zneed
@5
; if (d != NONE && n < d) fill((u16)((d - n) * sizeoft(t)));
@6 ldax iarrayxd
 jsr rucmc
 .word knone
 beq @7
 ldax iarrayxn
 jsr rucmm
 .word iarrayxd
 bcs @7
 ldax iarrayxd
 jsr rsubm
 .word iarrayxn
 phax
 lda iarrayxt
 jsr zsizeoft
 jsr rmuls
 jsr zfill
 jmp @9
; else if (n > d) error("too many values");
@7 ldax iarrayxn
 jsr rurcm
 .word iarrayxd
 bcs @8
 jsr rstr
 .text "too many values",0
 jsr zerror
@8
; return n;
@9 ldax iarrayxn
 jsr rrest
 .word iarrayxt
 .byte 7
@10 jsr rsave
 .word iarrayxt
 .byte 7
; ----------------------------------
; one value of type t
; void ival(u8 t)
zival
 jsr @20
 sta ivalxt
; if (t > S64 && t < PTR) {
 cmp #9
 jcc @13
 lda ivalxt
 cmp #kptr
 jcs @13
;   i = accept('{');
 lda #123
 jsr zaccept
 sta ivalxi
;   done = 0;
 lda #0
 sta ivalxdone
;   s = 1;
 ldaxi 1
 stax ivalxs
;   while (s <= nsym) {
@1 ldax ivalxs
 jsr rurcm
 .word znsym
 jcc @12
;     if (sns[s] == t) {
 ldax ivalxs
 jsr rplus
 .word zsns
 jsr rldb
 cmp ivalxt
 jne @11
;       if (done == 1) { if (accept(',') == 0) done = 2; }
 lda ivalxdone
 cmp #1
 bne @3
 lda #44
 jsr zaccept
 cmp #0
 bne @2
 lda #2
 sta ivalxdone
@2
;       if (tok == '}') done = 2;
@3 lda ztok
 cmp #125
 bne @4
 lda #2
 sta ivalxdone
;       if (done == 2) fill(sdim[s] ? (u16)(sizeoft(stype[s]) * sdim[s]) : sizeoft(stype[s]));
@4 lda ivalxdone
 cmp #2
 bne @7
 ldax ivalxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stx rt
 ora rt
 beq @5
 ldax ivalxs
 jsr rplus
 .word zstype
 jsr rldb
 jsr zsizeoft
 phax
 ldax ivalxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rmuls
 jmp @6
@5 ldax ivalxs
 jsr rplus
 .word zstype
 jsr rldb
 jsr zsizeoft
@6 jsr zfill
 jmp @10
;       else {
;         done = 1;
@7 lda #1
 sta ivalxdone
;         if (sdim[s]) iarray(stype[s], sdim[s]);
 ldax ivalxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stx rt
 ora rt
 beq @8
 ldax ivalxs
 jsr rplus
 .word zstype
 jsr rldb
 phax
 ldax ivalxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr ziarray
 jmp @9
;         else ival(stype[s]);
@8 ldax ivalxs
 jsr rplus
 .word zstype
 jsr rldb
 jsr zival
@9
@10
;     s++;
@11 incw ivalxs
 jmp @1
;   if (i) { accept(','); need('}'); }
@12 lda ivalxi
 jeq @19
 lda #44
 jsr zaccept
 lda #125
 jsr zneed
;   return;
 jmp @19
; if (tok == STR) {
@13 lda ztok
 cmp #kstr
 bne @15
;   /* the text comes after all the values */
;   if (t < PTR) error("not a pointer");
 lda ivalxt
 cmp #kptr
 bcs @14
 jsr rstr
 .text "not a pointer",0
 jsr zerror
;   save(sbuf);
@14 ldaxi zsbuf
 jsr zsave
;   os(" .word "); olab(++label); oc(CR);
 jsr rstr
 .text " .word ",0
 jsr zos
 incw zlabel
 ldax zlabel
 jsr zolab
 lda #kcr
 jsr zoc
;   next();
 jsr znext
;   return;
 jmp @19
; binary(1);
@15 lda #1
 jsr zbinary
; if (vk == ADR) { check(t); e(" .word %m"); return; }
 lda zvk
 cmp #kadr
 bne @16
 lda ivalxt
 jsr zcheck
 jsr rstr
 .text " .word %m",0
 jsr ze
 jmp @19
; if (vk != CST) error("constant expected");
@16 lda zvk
 cmp #kcst
 beq @17
 jsr rstr
 .text "constant expected",0
 jsr zerror
; check(t);
@17 lda ivalxt
 jsr zcheck
; if (sizeoft(t) == 1) e1(" .byte %n", (u8)cv);
 lda ivalxt
 jsr zsizeoft
 jsr rucmc
 .word 1
 bne @18
 jsr rstr
 .text " .byte %n",0
 phax
 lda zcv
 ldx #0
 jsr ze1
 jmp @19
; else cwords((u8)sizeoft(t));
@18 lda ivalxt
 jsr zsizeoft
 jsr zcwords
@19 jsr rrest
 .word ivalxt
 .byte 6
@20 jsr rsave
 .word ivalxt
 .byte 6
; ----------------------------------
; void initial(u16 s)
zinitial
 jsr @7
 stax initialxs
; q = p = poolp;
 ldax zpoolp
 stax initialxp
 stax initialxq
; l = label;
 ldax zlabel
 stax initialxl
; vs = s;
 ldax initialxs
 stax zvs
; oname(0);
 ldaxi 0
 jsr zoname
; if (sdim[s]) {
 ldax initialxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stx rt
 ora rt
 beq @1
;   n = iarray(stype[s], sdim[s]);
 ldax initialxs
 jsr rplus
 .word zstype
 jsr rldb
 phax
 ldax initialxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr ziarray
 stax initialxn
;   if (sdim[s] == NONE) sdim[s] = n;
 ldax initialxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rucmc
 .word knone
 bne @2
 ldax initialxs
 jsr rplu2
 .word zsdim
 phax
 ldax initialxn
 jsr rstw
 jmp @2
; else ival(stype[s]);
@1 ldax initialxs
 jsr rplus
 .word zstype
 jsr rldb
 jsr zival
; while (p < poolp) {
@2
@3 ldax initialxp
 jsr rucmm
 .word zpoolp
 bcs @6
;   slen = 0;
 lda #0
 sta zslen
;   while (sbuf[slen] = pool[p++]) slen++;
@4 lda zslen
 pha
 ldax initialxp
 incw initialxp
 jsr rplus
 .word zpool
 jsr rldb
 jsr rp1
 tay
 txa
 sta zsbuf,y
 tay
 beq @5
 inc zslen
 jmp @4
;   olab(++l);
@5 incw initialxl
 ldax initialxl
 jsr zolab
;   textout();
 jsr ztextout
 jmp @3
; poolp = q;
@6 ldax initialxq
 stax zpoolp
; sflag[s] |= FDATA;
 ldax initialxs
 jsr rplus
 .word zsflag
 jsr rdup
 jsr rldb
 ora #kfdata
 jsr rstb
 jsr rrest
 .word initialxs
 .byte 10
@7 jsr rsave
 .word initialxs
 .byte 10
; ----------------------------------
; void local(u8 b)
zlocal
 jsr @14
 sta localxb
; st = isstat;
 lda zisstat
 sta localxst
; do {
;   t = stars(b);
@1 lda localxb
 jsr zstars
 sta localxt
;   if (tok != ID) error("name expected");
 lda ztok
 cmp #kid
 beq @2
 jsr rstr
 .text "name expected",0
 jsr zerror
;   if (t == 0) error("void variable");
@2 lda localxt
 bne @3
 jsr rstr
 .text "void variable",0
 jsr zerror
;   find(0);
@3 lda #0
 jsr zfind
;   s = add(CLOC, t, frame, 0);
 lda #kcloc
 phax
 lda localxt
 phax
 ldax zframe
 phax
 lda #0
 jsr zadd
 stax localxs
;   next();
 jsr znext
;   n = sizeoft(t);
 lda localxt
 jsr zsizeoft
 stax localxn
;   if (accept('[')) {
 lda #'['
 jsr zaccept
 tay
 beq @5
;     sdim[s] = NONE;
 ldax localxs
 jsr rplu2
 .word zsdim
 phax
 ldaxi 65535
 jsr rstw
;     if (tok != ']') { sdim[s] = smallcon(); n = (u16)(n * sdim[s]); }
 lda ztok
 cmp #']'
 beq @4
 ldax localxs
 jsr rplu2
 .word zsdim
 phax
 jsr zsmallcon
 jsr rstw
 ldax localxn
 phax
 ldax localxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rmuls
 stax localxn
;     need(']');
@4 lda #']'
 jsr zneed
;   if (st) {
@5 lda localxst
 jeq @8
;     /* it lives in the code, and is set once */
;     sclass[s] = CSTA;
 ldax localxs
 jsr rplus
 .word zsclass
 phax
 lda #kcsta
 jsr rstb
;     l = newlab();
 jsr znewlab
 stax localxl
;     sval[s] = newlab();
 ldax localxs
 jsr rplu2
 .word zsval
 phax
 jsr znewlab
 jsr rstw
;     jump(l);
 ldax localxl
 jsr zjump
;     if (tok == ASG) { next(); initial(s); }
 lda ztok
 cmp #kasg
 bne @6
 jsr znext
 ldax localxs
 jsr zinitial
 jmp @7
;     else { vs = s; oname(0); fill(n); }
@6 ldax localxs
 stax zvs
 ldaxi 0
 jsr zoname
 ldax localxn
 jsr zfill
;     place(l);
@7 ldax localxl
 jsr zplace
 jmp @13
;   else {
;     if (sdim[s] == NONE) error("size missing");
@8 ldax localxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rucmc
 .word knone
 bne @9
 jsr rstr
 .text "size missing",0
 jsr zerror
;     frame += n;
@9 ldax zframe
 jsr raddm
 .word localxn
 stax zframe
;     if (frame > maxframe) maxframe = frame;
 jsr rurcm
 .word zmaxframe
 bcs @10
 ldax zframe
 stax zmaxframe
;     if (tok == ASG) {
@10 lda ztok
 cmp #kasg
 bne @12
;       if (sdim[s]) error("only static arrays can have values:");
 ldax localxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stx rt
 ora rt
 beq @11
 jsr rstr
 .text "only static arrays can have values:",0
 jsr zerror
;       next();
@11 jsr znext
;       vctx = 0;
 lda #0
 sta zvctx
;       assign();
 jsr zassign
;       check(t);
 lda localxt
 jsr zcheck
;       conv(t);
 lda localxt
 jsr zconv
;       store(MEM, t, s, 0);
 lda #kmem
 phax
 lda localxt
 phax
 ldax localxs
 phax
 ldaxi 0
 jsr zstore
@12
@13 lda #44
 jsr zaccept
 tay
 jne @1
; } while (accept(','));
; need(';');
 lda #59
 jsr zneed
 jsr rrest
 .word localxb
 .byte 10
@14 jsr rsave
 .word localxb
 .byte 10
