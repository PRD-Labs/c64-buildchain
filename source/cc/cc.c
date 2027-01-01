/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* prd labs cc - a c compiler for the c64, written in its own dialect
   reads c, writes an object file, and starts link, which makes the
   program. files that end in .s are assembly, and become object
   files too. small c can compile this one, by way of masm        */
#ifndef HOST
#allram
#include "screen.h"
#include "disk.h"
#endif

#define CR 13
#define MAXSYM 600
#define POOL 3700
#define MAXFN 200
#define MAXEDGE 750
#define MAXCASE 128
#define MAXPAR 256

/* tokens. binary operators are OPR + number */
#define EOFT 0
#define NUM 1
#define ID 2
#define STR 3
#define OPR 128
#define MUL 1
#define DIV 2
#define MOD 3
#define ADD 4
#define SUB 5
#define SHL 6
#define SHR 7
#define LT 8
#define GT 9
#define LE 10
#define GE 11
#define EQ 12
#define NE 13
#define AND 14
#define XOR 15
#define OR 16
#define LAND 17
#define LOR 18
#define ASG 150
#define INC 151
#define DEC 152
#define ARROW 153
/* the first nine words are the types, in the order of their numbers */
#define KW 160
#define KVOID 160
#define KS64 168
#define KCHAR 169
#define KINT 170
#define KUNS 171
#define KSTRUCT 172
#define KSTATIC 173
#define KEXTERN 174
#define KCONST 175
#define KIF 176
#define KELSE 177
#define KWHILE 178
#define KDO 179
#define KFOR 180
#define KRETURN 181
#define KBREAK 182
#define KCONT 183
#define KSWITCH 184
#define KCASE 185
#define KDEFAULT 186
#define KSIZEOF 187
#define KENUM 188
#define KCARRY 189
#define KOVER 190
#define KASM 191

/* symbol classes */
#define CKEY 0
#define CCON 1
#define CGLO 2
#define CLOC 3
#define CFUN 4
#define CTAG 5
#define CMEM 6
#define CSTA 7
/* symbol flags, next to the class */
#define FCLASS 7
#define FDEF 8                  /* functions: it is here */
#define FDATA 8                 /* variables: it has its place */
#define FEXT 16

/* types: 0 void, 1 u8, 2 s8, 3 u16 .. 8 s64, 9.. struct; 31 a plain
   number; + 32 for each pointer */
#define U8 1
#define S8 2
#define U16 3
#define S16 4
#define U64 7
#define S64 8
#define LIT 31
#define PTR 32

/* where the value of an expression is. ACC: in a, a/x or wa */
#define ACC 0
#define CST 1
#define MEM 2
#define IND 3
#define ADR 4
#define FLG 5
#define LOG 6
#define IDX 7
#define REG 8

/* note: what else is known of a value: a type it fits in, or */
#define SUM 255
#define NOF 255
#define NONE 0xffff

/* with #allram, large arrays go here, up to the kernal's table */
#define HIGH 0xd000
#define HIGHEND 0xff80

/* math routines. the names are in hname */
#define HADD 0
#define HSUB 1
#define HAND 2
#define HORA 3
#define HXOR 4
#define HUCM 5
#define HURC 6
#define HCMP 7
#define HRCM 8
#define HMUL 9
#define HMLW 10
#define HSMW 11
#define HMUC 12
#define HMSC 13
#define HUDV 14
#define HUMD 15
#define HDIV 16
#define HMOD 17
#define HSHL 18
#define HUSR 19
#define HSHR 20
#define HNEG 21
#define HNOT 22

/* object files: 1 to 63 is so many bytes, 64 to 95 a value that link has to
   fill in: 64 + kind * 8 + (class - 1) * 2, + 1 if a number to add follows */
#define KWORD 0
#define KLOW 1
#define KHIGH 2
#define KREL 3
/* classes: a plain number, label, something of function n, name, here */
#define XNUM 0
#define XLAB 1
#define XFUN 2
#define XNAM 3
#define XPC 4
#define ODEF 95         /* + class: it is here */
#define ODEFN 99        /* a name is here + n */
#define ONAME 100       /* number, text: what the number stands for */
#define ORESET 101      /* all the numbers are free again */
#define OSECT 102       /* goes in only if somebody needs it */
#define OWITH 103       /* the same, if this name does */
#define ODS 104         /* n bytes, not in the file */
#define OFILL 105       /* n times 0 */
#define OHIGH 106       /* at $d000 now */
#define OVARS 107       /* after the program now */
#define OSAME 108       /* function n, name: they are the same */
#define OSAMEN 109      /* name, name */
#define OABS 110        /* text, value */
#define OLIB 111        /* text: a library */
#define OFLAGS 112      /* 1 allram, 2 export and a text, 4 overlay, address
                           and text, 8 all the math of sizes n */
#define OERROR 113      /* text */
#define OMINUS 114      /* name: subtract it from the next value */

#define MAXNAM 128
#define NPOOL 900

u8 tsize[] = {1, 1, 1, 2, 2, 4, 4, 8, 8};
u8 hlet[] = "brdq";
u8 hname[] = "addsubandoraxorucmurccmprcmmulmlwsmwmucmscudvumddivmodshlusrshrnegnot";
u8 prec[] = {0, 10, 10, 10, 9, 9, 8, 8, 7, 7, 7, 7, 6, 6, 5, 4, 3, 2, 1};

u8 pool[POOL];
u16 poolp;
u16 hash[64];
u16 sname[MAXSYM];
u16 snext[MAXSYM];
u8 sflag[MAXSYM];        /* class, flags, and 32 * what is const */
u8 stype[MAXSYM];
u16 sval[MAXSYM];
u16 sdim[MAXSYM];
u8 sns[MAXSYM];
u16 nsym;

u16 fsym[MAXFN];
u16 fsize[MAXFN];
u16 fpar[MAXFN];        /* types of the arguments start here */
u8 nfn;
u8 ptype[MAXPAR];
u16 npar;
u8 ecall[MAXEDGE];
u8 edest[MAXEDGE];
u16 nedge;
u16 fedge;              /* where those of this function start */

u16 cval[MAXCASE];
u16 clab[MAXCASE];
u8 ncase;
u16 ssize[32];          /* struct sizes */
u8 nstruct;

u8 line[256];           /* source line, 0 at the end */
u16 lp;
u16 lineno;
u8 ibuf[254];           /* file buffers */
u8 ip;
u8 in;
u8 obuf[254];
u8 op;
u8 isopen;
u8 files[68];           /* four names of 17 */
u16 flines[4];
u8 depth;
u8 skipping;            /* depth of false #ifdef */
u8 taken;               /* one of its parts was good */
u8 errors;
u16 ovl;                /* overlay: address, or 0 */
u8 islib;
u8 allram;
u8 sfile;               /* the source is assembly. 2 = only names */
u8 usesram;             /* it is different with #allram */
u8 oname1[18];          /* the object file */
u8 prog[18];            /* the program */

/* the assembler */
u8 al[256];             /* a line */
u8 an;
u8 ap;
u8 aw[24];              /* a word */
u8 scr[24];
u8 xc;                  /* a value: its class, */
u16 xn;                 /* number, */
u16 xv;                 /* and what to add, */
u8 xm;                  /* and a name to subtract */
u8 cb[64];              /* bytes on their way */
u8 cn;
u16 pc;
u8 secend;              /* the next thing begins a section */
u8 adepth;              /* .ifdef */
u8 askip;               /* depth of a false one */
u8 inmac;
u8 *macro;              /* to do after this line */
u8 marg[8];
u8 ntext[NPOOL];        /* names: the texts */
u16 ntextp;
u16 noff[MAXNAM];
u16 nval[MAXNAM];
u8 nkind[MAXNAM];       /* 1 = a name, 2 = and it is here, 4 = a number */
u8 nnext[MAXNAM];
u8 nhash[32];
u8 nnam;
u8 lotext[100];         /* the @labels: texts, */
u8 lotp;
u16 lonum[20];          /* numbers */
u8 nlo;

u8 tok;
u8 tokv;                /* operator of  op= */
u64 tnum;               /* number and its sign */
u8 tneg;
u8 name[24];
u8 sbuf[202];
u8 slen;

u8 vk;                  /* current value: kind, type, */
u8 vt;
u16 vv;                 /* offset, label or branch */
u16 vs;                 /* symbol */
u64 cv;                 /* constant, two's complement */
u8 cneg;                /* 1 = below 0 */
u8 note;
u8 pend;                /* left operand still to be pushed */
u8 vctx;                /* value will not be used */
u16 arr;                /* it is an array with so many elements, or 0 */
u8 mute;                /* in sizeof: no output */
u64 lcv;                /* the same of a left operand */
u8 lneg;
u8 lnote;
u8 want;                /* size asked for by a cast */
u8 mulm;                /* product: 0 all, 1 low part, 2 low and carry */
u8 cflag;               /* 1, 2: carry, not carry; 3, 4: overflow in v, c */
u16 en;                 /* number for e() */

u8 curfn;
u8 rtype;
u8 rq;                  /* const, as in vq */
u16 frame;
u16 maxframe;
u16 label;
u16 brk;
u16 cont;
u16 deflab;
u8 swt;

u8 hidx;
u8 isext;
u8 isstat;
/* const: bit 0 for the thing itself, 1 for what it points to, and so on */
u8 bq;                  /* of the type basetype has read */
u8 tq;                  /* and with its stars */
u8 vq;                  /* of the current value */
u8 isasm;
u8 defining;            /* inside a #define: stop at the line end. 2 = #if */

#ifndef HOST
/* codes a c64 keyboard can type for { } | ~ */
u8 fixch(u8 c) {
  if (c == 0xdb) return 0x7b;
  if (c == 0xdd) return 0x7d;
  if (c == 0xdc) return 0x7c;
  if (c == 0xde || c == 255) return 0x7e;
  return c;
}
u8 tochar(u8 c) {
  return c;
}
#endif

void error(u8 *s);
void next();
void constant();
void expr();
void assign();
void assignto(u8 o);
void preinc(u8 d);
void unary();
void postops();
void structdef(u8 id);
void enumdef();
void switchst();
void statement();
void ival(u8 t);
void fill(u16 n);
u8 streq(u8 *a, u8 *b);
void strcp(u8 *d, u8 *s);
u8 isal(u8 c);
u8 isnum(u8 c);
void fatal(u8 *s);
void os(u8 *s);
void oc(u8 c);
void objname(u8 *s);
void ds(u16 n);
void initial(u16 s);
void lost(u8 q);
void plain(u8 v);
void writable();

/* ------------------------------------------------ output */
void scratch(u8 *s) {
  u8 i;
  scr[0] = 's'; scr[1] = '0'; scr[2] = ':';
  i = 0;
  while (scr[(u8)(i + 3)] = s[i]) i++;
  dcommand(scr);
}
void flushout() {
  if (op == 0) return;
  if (isopen == 0) {
    isopen = 1;
    scratch(oname1);
    if (dopen(3, oname1, 1)) { print("cannot write "); print(oname1); quit(1); }
  }
  /* only the drive knows that it is full, and forgets it with the next file */
  if (dwrite(3, obuf, op) != op || dstatus((u8 *)0) > 19) { print("disk error\n"); quit(1); }
  op = 0;
}
/* a byte of the object file */
void ow(u8 c) {
  obuf[op++] = c;
  if (op == 254) flushout();
}
void ow2(u16 n) {
  ow((u8)n);
  ow((u8)(n >> 8));
}
void otext(u8 *s) {
  while (*s) ow(tochar(*s++));
  ow(0);
}
void flushc() {
  u8 i;
  if (cn == 0) return;
  ow(cn);
  i = 0;
  while (i < cn) ow(cb[i++]);
  cn = 0;
}
void item(u8 c) {
  flushc();
  ow(c);
}
void flags(u8 n) {
  item(OFLAGS); ow(8); ow(n);
}
/* something will come out: is it a new section? */
void begin() {
  secend = 0;
  item(OSECT);
}
/* a byte of the program */
void putb(u8 c) {
  if (mute) return;
  if (secend) begin();
  cb[cn++] = c;
  pc++;
  if (cn == 63) flushc();
}
void putwd(u16 n) {
  putb((u8)n);
  putb((u8)(n >> 8));
}

