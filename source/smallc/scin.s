; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: input, names, tokens
; ----------------------------------
; ------------------------------------------------ input
; s16 rdch()
zrdch
; if (ip == in) {
 lda zip
 cmp zin
 bne @2
;   in = (u8)dread(2, ibuf, 254);
 lda #2
 phax
 ldaxi zibuf
 phax
 ldaxi 254
 jsr zdread
 sta zin
;   ip = 0;
 lda #0
 sta zip
;   if (in == 0) return -1;
 lda zin
 bne @1
 ldaxi 65535
 rts
@1
; return ibuf[ip++];
@2 lda zip
 inc zip
 tay
 lda zibuf,y
 ldx #0
 rts
; ----------------------------------
; u8 rdline()
zrdline
; n = 0;
 ldaxi 0
 stax rdlinexn
; while (1) {
;   c = rdch();
@1 jsr zrdch
 stax rdlinexc
;   if (c < 0) {
 jsr rcmpc
 .word 0
 bcs @2
;     if (n) break;
 lda rdlinexn
 ora rdlinexn+1
 jne @4
;     line[0] = 0;
 lda #0
 sta zline
;     return 0;
 lda #0
 rts
;   if (c == CR) break;
@2 ldax rdlinexc
 jsr rucmc
 .word kcr
 beq @4
;   if (n < 255) line[n++] = fixch((u8)c);
 ldax rdlinexn
 jsr rucmc
 .word 255
 bcs @3
 ldax rdlinexn
 incw rdlinexn
 jsr rplus
 .word zline
 phax
 lda rdlinexc
 jsr zfixch
 jsr rstb
 jmp @1
;   else if (n == 255) { n++; error("line too long"); }
@3 ldax rdlinexn
 jsr rucmc
 .word 255
 bne @1
 incw rdlinexn
 jsr rstr
 .text "line too long",0
 jsr zerror
 jmp @1
; if (n > 255) n = 255;
@4 ldax rdlinexn
 jsr rurcc
 .word 255
 bcs @5
 ldaxi 255
 stax rdlinexn
; line[n] = 0;
@5 ldax rdlinexn
 jsr rplus
 .word zline
 phax
 lda #0
 jsr rstb
; lp = 0;
 ldaxi 0
 stax zlp
; lineno++;
 incw zlineno
; return 1;
 lda #1
 rts
; ----------------------------------
; void openin()
zopenin
; ip = in = 0;
 lda #0
 sta zin
 sta zip
; if (dopen(2, files + depth * 17, 0)) fatal("cannot open file");
 lda #2
 phax
 ldaxi zfiles
 phax
 lda zdepth
 ldx #17
 jsr bmlw
 jsr radds
 phax
 lda #0
 jsr zdopen
 tay
 beq @1
 jsr rstr
 .text "cannot open file",0
 jsr zfatal
@1 rts
; ----------------------------------
; u8 streq(u8 *a, u8 *b)
zstreq
 jsr rargs
 .byte 4
 .word streqxa
; while (*a == *b) {
@1 ldax streqxa
 jsr rldb
 pha
 ldax streqxb
 jsr rldb
 jsr rp1
 stx rt
 cmp rt
 bne @3
;   if (*a == 0) return 1;
 ldax streqxa
 jsr rldb
 cmp #0
 bne @2
 lda #1
 rts
;   a++; b++;
@2 incw streqxa
 incw streqxb
 jmp @1
; return 0;
@3 lda #0
 rts
; ----------------------------------
; void strcp(u8 *d, u8 *s)
zstrcp
 jsr rargs
 .byte 4
 .word strcpxd
; while (*d++ = *s++) ;
@1 ldax strcpxd
 incw strcpxd
 phax
 ldax strcpxs
 incw strcpxs
 jsr rldb
 jsr rstb
 tay
 bne @1
 rts
; ----------------------------------
; u8 isal(u8 c)
zisal
 sta isalxc
; if (c >= 'a' && c <= 'z') return 1;
 cmp #'a'
 bcc @1
 lda isalxc
 cmp #91
 bcs @1
 lda #1
 rts
; return c >= 'A' && c <= 'Z' || c == '_';
@1 lda isalxc
 cmp #'A'
 bcc @2
 lda isalxc
 cmp #219
 bcc @3
@2 lda isalxc
 cmp #'_'
 bne @4
@3 lda #1
 .byte $2c
@4 lda #0
 rts
; ----------------------------------
; u8 isnum(u8 c)
zisnum
 sta isnumxc
; return c >= '0' && c <= '9';
 cmp #'0'
 bcc @1
 lda isnumxc
 cmp #58
 bcs @1
 lda #1
 .byte $2c
@1 lda #0
 rts
; ----------------------------------
; void blanks()
zblanks
; while (line[lp] == ' ' || line[lp] == 9) lp++;
@1 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #32
 beq @2
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #9
 bne @3
@2 incw zlp
 jmp @1
@3 rts
; ----------------------------------
; void getname()
zgetname
; n = 0;
 lda #0
 sta getnamexn
; while (1) {
;   c = line[lp];
@1 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 sta getnamexc
;   if (isal(c) == 0 && isnum(c) == 0) break;
 jsr zisal
 cmp #0
 bne @2
 lda getnamexc
 jsr zisnum
 cmp #0
 beq @4
;   if (n < 19) name[n++] = c;
@2 lda getnamexn
 cmp #19
 bcs @3
 lda getnamexn
 inc getnamexn
 tay
 lda getnamexc
 sta zname,y
;   lp++;
@3 incw zlp
 jmp @1
; name[n] = 0;
@4 lda getnamexn
 tay
 lda #0
 sta zname,y
 rts
; ----------------------------------
; a "file name" to sbuf
; void getfile()
zgetfile
; blanks();
 jsr zblanks
; q = line[lp++];
 ldax zlp
 incw zlp
 jsr rplus
 .word zline
 jsr rldb
 sta getfilexq
; if (q == '<') q = '>';
 cmp #'<'
 bne @1
 lda #'>'
 sta getfilexq
; slen = 0;
@1 lda #0
 sta zslen
; while (line[lp] && line[lp] != q && slen < 16) sbuf[slen++] = line[lp++];
@2 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 beq @3
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp getfilexq
 beq @3
 lda zslen
 cmp #16
 bcs @3
 lda zslen
 inc zslen
 pha
 ldax zlp
 incw zlp
 jsr rplus
 .word zline
 jsr rldb
 jsr rp1
 tay
 txa
 sta zsbuf,y
 jmp @2
; sbuf[slen] = 0;
@3 lda zslen
 tay
 lda #0
 sta zsbuf,y
 rts
; ----------------------------------
; u16 find(u8 ns)
zfind
 sta findxns
; h = ns;
 sta findxh
; p = name;
 ldaxi zname
 stax findxp
; while (*p) { h <<= 1; h += *p++; }
@1 ldax findxp
 jsr rldb
 beq @2
 lda findxh
 asl
 sta findxh
 pha
 ldax findxp
 incw findxp
 jsr rldb
 jsr rp1
 stx rt
 clc
 adc rt
 sta findxh
 jmp @1
; hidx = h & 63;
@2 lda findxh
 and #63
 sta zhidx
; i = hash[hidx];
 ldx #0
 jsr rplu2
 .word zhash
 jsr rldw
 stax findxi
; while (i) {
@3 lda findxi
 ora findxi+1
 beq @6
;   if (sns[i] == ns) {
 ldax findxi
 jsr rplus
 .word zsns
 jsr rldb
 cmp findxns
 bne @5
;     if (streq(pool + sname[i], name)) return i;
 ldaxi zpool
 phax
 ldax findxi
 jsr rplu2
 .word zsname
 jsr rldw
 jsr radds
 phax
 ldaxi zname
 jsr zstreq
 tay
 beq @4
 ldax findxi
 rts
@4
;   i = snext[i];
@5 ldax findxi
 jsr rplu2
 .word zsnext
 jsr rldw
 stax findxi
 jmp @3
; return 0;
@6 ldaxi 0
 rts
; ----------------------------------
; u16 save(u8 *s)
zsave
 stax savexs
; p = poolp;
 ldax zpoolp
 stax savexp
; while (*s) pool[poolp++] = *s++;
@1 ldax savexs
 jsr rldb
 beq @2
 ldax zpoolp
 incw zpoolp
 jsr rplus
 .word zpool
 phax
 ldax savexs
 incw savexs
 jsr rldb
 jsr rstb
 jmp @1
; pool[poolp++] = 0;
@2 ldax zpoolp
 incw zpoolp
 jsr rplus
 .word zpool
 phax
 lda #0
 jsr rstb
; if (poolp > POOL - 204) fatal("too many names");
 ldax zpoolp
 jsr rurcc
 .word 4196
 bcs @3
 jsr rstr
 .text "too many names",0
 jsr zfatal
; return p;
@3 ldax savexp
 rts
; ----------------------------------
; add the name just looked for
; u16 add(u8 class, u8 type, u16 val, u8 ns)
zadd
 jsr rargs
 .byte 8
 .word addxclass
; if (++nsym == MAXSYM) fatal("too many symbols");
 incw znsym
 ldax znsym
 jsr rucmc
 .word kmaxsym
 bne @1
 jsr rstr
 .text "too many symbols",0
 jsr zfatal
; sname[nsym] = save(name);
@1 ldax znsym
 jsr rplu2
 .word zsname
 phax
 ldaxi zname
 jsr zsave
 jsr rstw
; snext[nsym] = hash[hidx];
 ldax znsym
 jsr rplu2
 .word zsnext
 phax
 lda zhidx
 ldx #0
 jsr rplu2
 .word zhash
 jsr rldw
 jsr rstw
; hash[hidx] = nsym;
 lda zhidx
 ldx #0
 jsr rplu2
 .word zhash
 phax
 ldax znsym
 jsr rstw
; sclass[nsym] = class;
 ldax znsym
 jsr rplus
 .word zsclass
 phax
 lda addxclass
 jsr rstb
; sflag[nsym] = 0;
 ldax znsym
 jsr rplus
 .word zsflag
 phax
 lda #0
 jsr rstb
; stype[nsym] = type;
 ldax znsym
 jsr rplus
 .word zstype
 phax
 lda addxtype
 jsr rstb
; sval[nsym] = val;
 ldax znsym
 jsr rplu2
 .word zsval
 phax
 ldax addxval
 jsr rstw
; sdim[nsym] = 0;
 ldax znsym
 jsr rplu2
 .word zsdim
 phax
 ldaxi 0
 jsr rstw
; sns[nsym] = ns;
 ldax znsym
 jsr rplus
 .word zsns
 phax
 lda addxns
 jsr rstb
; return nsym;
 ldax znsym
 rts
; ----------------------------------
; forget symbols down to n
; void forget(u16 n)
zforget
 stax forgetxn
; while (nsym > n) {
@1 ldax znsym
 jsr rurcm
 .word forgetxn
 bcs @4
;   h = 0;
 lda #0
 sta forgetxh
;   while (hash[h] != nsym) h++;
@2 lda forgetxh
 ldx #0
 jsr rplu2
 .word zhash
 jsr rldw
 jsr rucmm
 .word znsym
 beq @3
 inc forgetxh
 jmp @2
;   hash[h] = snext[nsym];
@3 lda forgetxh
 ldx #0
 jsr rplu2
 .word zhash
 phax
 ldax znsym
 jsr rplu2
 .word zsnext
 jsr rldw
 jsr rstw
;   poolp = sname[nsym];
 ldax znsym
 jsr rplu2
 .word zsname
 jsr rldw
 stax zpoolp
;   nsym--;
 jsr rincm
 .word znsym,65535
 jmp @1
@4 rts
; ----------------------------------
; the constant is the value of symbol s. more than 16 bits, or below
; 0: the value is in the pool, and the size is 1, or 2 below 0
; void setcon(u16 s)
zsetcon
 stax setconxs
; sval[s] = (u16)cv;
 jsr rplu2
 .word zsval
 phax
 ldax zcv
 jsr rstw
; sdim[s] = 0;
 ldax setconxs
 jsr rplu2
 .word zsdim
 phax
 ldaxi 0
 jsr rstw
; if (cneg || cv > 0xffff) {
 lda zcneg
 bne @1
 jsr wld8
 .word zcv
 jsr wcb8
 .word 65535,0,0,0
 jsr qurc
 bcs @4
;   sval[s] = poolp;
@1 ldax setconxs
 jsr rplu2
 .word zsval
 phax
 ldax zpoolp
 jsr rstw
;   sdim[s] = cneg ? 2 : 1;
 ldax setconxs
 jsr rplu2
 .word zsdim
 phax
 lda zcneg
 beq @2
 lda #2
 jmp @3
@2 lda #1
@3 ldx #0
 jsr rstw
;   *(u64 *)(pool + poolp) = cv;
 ldaxi zpool
 jsr raddm
 .word zpoolp
 phax
 jsr wld8
 .word zcv
 jsr wsi8
;   poolp += 8;
 ldax zpoolp
 jsr raddc
 .word 8
 stax zpoolp
@4 rts
; ----------------------------------
; and back, to the current token
; void getcon(u16 s)
zgetcon
 stax getconxs
; tok = NUM;
 lda #knum
 sta ztok
; tneg = 0;
 lda #0
 sta ztneg
; if (sdim[s]) { tnum = *(u64 *)(pool + sval[s]); tneg = sdim[s] == 2; }
 ldax getconxs
 jsr rplu2
 .word zsdim
 jsr rldw
 stx rt
 ora rt
 beq @1
 ldaxi zpool
 phax
 ldax getconxs
 jsr rplu2
 .word zsval
 jsr rldw
 jsr radds
 jsr wli8
 jsr wst8
 .word ztnum
 ldax getconxs
 jsr rplu2
 .word zsdim
 jsr rldw
 jsr rucmc
 .word 2
 jsr rflg0
 sta ztneg
 rts
; else tnum = sval[s];
@1 ldax getconxs
 jsr rplu2
 .word zsval
 jsr rldw
 jsr wexu
 jsr wst8
 .word ztnum
 rts
; ----------------------------------
; text up to #endasm goes out as it is. {name} is a c variable
; void rawasm()
zrawasm
 jsr @12
; while (rdline()) {
@1 jsr zrdline
 tay
 jeq @11
;   if (line[0] == '#' && line[1] == 'e') { line[0] = 0; return; }
 lda zline
 cmp #'#'
 bne @2
 lda zline+1
 cmp #'e'
 bne @2
 lda #0
 sta zline
 jmp @11
;   if (pend) flushp();
@2 lda zpend
 beq @3
 jsr zflushp
;   cflag = 0;
@3 lda #0
 sta zcflag
;   while (c = line[lp]) {
@4 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 sta rawasmxc
 lda rawasmxc
 jeq @10
;     if (c == '{') {
 lda rawasmxc
 cmp #123
 jne @9
;       lp++;
 incw zlp
;       getname();
 jsr zgetname
;       vs = find(0);
 lda #0
 jsr zfind
 stax zvs
;       if (vs == 0) error("unknown");
 jsr rucmc
 .word 0
 bne @5
 jsr rstr
 .text "unknown",0
 jsr zerror
 jmp @8
;       else if (sclass[vs] == CCON) on(sval[vs]);
@5 ldax zvs
 jsr rplus
 .word zsclass
 jsr rldb
 cmp #kccon
 bne @6
 ldax zvs
 jsr rplu2
 .word zsval
 jsr rldw
 jsr zon
 jmp @7
;       else oname(0);
@6 ldaxi 0
 jsr zoname
@7
;       if (line[lp] == '}') lp++;
@8 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #125
 jne @4
 incw zlp
 jmp @4
;     else { oc(c); lp++; }
@9 lda rawasmxc
 jsr zoc
 incw zlp
 jmp @4
;   oc(CR);
@10 lda #kcr
 jsr zoc
 jmp @1
@11 jsr rrest
 .word rawasmxc
 .byte 1
@12 jsr rsave
 .word rawasmxc
 .byte 1
; ----------------------------------
; void defnum()
zdefnum
; defining = 1;
 lda #1
 sta zdefining
; next();
 jsr znext
; defining = 0;
 lda #0
 sta zdefining
 rts
; ----------------------------------
; void directive()
zdirective
 jsr @23
; lp++;
 incw zlp
; blanks();
 jsr zblanks
; getname();
 jsr zgetname
; if (streq(name, "endif")) {
 ldaxi zname
 phax
 jsr rstr
 .text "endif",0
 jsr zstreq
 tay
 beq @1
;   if (skipping) skipping--;
 lda zskipping
 jeq @22
 dec zskipping
;   return;
 jmp @22
; if (streq(name, "else")) {
@1 ldaxi zname
 phax
 jsr rstr
 .text "else",0
 jsr zstreq
 tay
 beq @2
;   if (skipping < 2) skipping ^= 1;
 lda zskipping
 cmp #2
 jcs @22
 lda zskipping
 eor #1
 sta zskipping
;   return;
 jmp @22
; s = streq(name, "ifdef");
@2 ldaxi zname
 phax
 jsr rstr
 .text "ifdef",0
 jsr zstreq
 ldx #0
 stax directivexs
; if (s || streq(name, "ifndef")) {
 lda directivexs
 ora directivexs+1
 bne @3
 ldaxi zname
 phax
 jsr rstr
 .text "ifndef",0
 jsr zstreq
 tay
 beq @5
;   if (skipping) { skipping++; return; }
@3 lda zskipping
 beq @4
 inc zskipping
 jmp @22
;   blanks();
@4 jsr zblanks
;   getname();
 jsr zgetname
;   skipping = (find(0) != 0) != s;
 lda #0
 jsr zfind
 jsr rucmc
 .word 0
 jsr rflg1
 ldx #0
 jsr rucmm
 .word directivexs
 jsr rflg1
 sta zskipping
;   return;
 jmp @22
; if (skipping) return;
@5 lda zskipping
 jne @22
; if (streq(name, "define")) {
 ldaxi zname
 phax
 jsr rstr
 .text "define",0
 jsr zstreq
 tay
 beq @8
;   blanks();
 jsr zblanks
;   getname();
 jsr zgetname
;   s = find(0);
 lda #0
 jsr zfind
 stax directivexs
;   if (s == 0) s = add(CCON, LIT, 1, 0);
 jsr rucmc
 .word 0
 bne @6
 lda #kccon
 phax
 lda #klit
 phax
 ldaxi 1
 phax
 lda #0
 jsr zadd
 stax directivexs
;   blanks();
@6 jsr zblanks
;   defining = 1;
 lda #1
 sta zdefining
;   next();
 jsr znext
;   if (tok) { constant(); setcon(s); }
 lda ztok
 beq @7
 jsr zconstant
 ldax directivexs
 jsr zsetcon
;   defining = 0;
@7 lda #0
 sta zdefining
;   return;
 jmp @22
; if (streq(name, "include")) {
@8 ldaxi zname
 phax
 jsr rstr
 .text "include",0
 jsr zstreq
 tay
 beq @10
;   getfile();
 jsr zgetfile
;   if (depth == 3) { error("too deep"); return; }
 lda zdepth
 cmp #3
 bne @9
 jsr rstr
 .text "too deep",0
 jsr zerror
 jmp @22
;   dclose(2);
@9 lda #2
 jsr zdclose
;   flines[depth] = lineno;
 lda zdepth
 ldx #0
 jsr rplu2
 .word zflines
 phax
 ldax zlineno
 jsr rstw
;   depth++;
 inc zdepth
;   strcp(files + depth * 17, sbuf);
 ldaxi zfiles
 phax
 lda zdepth
 ldx #17
 jsr bmlw
 jsr radds
 phax
 ldaxi zsbuf
 jsr zstrcp
;   lineno = 0;
 ldaxi 0
 stax zlineno
;   openin();
 jsr zopenin
;   return;
 jmp @22
; if (streq(name, "asm")) { isasm = 1; return; }
@10 ldaxi zname
 phax
 jsr rstr
 .text "asm",0
 jsr zstreq
 tay
 beq @11
 lda #1
 sta zisasm
 jmp @22
; if (streq(name, "lib")) {
@11 ldaxi zname
 phax
 jsr rstr
 .text "lib",0
 jsr zstreq
 tay
 beq @12
;   getfile();
 jsr zgetfile
;   libs[nlib] = save(sbuf);
 lda znlib
 ldx #0
 jsr rplu2
 .word zlibs
 phax
 ldaxi zsbuf
 jsr zsave
 jsr rstw
;   if (++nlib == MAXLIB) fatal("too many libraries");
 inc znlib
 lda znlib
 cmp #kmaxlib
 jne @22
 jsr rstr
 .text "too many libraries",0
 jsr zfatal
;   return;
 jmp @22
; if (streq(name, "export")) {
@12 ldaxi zname
 phax
 jsr rstr
 .text "export",0
 jsr zstreq
 tay
 beq @13
;   getfile();
 jsr zgetfile
;   os(" .sym \""); os(sbuf); os("\"\n");
 jsr rstr
 .text " .sym ",34,0
 jsr zos
 ldaxi zsbuf
 jsr zos
 jsr rstr
 .text 34,13,0
 jsr zos
;   allmath |= 3;
 lda zallmath
 ora #3
 sta zallmath
;   return;
 jmp @22
; /* #library "file" x: the functions of this source are a library. file
;    gets the list of who needs whom, x is a letter for the labels */
; if (streq(name, "library")) {
@13 ldaxi zname
 phax
 jsr rstr
 .text "library",0
 jsr zstreq
 tay
 beq @16
;   getfile();
 jsr zgetfile
;   libn = save(sbuf);
 ldaxi zsbuf
 jsr zsave
 stax zlibn
;   lp++;
 incw zlp
;   blanks();
 jsr zblanks
;   pf = line[lp];
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 sta zpf
;   pf2 = line[(u8)(lp + 1)];
 ldax zlp
 jsr raddc
 .word 1
 tay
 lda zline,y
 sta zpf2
;   if (pf2 < 'a' || pf2 > 'z') pf2 = 0;
 cmp #'a'
 bcc @14
 lda zpf2
 cmp #91
 bcc @15
@14 lda #0
 sta zpf2
;   islib = 1;
@15 lda #1
 sta zislib
;   return;
 jmp @22
; if (streq(name, "allram")) {
@16 ldaxi zname
 phax
 jsr rstr
 .text "allram",0
 jsr zstreq
 tay
 beq @17
;   os("allram .set 1\n");
 jsr rstr
 .text "allram .set 1",13,0
 jsr zos
;   allram = 1;
 lda #1
 sta zallram
;   return;
 jmp @22
; /* all the math of a size, for overlays */
; if (streq(name, "math")) {
@17 ldaxi zname
 phax
 jsr rstr
 .text "math",0
 jsr zstreq
 tay
 beq @19
;   defnum();
 jsr zdefnum
;   if (tnum == 32) allmath |= 4;
 jsr wld8
 .word ztnum
 jsr wcb8
 .word 32,0,0,0
 jsr qucm
 bne @18
 lda zallmath
 ora #4
 sta zallmath
;   if (tnum == 64) allmath |= 8;
@18 jsr wld8
 .word ztnum
 jsr wcb8
 .word 64,0,0,0
 jsr qucm
 jne @22
 lda zallmath
 ora #8
 sta zallmath
;   return;
 jmp @22
; if (streq(name, "overlay")) {
@19 ldaxi zname
 phax
 jsr rstr
 .text "overlay",0
 jsr zstreq
 tay
 beq @20
;   defnum();
 jsr zdefnum
;   ovl = (u16)tnum;
 ldax ztnum
 stax zovl
;   pf = 'b';
 lda #'b'
 sta zpf
;   getfile();
 jsr zgetfile
;   os(" .include \""); os(sbuf); os("\"\n org ");
 jsr rstr
 .text " .include ",34,0
 jsr zos
 ldaxi zsbuf
 jsr zos
 jsr rstr
 .text 34,13," org ",0
 jsr zos
;   onl(ovl);
 ldax zovl
 jsr zonl
;   return;
 jmp @22
; if (streq(name, "entry")) {
@20 ldaxi zname
 phax
 jsr rstr
 .text "entry",0
 jsr zstreq
 tay
 beq @21
;   blanks();
 jsr zblanks
;   getname();
 jsr zgetname
;   os(" jmp z"); os(name); oc(CR);
 jsr rstr
 .text " jmp z",0
 jsr zos
 ldaxi zname
 jsr zos
 lda #kcr
 jsr zoc
;   return;
 jmp @22
; error("unknown directive");
@21 jsr rstr
 .text "unknown directive",0
 jsr zerror
@22 jsr rrest
 .word directivexs
 .byte 2
@23 jsr rsave
 .word directivexs
 .byte 2
; ----------------------------------
; next line with something on it. 0 at the end
; u8 nextline()
znextline
 jsr @8
; while (1) {
;   while (rdline() == 0) {
@1
@2 jsr zrdline
 cmp #0
 bne @5
;     dclose(2);
 lda #2
 jsr zdclose
;     if (depth == 0) return 0;
 lda zdepth
 bne @3
 lda #0
 jmp @7
;     depth--;
@3 dec zdepth
;     openin();
 jsr zopenin
;     i = flines[depth];
 lda zdepth
 ldx #0
 jsr rplu2
 .word zflines
 jsr rldw
 stax nextlinexi
;     lineno = 0;
 ldaxi 0
 stax zlineno
;     while (i--) rdline();
@4 ldax nextlinexi
 jsr rincm
 .word nextlinexi,65535
 stx rt
 ora rt
 beq @2
 jsr zrdline
 jmp @4
;   if (line[0] == '#') {
@5 lda zline
 cmp #'#'
 bne @6
;     directive();
 jsr zdirective
;     if (isasm) return 1;
 lda zisasm
 beq @1
 lda #1
 jmp @7
;   else if (skipping == 0) return 1;
@6 lda zskipping
 jne @1
 lda #1
@7 jsr rrest
 .word nextlinexi
 .byte 2
@8 jsr rsave
 .word nextlinexi
 .byte 2
; ----------------------------------
; u8 escape()
zescape
; c = line[lp++];
 ldax zlp
 incw zlp
 jsr rplus
 .word zline
 jsr rldb
 sta escapexc
; if (c != '\\') return tochar(c);
 cmp #92
 beq @1
 lda escapexc
 jmp ztochar
; c = line[lp++];
@1 ldax zlp
 incw zlp
 jsr rplus
 .word zline
 jsr rldb
 sta escapexc
; if (c == 'n' || c == 'r') return CR;
 cmp #'n'
 beq @2
 lda escapexc
 cmp #'r'
 bne @3
@2 lda #kcr
 rts
; if (c == '0') return 0;
@3 lda escapexc
 cmp #'0'
 bne @4
 lda #0
 rts
; if (c == 't') return 9;
@4 lda escapexc
 cmp #'t'
 bne @5
 lda #9
 rts
; return tochar(c);
@5 lda escapexc
 jmp ztochar
; ----------------------------------
; u8 two(u8 c, u8 t)
ztwo
 jsr rargs
 .byte 4
 .word twoxc
; if (line[lp] == c) { lp++; tok = t; return 1; }
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp twoxc
 bne @1
 incw zlp
 lda twoxt
 sta ztok
 lda #1
 rts
; return 0;
@1 lda #0
 rts
; ----------------------------------
; operator n, or n=
; void oper(u8 n)
zoper
 sta operxn
; tok = OPR + n;
 clc
 adc #kopr
 sta ztok
; tokv = n;
 lda operxn
 sta ztokv
; two('=', ASG);
 lda #'='
 phax
 lda #kasg
 jsr ztwo
 rts
; ----------------------------------
; void number()
znumber
; tok = NUM;
 lda #knum
 sta ztok
; tneg = 0;
 lda #0
 sta ztneg
; b = 10;
 lda #10
 sta numberxb
; if (line[lp] == '0') {
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #'0'
 bne @3
;   lp++;
 incw zlp
;   b = 8;
 lda #8
 sta numberxb
;   if (line[lp] == 'x' || line[lp] == 'X') { lp++; b = 16; }
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #'x'
 beq @1
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #'X'
 bne @2
@1 incw zlp
 lda #16
 sta numberxb
@2
; w = 0;
@3 ldaxi 0
 stax numberxw
; tnum = 0;
 jsr wlc8
 .word 0,0,0,0
 jsr wst8
 .word ztnum
; while (1) {
;   c = line[lp];
@4 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 sta numberxc
;   d = c - '0';
 sec
 sbc #'0'
 sta numberxd
;   if (d > 9) {
 cmp #10
 bcc @7
;     if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
 lda numberxc
 cmp #'a'
 bcc @5
 lda numberxc
 cmp #71
 bcs @5
 lda numberxc
 sec
 sbc #'a'
 clc
 adc #10
 sta numberxd
 jmp @6
;     else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
@5 lda numberxc
 cmp #'A'
 jcc @13
 lda numberxc
 cmp #199
 jcs @13
 lda numberxc
 sec
 sbc #'A'
 clc
 adc #10
 sta numberxd
;     else break;
;     if (b != 16) break;
@6 lda numberxb
 cmp #16
 jne @13
;   if (d >= b) error("not octal");
@7 lda numberxd
 cmp numberxb
 bcc @8
 jsr rstr
 .text "not octal",0
 jsr zerror
;   lp++;
@8 incw zlp
;   /* the quick way while it fits in 16 bits */
;   if (w < 4000 && tnum == 0) w = (u16)(w * b) + d;
 ldax numberxw
 jsr rucmc
 .word 4000
 bcs @9
 jsr wld8
 .word ztnum
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 bne @9
 ldax numberxw
 jsr rmulb
 .word numberxb
 jsr raddb
 .word numberxd
 stax numberxw
 jmp @4
;   else {
;     if (tnum == 0) tnum = w;
@9 jsr wld8
 .word ztnum
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 bne @10
 ldax numberxw
 jsr wexu
 jsr wst8
 .word ztnum
;     if (tnum > 0x0fffffffffffffff && (b == 16 || tnum > 1844674407370955161)) error("number too big");
@10 jsr wld8
 .word ztnum
 jsr wcb8
 .word 65535,65535,65535,4095
 jsr qurc
 bcs @12
 lda numberxb
 cmp #16
 beq @11
 jsr wld8
 .word ztnum
 jsr wcb8
 .word 39321,39321,39321,6553
 jsr qurc
 bcs @12
@11 jsr rstr
 .text "number too big",0
 jsr zerror
;     tnum = tnum * b + d;
@12 jsr wld8
 .word ztnum
 jsr wph8
 lda numberxb
 ldx #0
 jsr wexu
 jsr wp8
 jsr qmuc
 jsr wph8
 lda numberxd
 ldx #0
 jsr wexu
 jsr wp8
 jsr qadd
 jsr wst8
 .word ztnum
;     if (tnum < d) error("number too big");
 jsr wld8
 .word ztnum
 jsr wph8
 lda numberxd
 ldx #0
 jsr wexu
 jsr wp8
 jsr qucm
 jcs @4
 jsr rstr
 .text "number too big",0
 jsr zerror
 jmp @4
; if (tnum == 0) tnum = w;
@13 jsr wld8
 .word ztnum
 jsr wcb8
 .word 0,0,0,0
 jsr qucm
 bne @14
 ldax numberxw
 jsr wexu
 jsr wst8
 .word ztnum
; if (c == 'u' || c == 'U') lp++;
@14 lda numberxc
 cmp #'u'
 beq @15
 lda numberxc
 cmp #'U'
 bne @16
@15 incw zlp
@16 rts
; ----------------------------------
; void next()
znext
 jsr @38
; while (1) {
;   blanks();
@1 jsr zblanks
;   c = line[lp];
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 sta nextxc
;   if (c == '/' && line[lp + 1] == '*') {
 cmp #'/'
 jne @6
 ldax zlp
 jsr raddc
 .word 1
 jsr rplus
 .word zline
 jsr rldb
 cmp #'*'
 jne @6
;     lp += 2;
 ldax zlp
 jsr raddc
 .word 2
 stax zlp
;     while (line[lp] != '*' || line[lp + 1] != '/') {
@2 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #'*'
 bne @3
 ldax zlp
 jsr raddc
 .word 1
 jsr rplus
 .word zline
 jsr rldb
 cmp #'/'
 beq @5
;       if (line[lp]) lp++;
@3 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 beq @4
 incw zlp
 jmp @2
;       else if (rdline() == 0) { error("comment not closed"); tok = 0; return; }
@4 jsr zrdline
 cmp #0
 bne @2
 jsr rstr
 .text "comment not closed",0
 jsr zerror
 lda #0
 sta ztok
 jmp @37
;     lp += 2;
@5 ldax zlp
 jsr raddc
 .word 2
 stax zlp
 jmp @1
;   else if (c == 0 || c == '/' && line[lp + 1] == '/') {
@6 lda nextxc
 beq @7
 lda nextxc
 cmp #'/'
 bne @10
 ldax zlp
 jsr raddc
 .word 1
 jsr rplus
 .word zline
 jsr rldb
 cmp #'/'
 bne @10
;     line[lp] = 0;
@7 ldax zlp
 jsr rplus
 .word zline
 phax
 lda #0
 jsr rstb
;     if (defining || nextline() == 0) { tok = 0; return; }
 lda zdefining
 bne @8
 jsr znextline
 cmp #0
 bne @9
@8 lda #0
 sta ztok
 jmp @37
;     if (isasm) { isasm = 0; tok = KASM; return; }
@9 lda zisasm
 jeq @1
 lda #0
 sta zisasm
 lda #kkasm
 sta ztok
 jmp @37
;   else break;
; if (isnum(c)) { number(); return; }
@10 lda nextxc
 jsr zisnum
 tay
 beq @11
 jsr znumber
 jmp @37
; if (isal(c)) {
@11 lda nextxc
 jsr zisal
 tay
 beq @13
;   getname();
 jsr zgetname
;   tok = ID;
 lda #kid
 sta ztok
;   d = find(0);
 lda #0
 jsr zfind
 stax nextxd
;   if (d) {
 lda nextxd
 ora nextxd+1
 jeq @37
;     if (sclass[d] == CKEY) tok = (u8)sval[d];
 ldax nextxd
 jsr rplus
 .word zsclass
 jsr rldb
 cmp #kckey
 bne @12
 ldax nextxd
 jsr rplu2
 .word zsval
 jsr rldb
 sta ztok
 jmp @37
;     else if (sclass[d] == CCON) getcon(d);
@12 ldax nextxd
 jsr rplus
 .word zsclass
 jsr rldb
 cmp #kccon
 jne @37
 ldax nextxd
 jsr zgetcon
;   return;
 jmp @37
; lp++;
@13 incw zlp
; tok = c;
 lda nextxc
 sta ztok
; switch (c) {
 lda nextxc
 ldx #0
 jmp @35
;   case '\'':
;     tok = NUM;
@14 lda #knum
 sta ztok
;     tneg = 0;
 lda #0
 sta ztneg
;     tnum = escape();
 jsr zescape
 ldx #0
 jsr wexu
 jsr wst8
 .word ztnum
;     if (line[lp] == '\'') lp++;
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #39
 bne @15
 incw zlp
 jmp @36
;     else error("' missing");
@15 jsr rstr
 .text "' missing",0
 jsr zerror
;     break;
 jmp @37
;   case '"':
;     tok = STR;
@16 lda #kstr
 sta ztok
;     slen = 0;
 lda #0
 sta zslen
;     while (line[lp] != '"') {
@17 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #34
 jeq @20
;       if (line[lp] == 0 || slen > 198) { error("\" missing"); return; }
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #0
 beq @18
 lda zslen
 cmp #199
 bcc @19
@18 jsr rstr
 .text 34," missing",0
 jsr zerror
 jmp @37
;       sbuf[slen++] = line[lp];
@19 lda zslen
 inc zslen
 pha
 ldax zlp
 jsr rplus
 .word zline
 jsr rldb
 jsr rp1
 tay
 txa
 sta zsbuf,y
;       if (line[lp++] == '\\') sbuf[slen++] = line[lp++];
 ldax zlp
 incw zlp
 jsr rplus
 .word zline
 jsr rldb
 cmp #92
 jne @17
 lda zslen
 inc zslen
 pha
 ldax zlp
 incw zlp
 jsr rplus
 .word zline
 jsr rldb
 jsr rp1
 tay
 txa
 sta zsbuf,y
 jmp @17
;     sbuf[slen] = 0;
@20 lda zslen
 tay
 lda #0
 sta zsbuf,y
;     lp++;
 incw zlp
;     break;
 jmp @37
;   case '*': oper(MUL); break;
@21 lda #kmul
 jsr zoper
 jmp @37
;   case '/': oper(DIV); break;
@22 lda #kdiv
 jsr zoper
 jmp @37
;   case '%':
;     if (two('>', '}') == 0) oper(MOD);
@23 lda #'>'
 phax
 lda #125
 jsr ztwo
 cmp #0
 jne @36
 lda #kmod
 jsr zoper
;     break;
 jmp @37
;   case '+':
;     if (two('+', INC) == 0) oper(ADD);
@24 lda #'+'
 phax
 lda #kinc
 jsr ztwo
 cmp #0
 jne @36
 lda #kadd
 jsr zoper
;     break;
 jmp @37
;   case '-':
;     if (two('-', DEC) == 0) { if (two('>', ARROW) == 0) oper(SUB); }
@25 lda #'-'
 phax
 lda #kdec
 jsr ztwo
 cmp #0
 jne @36
 lda #'>'
 phax
 lda #karrow
 jsr ztwo
 cmp #0
 jne @36
 lda #ksub
 jsr zoper
;     break;
 jmp @37
;   case '<':
;     if (two('<', 0)) oper(SHL);
@26 lda #'<'
 phax
 lda #0
 jsr ztwo
 tay
 beq @27
 lda #kshl
 jsr zoper
 jmp @36
;     else if (two('%', '{') == 0) { if (two('=', OPR + LE) == 0) tok = OPR + LT; }
@27 lda #'%'
 phax
 lda #123
 jsr ztwo
 cmp #0
 jne @36
 lda #'='
 phax
 lda #138
 jsr ztwo
 cmp #0
 jne @36
 lda #136
 sta ztok
;     break;
 jmp @37
;   case '>':
;     if (two('>', 0)) oper(SHR);
@28 lda #'>'
 phax
 lda #0
 jsr ztwo
 tay
 beq @29
 lda #kshr
 jsr zoper
 jmp @36
;     else if (two('=', OPR + GE) == 0) tok = OPR + GT;
@29 lda #'='
 phax
 lda #139
 jsr ztwo
 cmp #0
 jne @36
 lda #137
 sta ztok
;     break;
 jmp @37
;   case '=':
;     tokv = 0;
@30 lda #0
 sta ztokv
;     if (two('=', OPR + EQ) == 0) tok = ASG;
 lda #'='
 phax
 lda #140
 jsr ztwo
 cmp #0
 jne @36
 lda #kasg
 sta ztok
;     break;
 jmp @37
;   case '!': two('=', OPR + NE); break;
@31 lda #'='
 phax
 lda #141
 jsr ztwo
 jmp @37
;   case '&':
;     if (two('&', OPR + LAND) == 0) oper(AND);
@32 lda #'&'
 phax
 lda #145
 jsr ztwo
 cmp #0
 bne @36
 lda #kand
 jsr zoper
;     break;
 jmp @37
;   case '|':
;     if (two('|', OPR + LOR) == 0) oper(OR);
@33 lda #124
 phax
 lda #146
 jsr ztwo
 cmp #0
 bne @36
 lda #kor
 jsr zoper
;     break;
 jmp @37
;   case '^': oper(XOR); break;
@34 lda #kxor
 jsr zoper
 jmp @37
@35 jsr rsw
 .byte 14
 .word 94,@34
 .word 124,@33
 .word '&',@32
 .word '!',@31
 .word '=',@30
 .word '>',@28
 .word '<',@26
 .word '-',@25
 .word '+',@24
 .word '%',@23
 .word '/',@22
 .word '*',@21
 .word 34,@16
 .word 39,@14
 .word @36
@36
@37 jsr rrest
 .word nextxc
 .byte 3
@38 jsr rsave
 .word nextxc
 .byte 3
; ----------------------------------
; u8 accept(u8 t)
zaccept
 jsr @3
 sta acceptxt
; if (tok == t) { next(); return 1; }
 lda ztok
 cmp acceptxt
 bne @1
 jsr znext
 lda #1
 jmp @2
; return 0;
@1 lda #0
@2 jsr rrest
 .word acceptxt
 .byte 2
@3 jsr rsave
 .word acceptxt
 .byte 2
; ----------------------------------
; void need(u8 t)
zneed
 jsr @2
 sta needxt
; if (accept(t) == 0) {
 jsr zaccept
 cmp #0
 bne @1
;   error("syntax error");
 jsr rstr
 .text "syntax error",0
 jsr zerror
;   if (tok) next();
 lda ztok
 beq @1
 jsr znext
@1 jsr rrest
 .word needxt
 .byte 2
@2 jsr rsave
 .word needxt
 .byte 2