/* ------------------------------------------------ the assembler */
u8 ml1[] = "aaabbbbbbbbbbcccccccdddeiiijjllllnopppprrrrssssssstttttt";
u8 ml2[] = "dnscceimnprvvllllmppeeeonnnmsdddsorhhlloottbeeetttaasxxy";
u8 ml3[] = "cdlcsqtielkcscdivpxycxyrcxypraxyrpaapaplrisccdiaxyxyxasa";
/* the opcode, or what the others are made from */
u8 mcode[] = {
  0x61, 0x21, 2, 0x90, 0xb0, 0xf0, 0x20, 0x30, 0xd0, 0x10, 0, 0x50, 0x70, 0x18,
  0xd8, 0x58, 0xb8, 0xc1, 0xe0, 0xc0, 0xc2, 0xca, 0x88, 0x41, 0xe2, 0xe8, 0xc8, 0x4c,
  0x20, 0xa1, 0xa2, 0xa0, 0x42, 0xea, 1, 0x48, 8, 0x68, 0x28, 0x22, 0x62, 0x40,
  0x60, 0xe1, 0x38, 0xf8, 0x78, 0x81, 0x82, 0x80, 0xaa, 0xa8, 0xba, 0x8a, 0x9a, 0x98
};
u8 mclass[] = {
  0, 0, 2, 10, 10, 10, 9, 10, 10, 10, 11, 10, 10, 11,
  11, 11, 11, 0, 8, 8, 3, 11, 11, 0, 3, 11, 11, 12,
  13, 0, 4, 5, 2, 11, 0, 11, 11, 11, 11, 2, 2, 11,
  11, 0, 11, 11, 11, 1, 6, 7, 11, 11, 11, 11, 11, 11
};
/* the ways to write an operand: number, zero page, absolute, zp and a,x,
   zp and a,y, (,x), (),y, a */
#define NOWAY 255
u16 mways[] = {0x1df, 0x1de, 0x21e, 0x1e, 0x67, 0x1f, 0x26, 0xe, 7, 6};
u8 madd1[] = {8, 4, 12, 20, 28, 0, 24, 0, 16, 0};
u8 madd2[] = {0, 4, 12, 20, 28, 20, 28, 0, 0, 8};

/* the name in aw. its number, or 0 */
u8 nfind() {
  u8 i;
  u8 *p;
  hidx = 0;
  p = aw;
  while (*p) { hidx <<= 1; hidx += *p++; }
  hidx &= 31;
  i = nhash[hidx];
  while (i) {
    if (streq(ntext + noff[i], aw)) return i;
    i = nnext[i];
  }
  return 0;
}
u8 nadd(u8 *s, u8 kind) {
  if (++nnam == MAXNAM || ntextp > NPOOL - 24) fatal("too many names in this line");
  noff[nnam] = ntextp;
  nkind[nnam] = kind;
  nnext[nnam] = nhash[hidx];
  nhash[hidx] = nnam;
  while (ntext[ntextp++] = *s++) ;
  return nnam;
}
/* once in a while forget all but the numbers */
void roomy() {
  u8 i;
  u8 n;
  if (nnam < MAXNAM - 12 && ntextp < NPOOL - 200) return;
  item(ORESET);
  n = nnam;
  nnam = 0;
  ntextp = 0;
  i = 0;
  while (i < 32) nhash[i++] = 0;
  i = 0;
  while (i++ < n) {
    if (nkind[i] == 4) {
      strcp(aw, ntext + noff[i]);
      nfind();
      nadd(aw, 4);
      nval[nnam] = nval[i];
    }
  }
}
u8 nlook() {
  u8 i;
  i = nfind();
  if (i == 0) {
    i = nadd(aw, 1);
    item(ONAME); ow(i); otext(aw);
  }
  return i;
}
/* the number of an @label */
u16 lolook() {
  u8 i;
  u8 k;
  u8 *p;
  i = 0;
  p = lotext;
  while (i < nlo) {
    if (streq(p, aw)) return lonum[i];
    while (*p++) ;
    i++;
  }
  k = 0;
  while (aw[k]) k++;
  if (nlo == 20 || lotp + k > 98) fatal("too many @labels");
  strcp(lotext + lotp, aw);
  lotp = (u8)(lotp + k) + 1;
  lonum[nlo++] = ++label;
  return label;
}
void ablanks() {
  while (al[ap] == ' ' || al[ap] == 9) ap++;
}
void aget() {
  u8 n;
  u8 c;
  n = 0;
  while (1) {
    c = al[ap];
    if (isal(c) == 0 && isnum(c) == 0 && c != '@') break;
    if (n < 21) aw[n++] = c;
    ap++;
  }
  aw[n] = 0;
}
/* a value without + and so on */
void aterm() {
  u8 c;
  u8 b;
  c = al[ap];
  xc = XNUM;
  xv = 0;
  if (c == XLAB || c == XFUN) {
    xc = c;
    xn = *(u16 *)(al + ap + 1);
    ap += 3;
    return;
  }
  if (c == '*') { ap++; xc = XPC; return; }
  if (c == 39) {
    xv = tochar(al[(u8)(ap + 1)]);
    ap += 2;
    if (al[ap] == 39) ap++;
    return;
  }
  b = 0;
  if (isnum(c)) b = 10;
  if (c == '$') { b = 16; ap++; }
  if (c == '%') { b = 2; ap++; }
  if (b) {
    while (1) {
      c = al[ap];
      if (isnum(c)) c -= '0';
      else if (b == 16 && isal(c)) c = (c & 31) + 9;
      else break;
      if (c >= b) error("bad number");
      xv = (u16)(xv * b) + c;
      ap++;
    }
    return;
  }
  aget();
  if (aw[0] == 0) { error("value expected"); al[ap] = 0; return; }
  if (aw[0] == '@') { xc = XLAB; xn = lolook(); return; }
  b = nlook();
  if (nkind[b] == 4) xv = nval[b];
  else { xc = XNAM; xn = b; }
}
void aexpr() {
  u8 c;
  u8 k;
  u16 n;
  u16 v;
  xm = 0;
  aterm();
  while (1) {
    ablanks();
    c = al[ap];
    if (c != '+' && c != '-' && c != '*' && c != '/') return;
    ap++;
    ablanks();
    k = xc;
    n = xn;
    v = xv;
    aterm();
    if (c == '+' && k == XNUM) v += xv;
    else if (c == '-' && k == XNAM && xc == XNAM && xm == 0) { xm = (u8)xn; xn = n; v -= xv; }
    else {
      if (xc != XNUM || k != XNUM && c != '+' && c != '-') error("not with an address");
      xc = k;
      xn = n;
      if (c == '+') v += xv;
      else if (c == '-') v -= xv;
      else if (c == '*') v = (u16)(v * xv);
      else if (xv) v = v / xv;
    }
    xv = v;
  }
}
/* < and > in front. returns what part is meant */
u8 apart() {
  u8 k;
  k = KWORD;
  ablanks();
  if (al[ap] == '<') k = KLOW;
  if (al[ap] == '>') k = KHIGH;
  if (k) ap++;
  aexpr();
  return k;
}
/* the value goes out */
void aput(u8 k) {
  u8 c;
  if (xc == XNUM) {
    if (k != KHIGH) putb((u8)xv);
    if (k != KLOW) putb((u8)(xv >> 8));
    return;
  }
  if (xc == XPC) { putb((u8)xv - 2); return; }
  if (secend) begin();
  if (xm) { item(OMINUS); ow(xm); xm = 0; }
  c = xc - 1;
  c = (u8)(c << 1) + (u8)(k << 3);
  if (xv) c++;
  item(c + 64);
  ow((u8)xn);
  if (xc != XNAM) ow((u8)(xn >> 8));
  if (xv) ow2(xv);
  pc += k == KWORD ? 2 : 1;
}
/* * as a value: a label */
void ahere() {
  if (xc == XPC) {
    if (secend) begin();
    xc = XLAB;
    xn = ++label;
    item(ODEF + XLAB); ow2(xn);
  }
}
/* the macros all programs can use. ?1 is what comes after the name */
u8 *findmac() {
  if (streq(aw, "ioin") || streq(aw, "ioout")) {
    usesram = 1;
    if (allram == 0) return "";
    if (aw[3] == 'n') return " lda #$36\n sta r6510\n";
    return " lda #$34\n sta r6510\n";
  }
  if (streq(aw, "args")) return " jsr rargs\n .byte ?1*2\n .word arg\n";
  if (streq(aw, "argb")) return " jsr rargw\n .byte ?1\n .word arg\n";
  if (streq(aw, "ropn")) return "r?1c jsr rword\n jmp r?1t\nr?1m jsr rmemw\n jmp r?1t\nr?1b jsr rmemb\n jmp r?1t\nr?1s jsr rpop\nr?1t\n";
  return 0;
}
void expand() {
  u8 *p;
  u8 c;
  p = macro;
  macro = 0;
  while (c = *p++) {
    if (c == '?') { p++; os(marg); }
    else oc(c);
  }
}
void adirect() {
  u8 t;
  u8 c;
  aget();
  if (streq(aw, "macro")) { inmac = 1; return; }
  t = streq(aw, "ifdef");
  if (t || streq(aw, "ifndef")) {
    if (askip) { askip++; return; }
    ablanks();
    aget();
    if (streq(aw, "allram")) { usesram = 1; c = allram; }
    else if (sfile) { secend = 1; return; }
    else c = nfind() != 0;
    if (c == t) adepth++;
    else askip = 1;
    return;
  }
  if (streq(aw, "else")) {
    if (askip == 1) { askip = 0; adepth++; }
    else if (askip == 0) { adepth--; askip = 1; }
    return;
  }
  if (streq(aw, "endif")) {
    if (askip) askip--;
    else if (adepth) adepth--;
    else if (sfile) secend = 1;
    else error("no .ifdef");
    return;
  }
  if (askip) return;
  t = streq(aw, "word");
  if (t || streq(aw, "byte") || streq(aw, "text")) {
    do {
      ablanks();
      if (al[ap] == '"') {
        ap++;
        while (al[ap] != '"' && al[ap] != 0) putb(tochar(al[ap++]));
        ap++;
      }
      else {
        c = apart();
        ahere();
        if (c == KWORD && t == 0) c = KLOW;
        aput(c);
      }
      ablanks();
      c = al[ap++];
    } while (c == ',');
    return;
  }
  if (streq(aw, "fill")) { ablanks(); aexpr(); fill(xv); return; }
  if (streq(aw, "error")) {
    if (secend) begin();
    ablanks();
    item(OERROR);
    ap++;
    while (al[ap] != '"' && al[ap] != 0) ow(tochar(al[ap++]));
    ow(0);
    return;
  }
  if (streq(aw, "include") == 0) error("unknown directive");
}
/* the line in al */
void asmline() {
  u8 c;
  u8 i;
  u8 k;
  u8 w;                                 /* the way */
  u16 m;
  al[an] = 0;
  if (an == 0) return;
  an = ap = 0;
  if (inmac) {
    if (al[1] == '.' && al[2] == 'e' && al[3] == 'n' && al[4] == 'd' && al[5] == 'm') inmac = 0;
    return;
  }
  c = al[0];
  if (askip) {
    ablanks();
    if (al[ap] == '.') { ap++; adirect(); }
    return;
  }
  roomy();
  if (c < 4) {                          /* 1 to 3: see olab */
    if (secend) begin();
    item(ODEF + c); ow(al[1]); ow(al[2]);
    ap = 3;
  }
  else if (c != ' ' && c != ';' && c != 9 && c != '.') {
    aget();
    if (aw[0] == 0) { error("label expected"); return; }
    ablanks();
    c = al[ap];
    if (c == '.' && al[(u8)(ap + 1)] == 's') return;    /* .set is for small c */
    if (c == '=') {
      ap++;
      ablanks();
      i = 0;
      i = nfind();
      if (i == 0) i = nadd(aw, 0);
      aexpr();
      if (xc == XNUM) {
        nkind[i] = 4;
        nval[i] = xv;
        if (nsym) { item(OABS); otext(ntext + noff[i]); ow2(xv); }
        if (sfile == 2 && i == nnam) {
          /* a long list of names: link has to know them, we do not */
          strcp(aw, ntext + noff[i]);
          nfind();
          nhash[hidx] = nnext[i];
          ntextp = noff[i];
          nnam--;
        }
        return;
      }
      if (nkind[i] == 0) { nkind[i] = 1; item(ONAME); ow(i); otext(ntext + noff[i]); }
      if (xc == XNAM) { item(OSAMEN); ow(i); ow((u8)xn); }
      else if (xc == XPC) { if (secend) begin(); item(ODEFN); ow(i); ow2(xv); }
      else error("not with an address");
      return;
    }
    if (secend) begin();
    if (aw[0] == '@') { m = lolook(); item(ODEF + XLAB); ow2(m); }
    else {
      nlo = lotp = 0;
      i = nlook();
      if (nkind[i] != 1) error("defined twice:");
      nkind[i] = 2;
      item(ODEF + XNAM); ow(i);
    }
  }
  ablanks();
  c = al[ap];
  if (c == 0 || c == ';') return;
  if (c == '.') { ap++; adirect(); return; }
  /* the instruction: they are in the order of the alphabet */
  aget();
  c = aw[0] & 31;
  k = aw[1] & 31;
  w = aw[2] & 31;
  i = 0;
  if (aw[3]) i = 56;
  while (i < 56) {
    if ((ml1[i] & 31) == c) { if ((ml2[i] & 31) == k && (ml3[i] & 31) == w) break; }
    i++;
  }
  ablanks();
  if (i == 56) {
    if (streq(aw, "org")) return;       /* link knows */
    macro = findmac();
    if (macro == 0) { error("no such instruction"); return; }
    i = 0;
    while (al[ap] > ' ' && i < 7) marg[i++] = al[ap++];
    marg[i] = 0;
    return;
  }
  if (secend) begin();
  c = mcode[i];
  i = mclass[i];
  if (i == 11) { putb(c); return; }
  if (i == 10) {
    aexpr();
    if (xc == XNUM) error("a label, please");
    putb(c);
    aput(KREL);
    return;
  }
  k = al[ap];
  w = 1;
  if (k == '(') {
    ap++;
    aexpr();
    w = 7;
    if (al[ap] == ')') {
      ap++;
      ablanks();
      w = 8;
      if (i == 12) { putb(0x6c); aput(KWORD); return; }
    }
    k = KLOW;
  }
  else if (k == '#') {
    ap++;
    w = 0;
    k = apart();
    if (k == KWORD) k = KLOW;
  }
  else if (k == 0 || k == ';' || (k == 'a' || k == 'A') && isal(al[(u8)(ap + 1)]) == 0 && isnum(al[(u8)(ap + 1)]) == 0) { w = 9; }
  else {
    k = apart();
    ahere();
    if (i > 11) { putb(c); aput(KWORD); return; }
    if (al[ap] == ',') {
      ap++;
      ablanks();
      w = 3;
      if ((al[ap] & 31) == 25) w = 5;
    }
    /* 8 or 16 bits? */
    m = mways[i];
    if (k == KWORD && (xc != XNUM || xv > 255) || (m >> w & 1) == 0) {
      if (m >> (u8)(w + 1) & 1) w++;
      k = (w & 1) == 0 ? KWORD : KLOW;
    }
    else k = KLOW;
  }
  if (i > 9 || (mways[i] >> w & 1) == 0) { error("not with this instruction"); return; }
  putb(c + (i < 2 ? madd1[w] : madd2[w]));
  if (w == 9) return;
  ahere();
  aput(k);
}

/* ------------------------------------------------ output */
/* assembly, a character at a time */
void oc(u8 c) {
  if (mute) return;
  if (c == CR || c == '\n') asmline();
  else if (an < 254) al[an++] = c;
}
void os(u8 *s) {
  while (*s) oc(*s++);
}
void on(u16 n) {
  if (n > 9) on(n / 10);
  oc((u8)(n % 10) + '0');
}
/* a value that is no text: class and number */
void oval(u8 c, u16 n) {
  oc(c);
  if (mute) return;
  al[an++] = (u8)n;
  al[an++] = (u8)(n >> 8);
}
void olab(u16 n) {
  oval(XLAB, n);
}
/* function n: 0 its variables, 1 what it begins and 2 what it ends with */
void ofn(u8 c, u8 n) {
  oval(XFUN, (u16)(n * 3) + c);
}

/* name of the variable vs, plus offset n */
void oname(u16 n) {
  u8 c;
  c = sflag[vs] & FCLASS;
  if (c == CLOC) { ofn(0, curfn); n = n + sval[vs]; }
  else if (c == CSTA) olab(sval[vs]);
  else { oc('z'); os(pool + sname[vs]); }
  if (n) { oc('+'); on(n); }
}
void flushp() {
  u8 p;
  p = pend;
  pend = 0;
  if (p == 1) os(" pha\n txa\n pha\n");
  else if (p == 2) os(" pha\n");
  else if (p == 3) os(" jsr wph4\n");
  else if (p == 4) os(" jsr wph8\n");
}
/* one or more instructions. in s: %m operand, %h its high byte, %o
   operand or constant or register, %n the number en, %l label en,
   %c the low 16 bits of the constant */
void e(u8 *s) {
  u8 c;
  if (pend) flushp();
  cflag = 0;
  while (c = *s++) {
    if (c != '%') oc(c);
    else {
      c = *s++;
      if (c == 'o') {
        if (vk == CST) { oc('#'); on((u8)cv); }
        else if (vk == REG) os("rt");
        else oname(vv);
      }
      else if (c == 'm') oname(vv);
      else if (c == 'h') oname(vv + 1);
      else if (c == 'c') on((u16)cv);
      else if (c == 'n') on(en);
      else olab(en);
    }
  }
  oc(CR);
}
void e1(u8 *s, u16 n) {
  en = n;
  e(s);
}
void jump(u16 n) {
  e1(" jmp %l", n);
}
void place(u16 n) {
  if (pend) flushp();
  cflag = 0;
  olab(n);
  oc(CR);
}
/* n bytes of the constant */
void cwords(u8 n) {
  u8 *p;
  p = (u8 *)&cv;
  while (n--) putb(*p++);
}
void where() {
  errors++;
  print(files + depth * 17);
  print(" ");
  putdec(lineno);
  print(": ");
}
void enough() {
  putch(CR);
  if (errors > 20) quit(1);
}
void error(u8 *s) {
  where();
  print(s);
  print(" ");
  if (tok == ID) print(name);
  enough();
}
void fatal(u8 *s) {
  error(s);
  quit(1);
}
u16 sizeoft(u8 t) {
  if (t >= PTR) return 2;
  if (t > S64) return ssize[t];
  return tsize[t];
}
void tname(u8 t) {
  if (t >= PTR) print("pointer");
  else if (t > S64) print("struct");
  else if (t == 0) print("void");
  else {
    if (t & 1) putch('u');
    else putch('s');
    putdec(tsize[t] * 8);
  }
}
void badtypes(u8 a, u8 b, u8 *s) {
  where();
  tname(a);
  print(*s == 'n' ? " to " : " and ");
  tname(b);
  print(": ");
  print(s);
  enough();
}

/* ------------------------------------------------ input */
s16 rdch() {
  if (ip == in) {
    in = (u8)dread(2, ibuf, 254);
    ip = 0;
    if (in == 0) return -1;
  }
  return ibuf[ip++];
}
u8 rdline() {
  s16 c;
  u16 n;
  n = 0;
  while (1) {
    c = rdch();
    if (c < 0) {
      if (n) break;
      line[0] = 0;
      return 0;
    }
    if (c == CR) break;
    if (n < 255) line[n++] = fixch((u8)c);
    else if (n == 255) { n++; error("line too long"); }
  }
  if (n > 255) n = 255;
  line[n] = 0;
  lp = 0;
  lineno++;
  return 1;
}
void openin() {
  ip = in = 0;
  if (dopen(2, files + depth * 17, 0)) fatal("cannot open file");
}
u8 streq(u8 *a, u8 *b) {
  while (*a == *b) {
    if (*a == 0) return 1;
    a++; b++;
  }
  return 0;
}
void strcp(u8 *d, u8 *s) {
  while (*d++ = *s++) ;
}
u8 isal(u8 c) {
  if (c >= 'a' && c <= 'z') return 1;
  return c >= 'A' && c <= 'Z' || c == '_';
}
u8 isnum(u8 c) {
  return c >= '0' && c <= '9';
}
void blanks() {
  while (line[lp] == ' ' || line[lp] == 9) lp++;
}
void getname() {
  u8 n;
  u8 c;
  n = 0;
  while (1) {
    c = line[lp];
    if (isal(c) == 0 && isnum(c) == 0) break;
    if (n < 19) name[n++] = c;
    lp++;
  }
  name[n] = 0;
}
/* a "file name" to sbuf */
void getfile() {
  u8 q;
  blanks();
  q = line[lp++];
  if (q == '<') q = '>';
  slen = 0;
  while (line[lp] && line[lp] != q && slen < 16) sbuf[slen++] = line[lp++];
  sbuf[slen] = 0;
}
u16 find(u8 ns) {
  u8 h;
  u16 i;
  u8 *p;
  h = ns;
  p = name;
  while (*p) { h <<= 1; h += *p++; }
  hidx = h & 63;
  i = hash[hidx];
  while (i) {
    if (sns[i] == ns) {
      if (streq(pool + sname[i], name)) return i;
    }
    i = snext[i];
  }
  return 0;
}
u16 save(u8 *s) {
  u16 p;
  p = poolp;
  while (*s) pool[poolp++] = *s++;
  pool[poolp++] = 0;
  if (poolp > POOL - 204) fatal("too many names");
  return p;
}
/* add the name just looked for */
u16 add(u8 class, u8 type, u16 val, u8 ns) {
  if (++nsym == MAXSYM) fatal("too many symbols");
  sname[nsym] = save(name);
  snext[nsym] = hash[hidx];
  hash[hidx] = nsym;
  sflag[nsym] = (u8)(tq << 5) | class;
  stype[nsym] = type;
  sval[nsym] = val;
  sdim[nsym] = 0;
  sns[nsym] = ns;
  return nsym;
}
/* forget symbols down to n */
void forget(u16 n) {
  u8 h;
  while (nsym > n) {
    h = 0;
    while (hash[h] != nsym) h++;
    hash[h] = snext[nsym];
    poolp = sname[nsym];
    nsym--;
  }
}
/* the constant is the value of symbol s. more than 16 bits, or below
   0: the value is in the pool, and the size is 1, or 2 below 0 */
void setcon(u16 s) {
  sval[s] = (u16)cv;
  sdim[s] = 0;
  if (cneg || cv > 0xffff) {
    sval[s] = poolp;
    sdim[s] = cneg ? 2 : 1;
    *(u64 *)(pool + poolp) = cv;
    poolp += 8;
  }
}
/* and back, to the current token */
void getcon(u16 s) {
  tok = NUM;
  tneg = 0;
  if (sdim[s]) { tnum = *(u64 *)(pool + sval[s]); tneg = sdim[s] == 2; }
  else tnum = sval[s];
}

/* one line of assembly. {name} is a c variable */
void rawline() {
  u8 c;
  if (pend) flushp();
  cflag = 0;
  while (c = line[lp]) {
    if (c == '{' && sfile == 0) {
      lp++;
      getname();
      vs = find(0);
      if (vs == 0) error("unknown");
      else if ((sflag[vs] & FCLASS) == CCON) on(sval[vs]);
      else oname(0);
      if (line[lp] == '}') lp++;
    }
    else { oc(c); lp++; }
  }
  oc(CR);
  if (macro) expand();
}
/* text up to #endasm */
void rawasm() {
  while (rdline()) {
    if (line[0] == '#' && line[1] == 'e') { line[0] = 0; break; }
    rawline();
  }
  if (adepth) error(".endif missing");
  adepth = askip = 0;
}
void defnum() {
  defining = 1;
  next();
  defining = 0;
}
/* the rest of the line, after #if. 1 = it is false. we may be in the middle of
   anything, so the current value has to stay */
u8 condition() {
  u8 k;
  u8 t;
  u8 n;
  u8 o;
  u8 m;
  u16 a;
  u16 b;
  u64 v;
  k = vk; t = vt; n = cneg; o = note; m = mute; a = vv; b = arr; v = cv;
  mute = 1;
  defining = 2;
  next();
  constant();
  if (tok) error("syntax error");
  defining = 0;
  tok = cv == 0;
  vk = k; vt = t; cneg = n; note = o; mute = m; vv = a; arr = b; cv = v;
  return tok;
}
void directive() {
  u16 s;
  lp++;
  blanks();
  getname();
  if (streq(name, "endif")) {
    if (skipping) skipping--;
    return;
  }
  s = streq(name, "elif");
  if (s || streq(name, "else")) {
    /* after a part that was good all others are left out */
    if (skipping == 0) skipping = taken = 1;
    else if (skipping == 1 && taken == 0) {
      skipping = 0;
      if (s) skipping = condition();
    }
    return;
  }
  s = streq(name, "ifdef");
  if (s || streq(name, "ifndef") || streq(name, "if")) {
    if (skipping) { skipping++; return; }
    taken = 0;
    if (name[2] == 0) { skipping = condition(); return; }
    blanks();
    getname();
    skipping = (find(0) != 0) != s;
    return;
  }
  if (skipping) return;
  if (streq(name, "define")) {
    blanks();
    getname();
    s = find(0);
    if (s == 0) s = add(CCON, LIT, 1, 0);
    blanks();
    defining = 1;
    next();
    if (tok) { constant(); setcon(s); }
    defining = 0;
    return;
  }
  if (streq(name, "include")) {
    getfile();
    if (depth == 3) { error("too deep"); return; }
    dclose(2);
    flines[depth] = lineno;
    depth++;
    strcp(files + depth * 17, sbuf);
    lineno = 0;
    openin();
    return;
  }
  if (streq(name, "asm")) { isasm = 1; return; }
  if (streq(name, "lib")) {
    getfile();
    /* libx.s here means libx.o. libx.n is for small c only */
    if (sbuf[--slen] != 'n') { sbuf[slen] = 'o'; item(OLIB); otext(sbuf); }
    return;
  }
  if (streq(name, "export")) {
    getfile();
    item(OFLAGS); ow(2); otext(sbuf);
    flags(3);
    return;
  }
  /* #library "file" x: the functions of this source are a library. the
     rest is for small c */
  if (streq(name, "library")) {
    getfile();
    objname(sbuf);
    islib = 1;
    return;
  }
  if (streq(name, "allram")) {
    if (allram == 0) { item(OFLAGS); ow(1); }
    allram = 1;
    return;
  }
  /* all the math of a size, for overlays */
  if (streq(name, "math")) {
    defnum();
    if (tnum == 32) flags(4);
    if (tnum == 64) flags(8);
    return;
  }
  if (streq(name, "overlay")) {
    defnum();
    ovl = (u16)tnum;
    getfile();
    item(OFLAGS); ow(4); ow2(ovl); otext(sbuf);
    return;
  }
  if (streq(name, "entry")) {
    blanks();
    getname();
    os(" jmp z"); os(name); oc(CR);
    return;
  }
  error("unknown directive");
}
/* next line with something on it. 0 at the end */
u8 nextline() {
  u16 i;
  while (1) {
    while (rdline() == 0) {
      dclose(2);
      if (depth == 0) return 0;
      depth--;
      openin();
      i = flines[depth];
      lineno = 0;
      while (i--) rdline();
    }
    if (line[0] == '#') {
      directive();
      if (isasm) return 1;
    }
    else if (skipping == 0) return 1;
  }
}
/* the character at ep, or what \ makes of the ones after it */
u8 *ep;
u8 escape() {
  u8 c;
  u8 d;
  u8 n;
  u8 b;
  c = *ep++;
  if (c != '\\') return tochar(c);
  c = *ep++;
  if (c == 'n' || c == 'r') return CR;
  if (c == 't') return 9;
  /* \x41, or \101 */
  b = 8;
  n = 3;
  if (c == 'x') { b = 16; n = 2; }
  else if (c > '7' || isnum(c) == 0) return tochar(c);
  else ep--;
  c = 0;
  while (n--) {
    d = *ep;
    if (isnum(d)) d -= '0';
    else if (isal(d)) d = (d & 31) + 9;
    else break;
    if (d >= b) break;
    c = (u8)(c * b) + d;
    ep++;
  }
  return c;
}
u8 two(u8 c, u8 t) {
  if (line[lp] == c) { lp++; tok = t; return 1; }
  return 0;
}
/* operator n, or n= */
void oper(u8 n) {
  tok = OPR + n;
  tokv = n;
  two('=', ASG);
}
void number() {
  u8 b;
  u8 c;
  u8 d;
  u16 w;
  tok = NUM;
  tneg = 0;
  b = 10;
  if (line[lp] == '0') {
    lp++;
    b = 8;
    if (line[lp] == 'x' || line[lp] == 'X') { lp++; b = 16; }
  }
  w = 0;
  tnum = 0;
  while (1) {
    c = line[lp];
    d = c - '0';
    if (d > 9) {
      if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
      else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
      else break;
      if (b != 16) break;
    }
    if (d >= b) error("not octal");
    lp++;
    /* the quick way while it fits in 16 bits */
    if (w < 4000 && tnum == 0) w = (u16)(w * b) + d;
    else {
      if (tnum == 0) tnum = w;
      if (tnum > 0x0fffffffffffffff && (b == 16 || tnum > 1844674407370955161)) error("number too big");
      tnum = tnum * b + d;
      if (tnum < d) error("number too big");
    }
  }
  if (tnum == 0) tnum = w;
  if (c == 'u' || c == 'U') lp++;
}
void next() {
  u8 c;
  u16 d;
  while (1) {
    blanks();
    c = line[lp];
    if (c == '/' && line[lp + 1] == '*') {
      lp += 2;
      while (line[lp] != '*' || line[lp + 1] != '/') {
        if (line[lp]) lp++;
        else if (rdline() == 0) { error("comment not closed"); tok = 0; return; }
      }
      lp += 2;
    }
    else if (c == 0 || c == '/' && line[lp + 1] == '/') {
      line[lp] = 0;
      if (defining || nextline() == 0) { tok = 0; return; }
      if (isasm) { isasm = 0; tok = KASM; return; }
    }
    else break;
  }
  if (isnum(c)) { number(); return; }
  if (isal(c)) {
    getname();
    tok = ID;
    d = find(0);
    if (d) {
      if ((sflag[d] & FCLASS) == CKEY) tok = (u8)sval[d];
      else if ((sflag[d] & FCLASS) == CCON) getcon(d);
    }
    return;
  }
  lp++;
  tok = c;
  switch (c) {
    case '\'':
      tok = NUM;
      tneg = 0;
      ep = line + lp;
      tnum = escape();
      lp = (u16)(ep - line);
      if (line[lp] == '\'') lp++;
      else error("' missing");
      break;
    case '"':
      tok = STR;
      slen = 0;
      while (line[lp] != '"') {
        if (line[lp] == 0 || slen > 198) { error("\" missing"); return; }
        sbuf[slen++] = line[lp];
        if (line[lp++] == '\\') sbuf[slen++] = line[lp++];
      }
      sbuf[slen] = 0;
      lp++;
      break;
    case '*': oper(MUL); break;
    case '/': oper(DIV); break;
    case '%':
      if (two('>', '}') == 0) oper(MOD);
      break;
    case '+':
      if (two('+', INC) == 0) oper(ADD);
      break;
    case '-':
      if (two('-', DEC) == 0) { if (two('>', ARROW) == 0) oper(SUB); }
      break;
    case '<':
      if (two('<', 0)) oper(SHL);
      else if (two('%', '{') == 0) { if (two('=', OPR + LE) == 0) tok = OPR + LT; }
      break;
    case '>':
      if (two('>', 0)) oper(SHR);
      else if (two('=', OPR + GE) == 0) tok = OPR + GT;
      break;
    case '=':
      tokv = 0;
      if (two('=', OPR + EQ) == 0) tok = ASG;
      break;
    case '!': two('=', OPR + NE); break;
    case '&':
      if (two('&', OPR + LAND) == 0) oper(AND);
      break;
    case '|':
      if (two('|', OPR + LOR) == 0) oper(OR);
      break;
    case '^': oper(XOR); break;
  }
}
u8 accept(u8 t) {
  if (tok == t) { next(); return 1; }
  return 0;
}
void need(u8 t) {
  if (accept(t) == 0) {
    error("syntax error");
    if (tok) next();
  }
}

/* ------------------------------------------------ constants */
u8 *cbytes() {
  return (u8 *)&cv;
}
/* cut the constant to type t */
void trunc(u8 t) {
  u8 *p;
  u8 n;
  p = cbytes();
  n = (u8)sizeoft(t);
  cneg = 0;
  if (t < PTR && (t & 1) == 0 && *(p + n - 1) > 127) cneg = 1;
  while (n < 8) p[n++] = cneg ? 255 : 0;
}
/* 1 if the constant fits in type t */
u8 cfits(u8 t) {
  u8 *p;
  u8 n;
  u8 i;
  if (t >= PTR) return cv == 0;
  p = cbytes();
  n = (u8)sizeoft(t);
  i = n;
  while (i < 8) { if (p[i++] != (cneg ? 255 : 0)) return 0; }
  if (t & 1) return cneg == 0;
  return (*(p + n - 1) > 127) == cneg;
}
/* the type of a plain number next to type t: t itself, or the
   smallest that holds it */
u8 lit(u8 t) {
  u8 s;
  if (t <= S64) { if (cfits(t)) return t; }
  s = U8;
  if (cneg || (t & 1) == 0) s = S8;
  while (s < U64 && cfits(s) == 0) s += 2;
  return s;
}
void swapv() {
  u64 v;
  u8 n;
  v = cv; cv = lcv; lcv = v;
  n = cneg; cneg = lneg; lneg = n;
}
/* every value of type a is in type b too, and it is not the same */
u8 fitsin(u8 a, u8 b) {
  if (a >= PTR || b >= PTR) return a >= PTR && b >= PTR && (a == PTR || b == PTR);
  if (a == 0 || a > S64 || b > S64) return 0;
  return tsize[b] > tsize[a] && ((a & 1) || (b & 1) == 0);
}
void sumerr() {
  error("cast one side of the sum first");
}
/* can the value go to type t without a cast? */
void check(u8 t) {
  if (vt == t) return;
  if (vk == CST && vt < PTR) {
    if (cfits(t) == 0) error("number does not fit");
    return;
  }
  if (fitsin(vt, t)) { if (note == SUM) sumerr(); return; }
  if (note != 0 && note != SUM && fitsin(note, t) || note == t && t != 0) return;
  badtypes(vt, t, "needs a cast");
}
/* the constants lcv o cv */
void fold(u8 o) {
  u64 a;
  u64 b;
  u8 n;
  u8 m;
  u8 bad;
  a = lcv;
  b = cv;
  n = lneg;
  m = cneg;
  vt = LIT;
  note = 0;
  bad = 0;
  if (o >= LT && o <= NE) {
    if (a == b && n == m) bad = 2;
    else if (n == m) bad = a < b;
    else bad = n;                       /* 0 greater, 1 less, 2 equal */
    m = 0;
    switch (o) {
      case LT: m = bad == 1; break;
      case GT: m = bad == 0; break;
      case LE: m = bad != 0; break;
      case GE: m = bad != 1; break;
      case EQ: m = bad == 2; break;
      case NE: m = bad != 2; break;
    }
    cv = m;
    cneg = 0;
    return;
  }
  switch (o) {
    case SUB:
      if (n == 0 && m == 0) {
        cv = a - b;
        cneg = a < b;
        if (cneg && cv <= 0x7fffffffffffffff) bad = 1;
        break;
      }
      b = 0 - b;
      if (b != 0) m ^= 1;
    case ADD:
      cv = a + b;
      if (n != m) cneg = cv >= a;
      else {
        cneg = n;
        if (n) bad = cv <= 0x7fffffffffffffff;
        else bad = cv < a;
      }
      break;
    case MUL:
    case DIV:
    case MOD:
      if (n) a = 0 - a;
      if (m) b = 0 - b;
      if (o == MUL) {
        cv = a * b;
        if (a > 0xffffffff || b > 0xffffffff) { if (a != 0 && b != 0) bad = cv / a != b; }
      }
      else if (b == 0) { error("divide by 0"); return; }
      else if (o == DIV) cv = a / b;
      else { cv = a % b; m = 0; }
      cneg = 0;
      if (n != m && cv != 0) { cv = 0 - cv; cneg = 1; }
      break;
    case SHL:
      cv = a << (u8)b;
      cneg = n;
      if (n == 0) bad = cv >> (u8)b != a;
      break;
    case SHR:
      if (n) cv = ~(~a >> (u8)b);
      else cv = a >> (u8)b;
      cneg = n;
      break;
    case AND: cv = a & b; cneg = n & m; break;
    case XOR: cv = a ^ b; cneg = n ^ m; break;
    case OR: cv = a | b; cneg = n | m; break;
  }
  if (bad) error("number too big");
}

/* ------------------------------------------------ values */
/* the string in sbuf as data. returns its length */
u8 textout() {
  u8 n;
  n = 1;
  ep = sbuf;
  while (ep < sbuf + slen) { n++; putb(escape()); }
  putb(0);
  return n;
}
/* the letter for size z: b r d q */
u8 zrow(u8 z) {
  if (z == 1) return 0;
  if (z == 2) return 1;
  if (z == 4) return 2;
  return 3;
}
/* call math routine h for size z. e() has to go on after the name */
void math(u8 z, u8 h) {
  u8 i;
  if (pend) flushp();
  os(" jsr ");
  oc(hlet[zrow(z)]);
  h = (u8)(h * 3);
  i = 0;
  while (i++ < 3) oc(hname[h++]);
}
void settle();
/* the code for a value of size z */
u8 pcode(u8 t) {
  u8 z;
  z = (u8)sizeoft(t);
  if (z == 1) return 2;
  if (z == 2) return 1;
  if (z == 4) return 3;
  return 4;
}
/* load the constant as z bytes */
void loadc(u8 z) {
  if (z == 1) e1(" lda #%n", (u8)cv);
  else if (z == 2) {
    e1(" lda #%n", (u8)cv);
    e1(" ldx #%n", (u8)(cv >> 8));
  }
  else {
    e1(" jsr wlc%n", z);
    cwords(z);
  }
}
/* get the value into a, or a and x, or wa */
void load() {
  u8 k;
  u8 z;
  k = vk;
  if (k == CST) { if (vt == LIT) vt = lit(LIT); }
  vk = ACC;
  if (k == ACC) return;
  if (vt == 0) { error("has no value"); return; }
  if (vt > S64 && vt < PTR) { error("struct used as a value"); return; }
  z = (u8)sizeoft(vt);
  if (k == CST) loadc(z);
  else if (k == ADR) e(" lda #<%m\n ldx #>%m");
  else if (k == MEM) {
    if (z > 2) e1(" jsr wld%n\n .word %m", z);
    else if (z == 1) e(" lda %m");
    else e(" lda %m\n ldx %h");
  }
  else if (k == IND) {
    if (z > 2 || vv > 254) settle();
    if (z > 2) e1(" jsr wli%n", z);
    else {
      if (vv) e1(" ldy #%n", vv);
      if (z == 1) e(vv ? " jsr rldby" : " jsr rldb");
      else e(vv ? " jsr rldwy" : " jsr rldw");
    }
  }
  else if (k == IDX) e(" tay\n lda %m,y");
  else if (k == FLG) e1(" jsr rflg%n", vv);
  else {
    e(" lda #1\n .byte $2c");
    place(vv);
    e(" lda #0");
  }
}
/* the value is in the registers: from type f to type t */
void convacc(u8 f, u8 t) {
  u8 a;
  u8 b;
  u8 s;
  a = (u8)sizeoft(f);
  b = (u8)sizeoft(t);
  if (b <= a) {
    if (a > 2) {
      if (b == 1) e(" lda wa");
      else if (b == 2) e(" lda wa\n ldx wa+1");
    }
    return;
  }
  s = f < PTR && (f & 1) == 0;
  if (a == 1) e(s ? " jsr rsxt" : " ldx #0");
  if (b > 2) {
    if (a < 4) e(s ? " jsr wexs" : " jsr wexu");
    else e(s ? " jsr wx4s" : " jsr wx4u");
  }
}
/* make the value one of type t, as a cast does */
void conv(u8 t) {
  u8 f;
  u16 a;
  u16 b;
  f = vt;
  note = 0;
  if (vk == CST) { trunc(t); vt = t; return; }
  if (f == 0) load();
  a = sizeoft(f);
  b = sizeoft(t);
  if (b > a || a > b && vk != MEM && vk != IND) { load(); convacc(f, t); }
  vt = t;
}
/* an address in ax plus vv becomes a plain pointer value */
void settle() {
  if (vv) e1(" jsr rplus\n .word %n", vv);
  vv = 0;
}
/* a%y: to an address */
void unidx() {
  if (vk == IDX) {
    e(" ldx #0\n jsr rplus\n .word %m");
    vk = IND;
    vv = 0;
  }
}
u16 newlab() {
  return ++label;
}
/* make the value a condition */
void truth() {
  u8 k;
  u8 z;
  if (vk == CST) { vv = cv != 0; return; }
  if (vk == FLG || vk == LOG) return;
  z = (u8)sizeoft(vt);
  if (vk == MEM && z == 2) e(" lda %m\n ora %h");
  else {
    k = vk;
    load();
    if (z > 2) e1(" jsr wts%n", z);
    else if (z == 2) e(" stx rt\n ora rt");
    else if (k == ACC) e(" tay");
  }
  vk = FLG;
  vv = 1;
}
void branch(u8 b) {
  if (b == 0) os(" beq");
  else if (b == 1) os(" bne");
  else if (b == 2) os(" bcs");
  else if (b == 3) os(" bcc");
  else if (b == 4) os(" bvs");
  else os(" bvc");
  os(" *+5\n");
}
/* go on if true. returns the label where false goes */
u16 ifalse() {
  u16 l;
  truth();
  if (vk == LOG) return vv;
  l = newlab();
  if (vk == CST) {
    if (vv == 0) jump(l);
    return l;
  }
  if (pend) flushp();
  branch((u8)vv);
  jump(l);
  return l;
}
void iftrue(u16 l) {
  truth();
  if (vk == LOG) { jump(l); place(vv); }
  else if (vk == CST) { if (vv) jump(l); }
  else {
    if (pend) flushp();
    branch((u8)vv ^ 1);
    jump(l);
  }
}
/* false goes to l */
void falseto(u16 l) {
  u16 m;
  u16 n;
  m = ifalse();
  n = newlab();
  jump(n);
  place(m);
  jump(l);
  place(n);
}
/* multiply the 16 bit value by a constant */
void scale(u16 n) {
  if (n == 1) return;
  load();
  if (n == 2) e(" jsr rdbl");
  else {
    math(2, HMUL);
    e1("c\n .word %n", n);
  }
}

/* the type both sides get. left is of kind k, type t */
u8 join(u8 k, u8 t) {
  u8 a;
  a = vt;
  if (k == CST && t == LIT) {
    swapv();
    t = lit(a);
    swapv();
  }
  if (vk == CST && a == LIT) a = lit(t);
  if (t == a) return t;
  if (fitsin(t, a)) { if (lnote == SUM) sumerr(); return a; }
  if (fitsin(a, t)) { if (note == SUM) sumerr(); return t; }
  if (note != 0 && note != SUM) { if (note == t || fitsin(note, t)) return t; }
  if (lnote != 0 && lnote != SUM) { if (lnote == a || fitsin(lnote, a)) return a; }
  badtypes(t, a, "do not mix without a cast");
  return t;
}
/* the pointer part of apply: pointer + number, pointer - pointer.
   returns the size to divide by, or 0 */
u16 ptrs(u8 o, u8 t) {
  u16 z;
  if (o >= LT && o <= NE) {
    if (vk == CST && vt == LIT) { if (cv == 0) return 0; }
    else if (vt == t || fitsin(vt, t)) return 0;
  }
  else if (t >= PTR && (o == ADD || o == SUB)) {
    z = sizeoft(t - PTR);
    if (vt >= PTR) { if (o == SUB && vt == t) return z; }
    else if (vk == CST) { cv = cv * z; trunc(U16); return 0; }
    else if (sizeoft(vt) < 3 && vt != 0) {
      if (sizeoft(vt) == 1 && note == SUM) sumerr();
      if (z != 1 || vt == S8) { conv(U16); scale(z); }
      return 0;
    }
  }
  badtypes(t, vt, "do not mix");
  return 0;
}
/* the routine for operator o. s: signed, m: see mulm */
u8 routine(u8 o, u8 s, u8 m, u8 z) {
  switch (o) {
    case ADD: return HADD;
    case SUB: return HSUB;
    case AND: return HAND;
    case OR: return HORA;
    case XOR: return HXOR;
    case SHL: return HSHL;
    case SHR: return s ? HSHR : HUSR;
    case DIV: return s ? HDIV : HUDV;
    case MOD: return s ? HMOD : HUMD;
    case MUL:
      if (m == 2 || z == 8) return s ? HMSC : HMUC;
      if (m == 1 && z != 1) return HMUL;
      return s ? HSMW : HMLW;
    case EQ:
    case NE: return HUCM;
    case LT:
    case GE: return s ? HCMP : HUCM;
  }
  return s ? HRCM : HURC;
}
/* 8 bits: a o (constant, variable, or x) */
void byteop(u8 o, u8 h, u8 r) {
  u8 n;
  if (vk == CST && o >= SHL && o <= SHR && h != HSHR && cv < 5) {
    n = (u8)cv;
    while (n--) e(o == SHL ? " asl" : " lsr");
    return;
  }
  if (h > HURC) {
    if (r == 0) e(" ldx %o");
    math(1, h);
    e("");
    return;
  }
  if (h == HURC) {
    if (r) e(" sta rl\n cpx rl");
    else e(" ldx %o\n sta rl\n cpx rl");
    return;
  }
  if (r) { e(" stx rt"); vk = REG; }
  switch (h) {
    case HADD: e(" clc\n adc %o"); break;
    case HSUB: e(" sec\n sbc %o"); break;
    case HAND: e(" and %o"); break;
    case HORA: e(" ora %o"); break;
    case HXOR: e(" eor %o"); break;
    default: e(" cmp %o");
  }
}
/* left operand (kind k, type t, constant lcv) o right operand
   (current). the left is in the registers with pend set, on the
   stack, or a constant */
void apply(u8 o, u8 k, u8 t) {
  u8 c;                                 /* type of the operation */
  u8 z;                                 /* and its size */
  u8 f;                                 /* the branch, if a comparison */
  u8 h;
  u8 m;
  u8 r;                                 /* right one is in its place */
  u8 pt;                                /* a pointer comes out */
  u8 nt;
  u8 sh;
  u16 d;
  m = mulm;
  mulm = 0;
  if (k == CST && vk == CST) { fold(o); return; }
  /* a constant on the left changes sides if it can */
  if (k == CST && o != SUB && (o > SHR || o == ADD || o == MUL)) {
    if (o >= LT && o <= GE) o ^= 1;
    load();
    pend = pcode(vt);
    lnote = note;
    note = 0;
    c = vt;
    vt = t;
    t = c;
    vk = CST;
    k = ACC;
    swapv();
  }
  pt = 0;
  d = 0;
  if (t >= PTR || vt >= PTR) {
    d = ptrs(o, t);
    if (o < LT && d == 0) pt = t;
    t = U16;
    if (vk == CST) vt = LIT;
    else if (vt != U8) vt = U16;
  }
  /* minus a power of 2, or ~, as a mask */
  if (o >= AND && vk == CST && vt == LIT && cneg && (t & 1)) { if (cfits(t + 1)) trunc(t); }
  sh = o == SHL || o == SHR;
  if (sh) {
    if (k == CST && t == LIT) { swapv(); t = lit(LIT); swapv(); }
    c = t;
    if (sizeoft(vt) > 2 && vk != CST) conv(U8);
  }
  else c = join(k, t);
  z = (u8)sizeoft(c);
  h = routine(o, (c & 1) == 0, m, z);
  f = NOF;
  switch (o) {
    case EQ: f = 0; break;
    case NE: f = 1; break;
    case LT:
    case GT: f = 3; break;
    case LE:
    case GE: f = 2; break;
  }
  /* what is known of the result */
  nt = 0;
  if (vk == CST && cneg == 0 && cv != 0) {
    if (o == AND) nt = lit(U8);
    if (o == MOD && (c & 1)) { cv--; nt = lit(U8); cv++; }
    if (o == SHR && (c & 1) && z != 1) {
      nt = z * 8 <= cv ? 0 : (u8)(z * 8) - (u8)cv;
      if (nt <= 8) nt = U8;
      else if (nt <= 16) nt = U16;
      else if (nt <= 32) nt = U16 + 2;
      else nt = 0;
    }
  }
  /* a sum may have lost its top bit, and what is made from it too */
  if ((o >= ADD && o <= SHL || o < AND && (note == SUM || k == ACC && lnote == SUM)) && z != 8 && pt == 0 && d == 0) nt = SUM;
  r = 0;
  if (k == CST) {
    /* number - value, and so on */
    if (sh == 0 && (vk == MEM || vk == ADR) && vt == c) {
      swapv();
      loadc(z);
      swapv();
      pend = pcode(c);
      t = c;
    }
    else {
      if (sh == 0) conv(c);
      else conv(z == 2 ? U16 : U8);
      load();
      if (z == 1) e(" tax");
      else if (z > 2) e(sh ? " sta rq+3" : " jsr wtob");
      swapv();
      if (z == 2) e(" jsr rswp\n .word %c");
      else loadc(z);
      if (sh && z > 2) e(" ldx rq+3");
      r = 1;
    }
  }
  if (r) ;
  else if (sh && z > 2) {
    if (vk == CST) { pend = 0; e1(" ldx #%n", (u8)cv); }
    else {
      conv(U8);
      load();
      e(" sta rq+3");
      if (z == 4) e(" jsr wp4u\n ldx rq+3");
      else e(" jsr wp8\n ldx rq+3");
    }
    r = 1;
  }
  else {
    if (sh && vk == MEM && z == 1) vt = c;
    if (sh && vk == MEM && vt == S8) vt = U8;
    if (sh && vk == MEM && vt == S16) vt = U16;
    if (pend && (vk == CST || vk == ADR && z == 2 || vk == MEM && (vt == c || z == 2 && (vt == U8 || sizeoft(vt) == 2)))) {
      pend = 0;
      convacc(t, c);
      if (z > 2) {
        if (vk == CST) { e1(" jsr wcb%n", z); cwords(z); }
        else e1(" jsr wlb%n\n .word %m", z);
        r = 1;
      }
    }
    else {
      if (sh) conv(z == 2 ? U16 : U8);
      else conv(c);
      load();
      if (z == 1) { e(" jsr rp1"); r = 1; }
      else if (z == 2) {
        if (sizeoft(t) == 1) { e((t & 1) ? " jsr rp1u" : " jsr rp1s"); r = 1; }
      }
      else {
        os(" jsr wp"); on(sizeoft(t));
        if (sizeoft(t) != 8) oc((t & 1) || t >= PTR ? 'u' : 's');
        oc(CR);
        r = 1;
      }
    }
  }
  /* the operation */
  if (z == 1) {
    if (h == HURC && r == 0 && vk == CST && cv < 255) { cv++; h = HUCM; f ^= 1; }
    byteop(o, h, r);
  }
  else if (z == 2 && r == 0 && h == HAND && vk == CST && cv < 256) e(" and %o\n ldx #0");
  else {
    math(z, h);
    if (z > 2) e("");
    else if (r) e("t");
    else if (vk == CST) e("c\n .word %c");
    else if (vk == ADR) e("c\n .word %m");
    else if (vk == ACC) e("s");
    else if (vt == U8) e("b\n .word %m");
    else e("m\n .word %m");
  }
  vk = ACC;
  note = 0;
  if (f != NOF) { vk = FLG; vv = f; vt = U8; return; }
  if (d) {
    vt = U16;
    if (d > 1) { math(2, HUDV); e1("c\n .word %n", d); }
    return;
  }
  if (pt) { vt = pt; return; }
  vt = c;
  note = nt;
  if (h == HMLW || h == HSMW) vt = c + 2;
  c &= 1;
  if (o == ADD) cflag = c ? 1 : 3;
  else if (o == SUB) cflag = c ? 2 : 3;
  else if (h == HMUC) cflag = 1;
  else if (h == HMSC) cflag = 4;
}
/* store the value in a variable, or at the address on the stack.
   c and v stay as they are */
void store(u8 k, u8 t, u16 s, u16 v) {
  u8 z;
  u8 c;
  z = (u8)sizeoft(t);
  if (k == IDX) {
    vt = t;
    if (pend && (vk == CST || vk == MEM)) { pend = 0; e(" tay\n lda %o"); }
    else { load(); e(" jsr rp1\n tay\n txa"); }
    c = 0;
  }
  else {
    load();
    c = cflag;
  }
  vk = ACC;
  if (k == MEM || k == IDX) {
    vs = s;
    vv = v;
    if (k == IDX) e(" sta %m,y");
    else {
      if (z > 2) e1(" jsr wst%n\n .word %m", z);
      else if (z == 2) e(" sta %m\n stx %h");
      else e(" sta %m");
      vk = MEM;
    }
  }
  else if (z > 2) e1(" jsr wsi%n", z);
  else e(z == 1 ? " jsr rstb" : " jsr rstw");
  vt = t;
  note = 0;
  cflag = c;
}
/* x++ and x-- */
void postinc(u8 d) {
  u8 t;
  u8 u;
  u16 n;
  u8 z;
  writable();
  unidx();
  note = 0;
  t = vt;
  z = (u8)sizeoft(t);
  n = 1;
  if (t >= PTR) n = sizeoft(t - PTR);
  if (d == DEC) n = 0 - n;
  u = vctx && (tok == ';' || tok == ')');
  if (vk != MEM && vk != IND) error("not a variable");
  else if (z > 2) {
    if (vk == IND) settle();
    else e(" lda #<%m\n ldx #>%m");
    e1(" jsr wpp%n", z);
    putwd(n);
  }
  else if (vk == MEM) {
    if (u == 0) load();
    if (z == 1) e(d == INC ? " inc %m" : " dec %m");
    else if (n == 1) e(" inc %m\n bne *+5\n inc %h");
    else e1(" jsr rincm\n .word %m,%n", n);
  }
  else {
    settle();
    e1(z == 1 ? " jsr rpib\n .word %n" : " jsr rpiw\n .word %n", n);
  }
  vk = ACC;
  vt = t;
}
void writable() {
  if (vq & 1) error("it is const");
}
/* an lvalue is current: carry out  op= right side */
void assignto(u8 o) {
  u8 k;
  u8 t;
  u16 s;
  u16 v;
  u8 q;
  vctx = 0;
  q = vq;
  writable();
  if (o) unidx();
  k = vk;
  t = vt;
  s = vs;
  v = vv;
  if (k != MEM && k != IND && k != IDX) error("cannot assign to this");
  if (k == IND) { settle(); pend = 1; }
  if (k == IDX) pend = 2;
  if (o) {
    if (k == IND) { pend = 0; e(" jsr rdup"); }
    load();
    pend = pcode(t);
    assign();
    if (t < PTR && o != SHL && o != SHR) {
      if (vk == CST && vt == LIT && cneg && o >= AND) ;
      else check(t);
      if (vk == CST) vt = LIT;
    }
    mulm = 2;
    lnote = 0;
    apply(o, ACC, t);
  }
  else {
    assign();
    check(t);
    lost(q);
    conv(t);
  }
  store(k, t, s, v);
  vq = q;
}
/* ++x and --x, d is the token */
void preinc(u8 d) {
  u8 k;
  u8 t;
  u16 s;
  u16 v;
  writable();
  unidx();
  k = vk;
  t = vt;
  s = vs;
  if (k == MEM && t < PTR && (t < U16 || d == INC && t <= S16)) {
    if (t >= U16) e(" inc %m\n bne *+5\n inc %h");
    else e(d == INC ? " inc %m" : " dec %m");
    return;
  }
  if (k != MEM && k != IND) error("not a variable");
  if (k == IND) { settle(); e(" jsr rdup"); }
  v = vv;
  load();
  pend = pcode(t);
  plain(1);
  lnote = 0;
  apply(d == INC ? ADD : SUB, ACC, t);
  store(k, t, s, v);
}

/* ------------------------------------------------ expressions */
u8 istype() {
  return tok >= KVOID && tok <= KCONST;
}
u8 basetype() {
  u8 t;
  u16 s;
  isstat = bq = 0;
  while (tok == KSTATIC || tok == KEXTERN || tok == KCONST) {
    if (tok == KEXTERN) isext = FEXT;
    if (tok == KSTATIC) isstat = 1;
    if (tok == KCONST) bq = 1;
    next();
  }
  if (tok == KSTRUCT) {
    next();
    s = find(1);
    if (s == 0) {
      if (++nstruct == LIT) fatal("too many structs");
      s = add(CTAG, 0, nstruct, 1);
    }
    t = (u8)sval[s];
    next();
    if (tok == '{') structdef(t);
    return t;
  }
  t = S16;
  if (tok >= KVOID && tok <= KS64) t = tok - KVOID;
  else if (tok == KCHAR) t = U8;
  else if (tok == KUNS) {
    t = U16;
    next();
    if (tok == KCHAR) t = U8;
    else if (tok != KINT) return t;
  }
  else if (tok != KINT) error("type expected");
  next();
  return t;
}
u8 stars(u8 t) {
  tq = bq;
  while (1) {
    if (accept(KCONST)) tq |= 1;
    else if (accept(OPR + MUL)) { t += PTR; tq <<= 1; }
    else return t;
  }
}
/* the value goes to something that is const like q says */
void lost(u8 q) {
  if (vt >= PTR && (vq & (q ^ 0xfe)) > 1) error("const would be lost");
}
/* a member of the struct type t of the current value */
void member(u8 t) {
  u16 s;
  if (tok != ID || t <= S64 || t >= PTR) { error("member expected"); next(); return; }
  s = find(t);
  if (s == 0) { error("no such member"); next(); return; }
  next();
  note = 0;
  vv += sval[s];
  vt = stype[s];
  vq = vq & 1 | sflag[s] >> 5;
  arr = sdim[s];
  if (arr) {
    vt += PTR;
    vq <<= 1;
    if (vk == MEM) vk = ADR;
    else { settle(); vk = ACC; }
  }
}
void call(u16 f) {
  u8 n;
  u8 t;
  u16 s;
  u8 d;
  s = vs;
  n = 0;
  t = 0;
  d = (u8)sval[f];
  if (tok != ')') {
    do {
      vctx = 0;
      assign();
      t = U8;
      if (n < sdim[f]) t = ptype[fpar[d] + n];
      check(t);
      conv(t);
      load();
      n++;
      if (sizeoft(t) > 2) pend = pcode(t);
      else if (tok == ',') pend = 1;
    } while (accept(','));
  }
  need(')');
  if (n != sdim[f]) error("wrong number of arguments");
  vs = s;
  vv = 0;
  e(" jsr %m");
  if (mute == 0) {
    /* remember who calls whom, once */
    s = fedge;
    ecall[nedge] = curfn;
    edest[nedge] = d;
    while (edest[s] != d) s++;
    if (s == nedge) nedge++;
    if (nedge == MAXEDGE) fatal("too many calls");
  }
  vk = ACC;
  vt = stype[f];
  note = 0;
  arr = 0;
}
void index() {
  u8 k;
  u8 t;
  u16 s;
  u16 v;
  u16 z;
  u8 q;
  k = vk;
  t = vt;
  s = vs;
  v = vv;
  q = vq >> 1;
  if (t < PTR) error("not an array");
  t -= PTR;
  z = sizeoft(t);
  if (k != ADR) { load(); pend = 1; }
  expr();
  need(']');
  if (vk == CST) {
    vv = (u16)((u16)cv * z);
    if (k == ADR) { vv += v; vs = s; vk = MEM; }
    else { pend = 0; vk = IND; }
  }
  else if (k == ADR) {
    if (note == SUM && sizeoft(vt) == 1) sumerr();
    if (z == 1 && vt == U8) {
      load();
      vk = IDX;
    }
    else {
      if (sizeoft(vt) > 2) badtypes(vt, U16, "needs a cast");
      conv(U16);
      if (z != 2) scale(z);
      load();
      vk = IND;
    }
    vs = s;
    vv = v;
    if (vk == IND) { e(z == 2 ? " jsr rplu2\n .word %m" : " jsr rplus\n .word %m"); vv = 0; }
  }
  else {
    lnote = 0;
    apply(ADD, ACC, t + PTR);
    vk = IND;
    vv = 0;
  }
  vt = t;
  vq = q;
  note = 0;
  arr = 0;
}
/* the value is the number v */
void plain(u8 v) {
  vk = CST;
  vt = LIT;
  cv = v;
  cneg = 0;
}
void primary() {
  u16 s;
  note = 0;
  arr = vq = 0;
  if (tok == NUM) {
    vk = CST;
    vt = LIT;
    cv = tnum;
    cneg = tneg;
    next();
    return;
  }
  if (tok == STR) {
    e(" jsr rstr");
    arr = textout();
    next();
    vk = ACC;
    vt = U8 + PTR;
    return;
  }
  if (tok == KCARRY || tok == KOVER) {
    vk = FLG;
    vv = 2;
    vt = U8;
    if (tok == KCARRY) {
      if (cflag == 0 || cflag > 2) error("no carry here");
      if (cflag == 2) vv = 3;
    }
    else {
      if (cflag < 3) error("no overflow here");
      if (cflag == 3) vv = 4;
    }
    next();
    return;
  }
  if (tok != ID || defining == 2) {
    /* in #if a name nobody knows is 0 */
    if (tok != ID) error("expression expected");
    plain(0);
    if (streq(name, "defined")) {
      next();
      if (tok == '(') { next(); cv = find(0) != 0; next(); }
      else cv = find(0) != 0;
    }
    next();
    return;
  }
  s = find(0);
  if (s == 0) {
    error("not declared");
    s = add(CGLO, S16, 0, 0);
  }
  next();
  vs = s;
  vv = 0;
  vt = stype[s];
  vk = MEM;
  if ((sflag[s] & FCLASS) == CFUN) {
    if (accept('(')) { call(s); vq = sflag[s] >> 5; }
    else { vk = ADR; vt = PTR; }
  }
  else {
    vq = sflag[s] >> 5;
    if (sdim[s]) { vk = ADR; vt += PTR; vq <<= 1; arr = sdim[s]; }
  }
}
void postops() {
  while (1) {
    if (accept('[')) { vctx = 0; index(); }
    else if (accept('.')) member(vt);
    else if (accept(ARROW)) {
      if (vk == ADR) vk = MEM;
      else { load(); vk = IND; vv = 0; }
      if (vt < PTR) error("not a pointer");
      vt -= PTR;
      vq >>= 1;
      member(vt);
    }
    else if (accept(INC)) postinc(INC);
    else if (accept(DEC)) postinc(DEC);
    else return;
  }
}
/* - and ~ */
void negate(u8 t) {
  u8 z;
  if (vk == CST) {
    if (t == '~') { cv = ~cv; cneg ^= 1; }
    else { z = vt; lcv = 0; lneg = 0; fold(SUB); vt = z; }
    if (vt != LIT) trunc(vt);
    return;
  }
  if (vt == 0 || vt > S64) badtypes(vt, S16, "do not mix");
  else if (t != '~' && (vt & 1)) error("cast to a signed type first");
  load();
  z = (u8)sizeoft(vt);
  if (z == 1) e(t == '~' ? " eor #255" : " eor #255\n clc\n adc #1");
  else { math(z, t == '~' ? HNOT : HNEG); e(""); }
  if (note != SUM) note = 0;
}
/* after the word sizeof: a type in brackets, or any value. that is read as
   always, but nothing is written or called */
u16 sizeofst() {
  u8 p;
  u8 f;
  u8 m;
  u16 n;
  p = pend;
  f = cflag;
  m = mute;
  pend = 0;
  mute = 1;
  vctx = 0;
  if (accept('(')) {
    if (istype()) {
      n = sizeoft(stars(basetype()));
      need(')');
      pend = p;
      mute = m;
      return n;
    }
    expr();
    need(')');
    postops();
  }
  else unary();
  if (vt == LIT) vt = lit(LIT);
  n = arr ? (u16)(sizeoft(vt - PTR) * arr) : sizeoft(vt);
  pend = p;
  cflag = f;
  mute = m;
  return n;
}
void unary() {
  u8 t;
  u8 q;
  u16 l;
  t = tok;
  if (t == '!') {
    vctx = 0;
    next();
    unary();
    truth();
    if (vk == CST) { plain(vv == 0); return; }
    if (vk == FLG) vv ^= 1;
    else { l = newlab(); jump(l); place(vv); vv = l; }
    vt = U8;
    note = 0;
  }
  else if (t == OPR + SUB || t == '~') {
    vctx = 0;
    next();
    unary();
    negate(t);
  }
  else if (t == OPR + MUL) {
    vctx = 0;
    next();
    unary();
    if (vt < PTR) error("not a pointer");
    if (vk == ADR) vk = MEM;
    else { load(); vk = IND; vv = 0; }
    vt -= PTR;
    vq >>= 1;
    note = 0;
  }
  else if (t == OPR + AND) {
    vctx = 0;
    next();
    unary();
    if (vk == ADR) { arr = 0; return; }
    vq <<= 1;
    unidx();
    if (vk == MEM) vk = ADR;
    else if (vk == IND) { settle(); vk = ACC; }
    else error("no address");
    vt += PTR;
  }
  else if (t == INC || t == DEC) {
    next();
    unary();
    preinc(t);
  }
  else if (t == KSIZEOF) {
    next();
    l = sizeofst();
    plain(0);
    cv = l;
    note = 0;
  }
  else if (t == '(') {
    /* a cast? */
    next();
    if (istype()) {
      t = stars(basetype());
      q = tq;
      need(')');
      want = 0;
      if (tok == '(') want = (u8)sizeoft(t);
      unary();
      if (t > S64 && t < PTR) error("not to a struct");
      conv(t);
      vq = q;
    }
    else {
      vctx = 0;
      expr();
      need(')');
      postops();
      return;
    }
  }
  else { primary(); postops(); return; }
  arr = 0;
}
void binary(u8 p) {
  u8 o;
  u8 k;
  u8 t;
  u8 w;
  u8 n;
  u8 g;
  u8 q;
  u8 m;
  u64 v;
  u16 l;
  w = want;
  want = 0;
  unary();
  while (tok > OPR && tok <= OPR + LOR) {
    o = tok - OPR;
    if (prec[o] < p) return;
    vctx = 0;
    next();
    if (vk == CST && defining == 2 && o >= LAND) {
      n = cv != 0;
      binary(prec[o] + 1);
      m = cv != 0;
      plain(o == LAND ? n & m : n | m);
    }
    else if (o == LAND) {
      l = ifalse();
      binary(3);
      falseto(l);
      vk = LOG;
      vv = l;
      vt = U8;
      note = 0;
    }
    else if (o == LOR) {
      l = newlab();
      iftrue(l);
      binary(2);
      vv = ifalse();
      place(l);
      vk = LOG;
      vt = U8;
      note = 0;
    }
    else {
      /* left operand to the registers, to be pushed if the right
         one needs them */
      if (vk != CST) { load(); pend = pcode(vt); }
      k = vk;
      t = vt;
      v = cv;
      n = cneg;
      g = note;
      q = vq;
      binary(prec[o] + 1);
      lcv = v;
      lneg = n;
      lnote = g;
      /* only the low part of (type)(a * b) */
      if (o == MUL && w != 0 && tok == ')') {
        l = 1;
        if (t <= S64) l = sizeoft(t);
        if (vk != CST && sizeoft(vt) > l) l = sizeoft(vt);
        if (w <= l) mulm = 1;
      }
      apply(o, k, t);
      vq = q;
    }
    arr = 0;
  }
}
/* the types of both sides of a ? : . t, and constant lcv if it had one */
u8 both(u8 k, u8 t) {
  u8 s;
  if (k == CST && vk == CST) {
    /* with a cast they keep their type */
    if (t != LIT) { if (vt == t || vt == LIT && cfits(t)) return t; }
    else if (vt != LIT) {
      swapv();
      k = cfits(vt);
      swapv();
      if (k) return vt;
    }
    s = (cneg || lneg) ? S8 : U8;
    while (s < U64) {
      if (cfits(s)) {
        swapv();
        k = cfits(s);
        swapv();
        if (k) break;
      }
      s += 2;
    }
    return s;
  }
  if (t >= PTR) { check(t); return t; }
  if (vt >= PTR) {
    if (k != CST || lcv != 0) badtypes(t, vt, "do not mix");
    return vt;
  }
  return join(k, t);
}
void assign() {
  u16 l;
  u16 m;
  u16 q;
  u8 t;
  u8 k;
  u8 n;
  u8 g;
  u8 c;
  u64 v;
  binary(1);
  if (tok == ASG) {
    t = tokv;
    next();
    assignto(t);
    arr = 0;
  }
  else if (tok == '?') {
    vctx = 0;
    next();
    l = ifalse();
    m = newlab();
    assign();
    k = vk;
    t = vt;
    v = cv;
    n = cneg;
    g = note;
    c = vq;
    load();
    jump(m);
    place(l);
    need(':');
    assign();
    lcv = v;
    lneg = n;
    lnote = g;
    n = both(k, t);
    vq |= c;
    g = 0;
    if (k == CST) {
      swapv();
      if (t == LIT) t = lit(LIT);       /* as it was loaded */
      if (vk == CST && vt == LIT && n < U64 && (n & 1) && cfits(n + 1)) g = n + 1;
      swapv();
      if (g != 0) { if (cfits(g) == 0) g = 0; }
    }
    if (note == SUM || lnote == SUM) g = SUM;
    conv(n);
    load();
    if (sizeoft(n) > sizeoft(t)) {
      q = newlab();
      jump(q);
      place(m);
      convacc(t, n);
      place(q);
    }
    else place(m);
    note = g;                           /* two numbers fit in s.. too */
    arr = 0;
  }
}
void expr() {
  assign();
  while (accept(',')) { assign(); arr = 0; }
}
void constant() {
  binary(1);
  if (vk != CST) { error("constant expected"); plain(0); }
}
/* a constant for a size or an address */
u16 smallcon() {
  constant();
  check(U16);
  return (u16)cv;
}

/* ------------------------------------------------ declarations */
void structdef(u8 id) {
  u8 t;
  u8 b;
  u16 s;
  u16 z;
  u16 n;
  z = 0;
  next();
  while (tok != '}' && tok != 0) {
    b = basetype();
    do {
      t = stars(b);
      find(id);
      s = add(CMEM, t, z, id);
      next();
      n = sizeoft(t);
      if (accept('[')) { sdim[s] = smallcon(); n = (u16)(n * sdim[s]); need(']'); }
      z += n;
    } while (accept(','));
    need(';');
  }
  next();
  ssize[id] = z;
}
void fill(u16 n) {
  if (mute) return;
  if (secend) begin();
  item(OFILL); ow2(n);
  pc += n;
}
/* the values of an array of d, or as many as there are. returns how many */
u16 iarray(u8 t, u16 d) {
  u16 n;
  u8 i;
  n = 0;
  if (tok == STR && t == U8) {
    n = textout();
    next();
  }
  else {
    i = accept('{');
    while (1) {
      if (n) { if (accept(',') == 0) break; }
      if (tok == '}') break;
      ival(t);
      if (++n == d) break;
    }
    if (i) { accept(','); need('}'); }
  }
  if (d != NONE && n < d) fill((u16)((d - n) * sizeoft(t)));
  else if (n > d) error("too many values");
  return n;
}
/* one value of type t */
void ival(u8 t) {
  u16 s;
  u8 i;
  u8 done;
  if (t > S64 && t < PTR) {
    i = accept('{');
    done = 0;
    s = 1;
    while (s <= nsym) {
      if (sns[s] == t) {
        if (done == 1) { if (accept(',') == 0) done = 2; }
        if (tok == '}') done = 2;
        if (done == 2) fill(sdim[s] ? (u16)(sizeoft(stype[s]) * sdim[s]) : sizeoft(stype[s]));
        else {
          done = 1;
          if (sdim[s]) iarray(stype[s], sdim[s]);
          else ival(stype[s]);
        }
      }
      s++;
    }
    if (i) { accept(','); need('}'); }
    return;
  }
  if (tok == STR) {
    /* the text comes after all the values */
    if (t < PTR) error("not a pointer");
    save(sbuf);
    os(" .word "); olab(++label); oc(CR);
    next();
    return;
  }
  binary(1);
  if (vk == ADR) { check(t); e(" .word %m"); return; }
  if (vk != CST) error("constant expected");
  check(t);
  if (sizeoft(t) == 1) e1(" .byte %n", (u8)cv);
  else cwords((u8)sizeoft(t));
}
void initial(u16 s) {
  u16 p;
  u16 q;
  u16 l;
  u16 n;
  q = p = poolp;
  l = label;
  vs = s;
  oname(0); oc(CR);
  if (sdim[s]) {
    n = iarray(stype[s], sdim[s]);
    if (sdim[s] == NONE) sdim[s] = n;
  }
  else ival(stype[s]);
  while (p < poolp) {
    slen = 0;
    while (sbuf[slen] = pool[p++]) slen++;
    olab(++l); oc(CR);
    textout();
  }
  poolp = q;
  sflag[s] |= FDATA;
}
void local(u8 b) {
  u8 t;
  u8 st;
  u16 s;
  u16 n;
  u16 l;
  u8 q;
  st = isstat;
  q = bq;
  do {
    bq = q;
    t = stars(b);
    if (tok != ID) error("name expected");
    if (t == 0) error("void variable");
    find(0);
    s = add(CLOC, t, frame, 0);
    next();
    n = sizeoft(t);
    if (accept('[')) {
      sdim[s] = NONE;
      if (tok != ']') { sdim[s] = smallcon(); n = (u16)(n * sdim[s]); }
      need(']');
    }
    if (st) {
      /* it lives in the code, and is set once */
      sflag[s] ^= CLOC ^ CSTA;
      l = newlab();
      sval[s] = newlab();
      jump(l);
      if (tok == ASG) { next(); initial(s); }
      else { vs = s; oname(0); oc(CR); fill(n); }
      place(l);
    }
    else {
      if (sdim[s] == NONE) error("size missing");
      frame += n;
      if (frame > maxframe) maxframe = frame;
      if (tok == ASG) {
        if (sdim[s]) error("only static arrays can have values:");
        next();
        vctx = 0;
        assign();
        check(t);
        lost(sflag[s] >> 5);
        conv(t);
        store(MEM, t, s, 0);
      }
    }
  } while (accept(','));
  need(';');
}

/* ------------------------------------------------ statements */
void test() {
  need('(');
  vctx = 0;
  expr();
  need(')');
}
void statement() {
  u16 a;
  u16 b;
  u16 c;
  u16 d;
  switch (tok) {
    case '{':
      a = nsym;
      b = frame;
      next();
      while (tok != '}' && tok != 0) statement();
      forget(a);
      frame = b;
      next();
      return;
    case ';':
      next();
      return;
    case KASM:
      rawasm();
      next();
      return;
    case KIF:
      next();
      test();
      a = ifalse();
      statement();
      if (accept(KELSE)) {
        b = newlab();
        jump(b);
        place(a);
        statement();
        place(b);
      }
      else place(a);
      return;
    case KWHILE:
      c = brk;
      d = cont;
      next();
      cont = newlab();
      place(cont);
      test();
      brk = ifalse();
      statement();
      jump(cont);
      place(brk);
      brk = c;
      cont = d;
      return;
    case KDO:
      c = brk;
      d = cont;
      next();
      a = newlab();
      cont = newlab();
      b = newlab();
      brk = b;
      place(a);
      statement();
      place(cont);
      need(KWHILE);
      test();
      need(';');
      iftrue(a);
      place(b);
      brk = c;
      cont = d;
      return;
    case KFOR:
      c = brk;
      d = cont;
      next();
      need('(');
      vctx = 1;
      if (tok != ';') expr();
      need(';');
      a = newlab();
      place(a);
      plain(1);
      vctx = 0;
      if (tok != ';') expr();
      brk = ifalse();
      need(';');
      b = newlab();
      cont = newlab();
      jump(b);
      place(cont);
      vctx = 1;
      if (tok != ')') expr();
      need(')');
      jump(a);
      place(b);
      statement();
      jump(cont);
      place(brk);
      brk = c;
      cont = d;
      return;
    case KSWITCH:
      switchst();
      return;
    case KCASE:
      next();
      constant();
      if (cfits(swt) == 0) error("number does not fit");
      need(':');
      cval[ncase] = (u16)cv;
      clab[ncase] = newlab();
      place(label);
      if (++ncase == MAXCASE) { error("too many cases"); ncase = 0; }
      return;
    case KDEFAULT:
      next();
      need(':');
      deflab = newlab();
      place(deflab);
      return;
    case KBREAK:
      next();
      if (brk == 0) error("nothing to leave");
      jump(brk);
      break;
    case KCONT:
      next();
      jump(cont);
      break;
    case KRETURN:
      next();
      if (tok != ';') {
        vctx = 0;
        expr();
        if (rtype == 0) error("a void function");
        else { check(rtype); lost(rq); conv(rtype); load(); }
      }
      os(" jmp "); ofn(2, curfn); oc(CR);
      break;
    default:
      if (istype()) { local(basetype()); return; }
      vctx = 1;
      expr();
      if (vk == LOG) place(vv);
      pend = 0;
  }
  need(';');
}
void switchst() {
  u16 a;
  u16 b;
  u16 c;
  u8 d;
  u8 t;
  next();
  test();
  load();
  t = swt;
  swt = vt;
  if (sizeoft(vt) > 2) badtypes(vt, S16, "needs a cast");
  convacc(vt, (vt & 1) ? U16 : S16);
  a = newlab();
  b = brk;
  c = deflab;
  d = ncase;
  brk = newlab();
  deflab = brk;
  jump(a);
  statement();
  jump(brk);
  place(a);
  /* the runtime looks the value up in this table */
  e1(" jsr rsw\n .byte %n", (u8)(ncase - d));
  while (ncase > d) {
    ncase--;
    putwd(cval[ncase]);
    os(" .word "); olab(clab[ncase]); oc(CR);
  }
  os(" .word "); olab(deflab); oc(CR);
  place(brk);
  brk = b;
  deflab = c;
  swt = t;
}
void function(u16 s) {
  u8 n;
  u8 t;
  u8 f;
  u8 new;
  u16 k;
  u16 z;
  n = 0;
  t = 0;
  frame = 0;
  k = nsym;
  f = (u8)sval[s];
  new = sdim[s] == NONE;
  if (new) fpar[f] = npar;
  while (tok != ')') {
    if (tok == KVOID && line[lp] == ')') { next(); break; }
    t = stars(basetype());
    if (tok == ID) { find(0); add(CLOC, t, frame, 0); next(); }
    if (accept('[')) { need(']'); t += PTR; stype[nsym] = t; sflag[nsym] = (u8)(tq << 6) | CLOC; }
    z = sizeoft(t);
    if (z == 1) z = 2;
    frame += z;
    if (new) {
      ptype[npar++] = t;
      if (npar == MAXPAR) fatal("too many arguments");
    }
    else if (n < sdim[s]) { if (ptype[fpar[f] + n] != t) error("arguments differ from before"); }
    n++;
    if (accept(',') == 0) break;
  }
  need(')');
  if (new == 0 && sdim[s] != n) error("arguments differ from before");
  sdim[s] = n;
  if (tok == ASG) {
    /* a routine at a fixed address */
    next();
    z = smallcon();
    vs = s;
    oname(0);
    os(" = "); on(z); oc(CR);
    sflag[s] |= FDEF;
  }
  if (tok != '{') { forget(k); need(';'); return; }
  if (sflag[s] & FDEF) error("defined twice");
  sflag[s] |= FDEF;
  if (islib) {
    /* it is left out if nobody calls it */
    secend = 1;
  }
  curfn = f;
  rtype = stype[s];
  rq = sflag[s] >> 5;
  maxframe = frame;
  fedge = nedge;
  brk = cont = 0;
  oc('z'); os(pool + sname[s]); oc(CR);
  os(" jsr "); ofn(1, curfn); oc(CR);
  z = sizeoft(t);
  vs = nsym;
  vv = 0;
  if (n != 0 && streq(pool + sname[s], "main")) {
    /* what was typed after RUN:REM. see mainargs.s */
    if (n != 2) error("main has 2 arguments, or none:");
    item(OLIB); otext("mainargs.o");
    os(" jsr rmain\n .word "); ofn(0, curfn); oc(CR);
  }
  else if (n == 1 && z < 3) e(z == 1 ? " sta %m" : " sta %m\n stx %h");
  else if (n) {
    e1(z > 2 ? " jsr rargw\n .byte %n" : " jsr rargs\n .byte %n", frame);
    os(" .word "); ofn(0, curfn); oc(CR);
  }
  next();
  while (tok != '}' && tok != 0) statement();
  os(" jmp "); ofn(2, curfn); oc(CR);
  forget(k);
  fsize[curfn] = maxframe;
  if (islib) {
    if (maxframe) { ofn(0, curfn); oc(CR); fill(maxframe); }
    secend = 1;
  }
  /* only now, as there may be directives before the next word */
  next();
}
void external() {
  u8 b;
  u8 t;
  u8 q;
  u16 s;
  isext = 0;
  if (tok == KENUM) { enumdef(); return; }
  if (tok == KASM) { rawasm(); next(); return; }
  b = basetype();
  q = bq;
  if (accept(';')) return;
  do {
    bq = q;
    t = stars(b);
    if (tok != ID) { error("name expected"); next(); return; }
    s = find(0);
    if (s == 0) { s = add(CGLO, t, 0, 0); sflag[s] |= isext; }
    else {
      if (stype[s] != t) badtypes(stype[s], t, "not the same as before");
      if ((sflag[s] & FCLASS) == CGLO) {
        if (sflag[s] & FEXT) { if (isext == 0) sflag[s] ^= FEXT; }
        else if (isext == 0) error("defined twice");
      }
    }
    next();
    if (accept('(')) {
      if ((sflag[s] & FCLASS) != CFUN) {
        sflag[s] = sflag[s] & 0xe0 | CFUN;
        sval[s] = nfn;
        fsym[nfn] = s;
        sdim[s] = NONE;
        if (++nfn == MAXFN) fatal("too many functions");
      }
      function(s);
      return;
    }
    if (t == 0) error("void variable");
    if (accept('[')) {
      sdim[s] = NONE;
      if (tok != ']') sdim[s] = smallcon();
      need(']');
    }
    if (tok == ASG) { next(); initial(s); }
  } while (accept(','));
  need(';');
}
void enumdef() {
  u16 s;
  next();
  need('{');
  cv = 0;
  cneg = 0;
  while (tok == ID) {
    find(0);
    s = add(CCON, LIT, 0, 0);
    next();
    if (tok == ASG) { next(); constant(); }
    setcon(s);
    cv++;
    if (cv == 0) cneg = 0;
    accept(',');
  }
  need('}');
  need(';');
}

/* ------------------------------------------------ the end */
/* a function needs its variables saved if it can be entered again
   before it is done. take away what cannot be part of a circle. sbuf has a
   mark for each function, there is no text any more */
void circles() {
  u8 i;
  u16 j;
  u8 n;
  u8 f;
  i = 0;
  while (i < nfn) sbuf[i++] = 1;
  do {
    i = 0;
    while (i < nfn) { sbuf[i] &= 1; i++; }
    j = 0;
    while (j < nedge) {
      f = ecall[j];
      n = edest[j++];
      if (sbuf[f] & 1 && sbuf[n] & 1) {
        sbuf[f] |= 2;
        sbuf[n] |= 4;
      }
    }
    n = 0;
    i = 0;
    while (i < nfn) {
      f = sbuf[i];
      if (f & 1 && f != 7) { sbuf[i] = 0; n = 1; }
      i++;
    }
  } while (n);
}
/* what function i begins and ends with. t: 1, 2 */
void hook(u8 *s, u8 t, u8 i) {
  if (sbuf[i] == 0 || fsize[i] == 0) {
    strcp(aw, "rrts");
    hidx = nlook();
    item(OSAME); ow2((u16)(i * 3) + t); ow(hidx);
    return;
  }
  ofn(t, i); oc(CR);
  os(" jsr "); os(s);
  os("\n .word "); ofn(0, i); oc(CR);
  putb((u8)fsize[i]);
  if (fsize[i] > 255) { tok = 0; print(pool + sname[fsym[i]]); error(" is recursive, and has over 255 bytes of variables"); }
}
/* the variables. high: the large arrays that fit in high memory, or
   if it is 0 all that are left */
void globals(u8 high) {
  u16 s;
  u16 n;
  u16 room;
  room = HIGHEND - HIGH;
  s = 1;
  while (s <= nsym) {
    if ((sflag[s] & FCLASS) == CGLO && (sflag[s] & (FEXT | FDATA)) == 0) {
      n = sizeoft(stype[s]);
      if (sdim[s]) n = (u16)(n * sdim[s]);
      if (high == 0 || sdim[s] != 0 && n > 255 && n <= room) {
        vs = s;
        oname(0);
        oc(CR);
        if (islib) fill(n);
        else ds(n);
        room -= n;
        sflag[s] |= FDATA;              /* it has its place */
      }
    }
    s++;
  }
}
void ds(u16 n) {
  item(ODS); ow2(n);
}
void finish() {
  u8 i;
  u16 s;
  circles();
  i = 0;
  while (i < nfn) {
    s = fsym[i];
    if (sflag[s] & FDEF) {
      if (islib && sbuf[i] != 0 && fsize[i] != 0) {
        aw[0] = 'z';
        strcp(aw + 1, pool + sname[s]);
        hidx = nlook();
        item(OWITH); ow(hidx);
        secend = 0;
      }
      hook("rsave", 1, i);
      hook("rrest", 2, i);
    }
    i++;
  }
  if (islib) { secend = 1; globals(0); return; }
  if (allram) { item(OHIGH); globals(1); }
  item(OVARS);
  i = 0;
  while (i < nfn) {
    if (fsize[i]) { ofn(0, i); oc(CR); ds(fsize[i]); }
    i++;
  }
  globals(0);
}
/* file.c to file.o, or file.r for #allram */
void objname(u8 *s) {
  u8 i;
  i = 0;
  while (s[i] && s[i] != '.' && i < 14) { oname1[i] = s[i]; i++; }
  oname1[i++] = '.';
  oname1[i++] = allram ? 'r' : 'o';
  oname1[i] = 0;
}
void init() {
  u8 i;
  u8 *k;
  u8 n;
  i = 0;
  while (i < 64) hash[i++] = 0;
  nsym = poolp = label = npar = nedge = lineno = pc = ntextp = ovl = 0;
  nfn = ncase = depth = skipping = errors = islib = op = cn = isopen = adepth = askip = nnam = nlo = lotp = an = 0;
  while (i) { i--; nhash[i & 31] = 0; }
  mute = secend = inmac = isopen = 0;
  /* what is in the zero page has shorter instructions. no output: nsym is 0 */
  os("arg = $57\nrt = $fb\nrp = $fd\nrl = $22\nrr = $24\nrq = $69\nsptr = $6d\n");
  os("wa = $45\nwb = $57\nwr = $5f\nr6510 = 1\nstatus = $90\nfa = $ba\npntr = $d3\ntblx = $d6\nrvs = $c7\ntime = $a0\n");
  k = "void u8 s8 u16 s16 u32 s32 u64 s64 char int unsigned struct static extern const if else while do for return break continue switch case default sizeof enum carry overflow ";
  i = KW;
  while (*k) {
    n = 0;
    while (*k != ' ') name[n++] = *k++;
    k++;
    name[n] = 0;
    find(0);
    add(CKEY, 0, i++, 0);
  }
  nstruct = S64;
}
/* load link in place of this program, and start it. the names are at $33c. all
   of the ram is visible here, so the last part runs from $0360 */
void chain() {
#ifndef HOST
  strcp((u8 *)0x33d, oname1);
  strcp((u8 *)0x34e, prog);
  *(u8 *)0x33c = 0xcc;
#asm
 ldx #0
@1 lda chcode,x
 sta $0360,x
 inx
 cpx #48
 bne @1
 ldy rport
 ldx rsp
 jmp $0360
chcode sty $01
 txs
 jsr $ffe7
 lda #4
 ldx #$8c
 ldy #$03
 jsr $ffbd
 lda #1
 ldx $ba
 ldy #1
 jsr $ffba
 lda #0
 jsr $ffd5
 bcs @2
 jmp $080d
@2 tax
 jmp $a437
 .fill 6
 .text "link"
#endasm
#endif
}
int main() {
  u8 i;
  u8 c;
  print("prd labs cc\nsource: ");
  gets(files, 16);
  i = 0;
  while (files[i]) i++;
  sfile = 0;
  if (i > 2) {
    c = files[--i];
    if (files[--i] == '.' && (c == 's' || c == 'i')) sfile = c == 's' ? 1 : 2;
  }
  if (sfile == 0) {
    print("program: ");
    gets(prog, 16);
    if (prog[0] == 0) {
      objname(files);
      strcp(prog, oname1);
      while (prog[i] != '.') i--;
      prog[i] = 0;
    }
    if (streq(prog, files)) { print("that is the source\n"); return 1; }
  }
  while (1) {
    init();
    objname(files);
    openin();
    if (allram) { item(OFLAGS); ow(1); }
    secend = 1;
    if (sfile) { while (rdline()) rawline(); }
    else {
      tok = 0;
      next();
      while (tok) external();
      finish();
    }
    item(0);
    flushout();
    dclose(2);
    dclose(3);
    /* did all of it fit? */
    if (dstatus((u8 *)0) > 19) { print("disk error\n"); return 1; }
    print(oname1);
    print(": ");
    putdec(pc);
    print(" bytes, ");
    putdec(errors);
    print(" errors\n");
    if (errors) return 1;
    if (sfile == 0 && islib == 0) break;
    /* a library: once more for programs with #allram, if that makes a
       difference */
    if (allram || usesram == 0) return 0;
    allram = 1;
  }
  chain();
  return 0;
}

