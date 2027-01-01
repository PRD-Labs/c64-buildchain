/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* prd labs link - makes a program of object files. cc starts it by itself.
   it reads all the files twice: first to find out what there is, who needs
   whom and where everything goes, then to write the program             */
#ifndef HOST
#allram
#include "screen.h"
#include "disk.h"
#endif

#define CR 13
#define MAXSEC 600
#define MAXSYM 1000
#define MAXREF 1800
#define MAXLOC 4000
#define MAXFUN 2000
#define POOL 9000
#define MAXFILE 40

/* what is in an object file: see cc.c */
#define KWORD 0
#define KLOW 1
#define KHIGH 2
#define KREL 3
#define ODEF 95
#define ODEFN 99
#define ONAME 100
#define ORESET 101
#define OSECT 102
#define OWITH 103
#define ODS 104
#define OFILL 105
#define OHIGH 106
#define OVARS 107
#define OSAME 108
#define OSAMEN 109
#define OABS 110
#define OLIB 111
#define OFLAGS 112
#define OERROR 113
#define OMINUS 114

/* where a symbol is: a section, or */
#define NOWHERE 0xffff
#define FIXED 0xfffe
#define SAME 0xfffd             /* as the symbol in its value */
#define END 0xffff

u8 pool[POOL];                  /* names */
u16 poolp;
u16 gname[MAXSYM];
u16 gnext[MAXSYM];
u16 gsec[MAXSYM];
u16 gval[MAXSYM];
u16 glast[MAXSYM];              /* the last section that referred to it */
u8 gneed[MAXSYM];
u16 nsym;
u16 hash[128];
u8 hidx;

u16 sbase[MAXSEC];              /* where it begins, or how long it is */
u16 srefs[MAXSEC];              /* list of what it needs */
u8 sin[MAXSEC];                 /* 1 = goes in, 2 = and what it needs too */
u16 nsec;
u16 rnext[MAXREF];
u16 rto[MAXREF];                /* symbol, or section + $8000 */
u16 nref;

u16 lval[MAXLOC];               /* labels: where in their section */
u16 nloc;
u16 fsec[MAXFUN];               /* what belongs to functions */
u16 fval[MAXFUN];
u16 nfun;

u8 fname[MAXFILE * 17];         /* the files, in the order of the program */
u16 ffirst[MAXFILE];            /* sections, */
u16 flast[MAXFILE];
u16 floc[MAXFILE];              /* labels, */
u16 ffun[MAXFILE];              /* functions */
u8 fin[MAXFILE];                /* it was read */
u8 nfile;

u8 ibuf[254];
u8 ip;
u8 in;
u8 obuf[254];
u8 op;
u8 prog[24];
u8 text[24];
u16 map[256];                   /* the names of this file by number */
u8 second;                      /* the second time */
u8 going;                       /* this section goes in */
u8 leave;                       /* and nothing after it */
u16 cur;                        /* the section */
u16 pc;                         /* where in it */
u16 minus;                      /* to subtract from the next value */
u8 file;
u8 allram;
u8 allmath;
u16 org;                        /* overlay, or 0 */
u8 export[17];
u8 oversym[17];
u16 code;                       /* the end of the program */
u16 high;
u16 top;
u16 highsec;
u16 varsec;
u16 errors;

#ifndef HOST
u8 tochar(u8 c) {
  return c;
}
#endif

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
void fatal(u8 *s) {
  print(s);
  putch(CR);
  quit(1);
}
void many() {
  fatal("too much for this linker");
}

/* ------------------------------------------------ files */
void flushout();
void more() {
  in = (u8)dread(2, ibuf, 254);
  ip = 0;
  if (in == 0) { print(fname + file * 17); fatal(" ends too early"); }
}
u8 rd() {
  if (ip == in) more();
  return ibuf[ip++];
}
u16 rd2() {
  u8 b;
  b = rd();
  return (u16)rd() << 8 | b;
}
/* over n bytes */
void skip(u8 n) {
  u8 k;
  k = in - ip;
  if (n > k) { n -= k; more(); }
  ip += n;
}
/* n bytes from one file to the other */
void copy(u8 n) {
  while (n) {
    if (ip == in) more();
    obuf[op] = ibuf[ip];
    ip++;
    if (++op == 254) flushout();
    n--;
  }
}
/* a name to text */
void rdtext() {
  u8 i;
  u8 c;
  i = 0;
  do {
    c = rd();
    if (i < 23) text[i++] = c;
  } while (c);
}
void flushout() {
  /* only the drive knows that it is full, and forgets it with the next file */
  if (op) { if (dwrite(3, obuf, op) != op || dstatus((u8 *)0) > 19) fatal("disk error"); }
  op = 0;
}
void wr(u8 c) {
  obuf[op++] = c;
  if (op == 254) flushout();
}
void wr2(u16 n) {
  wr((u8)n);
  wr((u8)(n >> 8));
}
void scratch(u8 *s) {
  text[0] = 's'; text[1] = '0'; text[2] = ':';
  strcp(text + 3, s);
  dcommand(text);
}

/* ------------------------------------------------ symbols */
/* the one with the name in text, or 0 */
u16 find() {
  u8 *p;
  u16 i;
  hidx = 0;
  p = text;
  while (*p) { hidx <<= 1; hidx += *p++; }
  hidx &= 127;
  i = hash[hidx];
  while (i) {
    if (streq(pool + gname[i], text)) return i;
    i = gnext[i];
  }
  return 0;
}
u16 look() {
  u16 i;
  u8 *p;
  i = find();
  if (i) return i;
  if (++nsym == MAXSYM || poolp > POOL - 25) many();
  gname[nsym] = poolp;
  gnext[nsym] = hash[hidx];
  hash[hidx] = nsym;
  gsec[nsym] = glast[nsym] = NOWHERE;
  gneed[nsym] = 0;
  p = text;
  while (pool[poolp++] = *p++) ;
  return nsym;
}
/* a symbol of ours */
void own(u8 *s, u16 v) {
  u8 i;
  u16 n;
  i = 0;
  while (s[i]) { text[i] = tochar(s[i]); i++; }
  text[i] = 0;
  n = look();
  gsec[n] = FIXED;
  gval[n] = v;
}
/* section s needs symbol n, or section n - $8000 */
void needs(u16 s, u16 n) {
  if (nref == MAXREF) many();
  rto[nref] = n;
  rnext[nref] = srefs[s];
  srefs[s] = nref++;
}
void newsec() {
  cur = nsec++;
  if (nsec == MAXSEC) many();
  sbase[cur] = 0;
  srefs[cur] = END;
  sin[cur] = 0;
  pc = 0;
}
/* the address of a symbol */
u16 where(u16 n) {
  while (gsec[n] == SAME) n = gval[n];
  if (gsec[n] == FIXED) return gval[n];
  if (gsec[n] == NOWHERE) return 0;
  return sbase[gsec[n]] + gval[n];
}

/* a value to fill in: c says what */
void value(u8 c) {
  u8 k;
  u16 n;
  u16 v;
  u16 s;
  k = c >> 3 & 3;
  v = 0;
  if ((c & 6) == 4) {
    n = map[rd()];
    if (c & 1) v = rd2();
    if (second == 0) {
      if (glast[n] != cur) { glast[n] = cur; needs(cur, n); }
    }
    else if (going) v += where(n);
  }
  else {
    n = rd2();
    if (c & 1) v = rd2();
    if (second && going) {
      if (c & 2) {
        n += ffun[file];
        s = fsec[n];
        if (s == SAME) v += where(fval[n]);
        else v += (u16)(sbase[s] + fval[n]);
      }
      else v += (u16)(sbase[cur] + lval[n + floc[file]]);
    }
  }
  if (second && going) {
    v -= minus;
    minus = 0;
    if (k == KREL) {
      v -= (u16)(sbase[cur] + pc) + 1;
      if (v > 127 && v < 0xff80) { print("a branch is too long in "); print(fname + file * 17); putch(CR); errors++; }
      wr((u8)v);
    }
    else {
      if (k != KHIGH) wr((u8)v);
      if (k != KLOW) wr((u8)(v >> 8));
    }
  }
  pc += k == KWORD ? 2 : 1;
}
/* it is here + v */
void define(u16 n, u16 s, u16 v) {
  if (second || gsec[n] != NOWHERE) return;
  gsec[n] = s;
  gval[n] = v;
}
void addfile(u8 *s) {
  u8 i;
  i = 0;
  while (i < nfile) { if (streq(fname + i * 17, s)) return; i++; }
  if (nfile == MAXFILE) many();
  strcp(fname + nfile * 17, s);
  fin[nfile++] = 0;
}
void flags() {
  u8 c;
  c = rd();
  if (c == 1) allram = 1;
  else if (c == 2) { rdtext(); text[16] = 0; strcp(export, text); }
  else if (c == 4) { org = rd2(); rdtext(); text[16] = 0; strcp(oversym, text); }
  else allmath |= rd();
}
/* open file f. with #allram there may be a .r in place of the .o */
void openin() {
  u8 *p;
  u8 *q;
  p = fname + file * 17;
  ip = in = 0;
  if (allram && file) {
    strcp(text, p);
    q = text;
    while (*q) q++;
    *(q - 1) = 'r';
    if (dopen(2, text, 0) == 0) return;
  }
  if (dopen(2, p, 0)) { print("no "); fatal(p); }
}
/* is this section and all after it in the file left out? */
u8 none(u16 s) {
  while (s < flast[file]) { if (sin[s++]) return 0; }
  return 1;
}
void section() {
  if (second == 0) { newsec(); return; }
  cur = nsec++;
  pc = 0;
  going = sin[cur];
  if (going == 0) leave = none(cur);
}
/* read the file, for the first or second time */
void readobj() {
  u8 c;
  u16 n;
  u16 m;
  u16 f;
  openin();
  if (second == 0) {
    ffirst[file] = nsec;
    floc[file] = nloc;
    ffun[file] = nfun;
    fin[file] = 1;
  }
  else nsec = ffirst[file];
  cur = NOWHERE;
  going = 0;
  pc = 0;
  leave = 0;
  while (c = rd()) {
    if (c < 64) {
      pc += c;
      if (second && going) copy(c);
      else skip(c);
    }
    else if (c < 96) value(c);
    else switch (c) {
      case ODEF + 1:
        n = rd2() + floc[file];
        if (n >= MAXLOC) many();
        lval[n] = pc;
        if (n >= nloc) nloc = n + 1;
        break;
      case ODEF + 2:
        n = rd2() + ffun[file];
        if (n >= MAXFUN) many();
        fsec[n] = cur;
        fval[n] = pc;
        if (n >= nfun) nfun = n + 1;
        break;
      case ODEF + 3: define(map[rd()], cur, pc); break;
      case ODEFN:
        n = map[rd()];
        m = rd2();
        define(n, cur, pc + m);
        break;
      case ONAME:
        c = rd();
        rdtext();
        map[c] = look();
        break;
      case ORESET: break;
      case OSECT: section(); break;
      case OWITH:
        n = map[rd()];
        section();
        if (second == 0) needs(gsec[n], cur | 0x8000);
        break;
      case ODS: pc += rd2(); break;
      case OFILL:
        n = rd2();
        pc += n;
        if (going && second) { while (n--) wr(0); }
        break;
      case OHIGH:
      case OVARS:
        if (second) { dclose(2); return; }
        newsec();
        if (c == OHIGH) highsec = cur;
        else varsec = cur;
        break;
      case OSAME:
        n = rd2() + ffun[file];
        m = map[rd()];
        if (n >= MAXFUN) many();
        fsec[n] = SAME;
        fval[n] = m;
        gneed[m] = 1;
        if (n >= nfun) nfun = n + 1;
        break;
      case OSAMEN:
        n = map[rd()];
        m = map[rd()];
        if (n != m) define(n, SAME, m);
        break;
      case OABS:
        rdtext();
        m = rd2();
        /* others may ask for those of the runtime later */
        n = file == 1 && org == 0 ? look() : find();
        if (n) define(n, FIXED, m);
        break;
      case OLIB:
        rdtext();
        text[16] = 0;
        if (second == 0) addfile(text);
        break;
      case OMINUS:
        n = map[rd()];
        if (second && going) minus = where(n);
        break;
      case OFLAGS: flags(); break;
      case OERROR:
        rdtext();
        if (going) { print(text); putch(CR); errors++; }
        break;
      default: print(fname + file * 17); fatal(" is no object file");
    }
    if (second == 0) { if (cur != NOWHERE) sbase[cur] = pc; }
    else if (leave) break;
  }
  dclose(2);
  if (second == 0) flast[file] = nsec;
}

/* ------------------------------------------------ who needs whom */
void want(u16 n) {
  while (1) {
    gneed[n] = 1;
    if (gsec[n] != SAME) break;
    n = gval[n];
  }
  if (gsec[n] < SAME) { if (sin[gsec[n]] == 0) sin[gsec[n]] = 1; }
}
/* all that is needed by what goes in goes in too */
void follow() {
  u16 s;
  u16 r;
  u8 any;
  s = 1;
  while (s <= nsym) { if (gneed[s]) want(s); s++; }
  do {
    any = 0;
    s = 0;
    while (s < nsec) {
      if (sin[s] == 1) {
        sin[s] = 2;
        any = 1;
        r = srefs[s];
        while (r != END) {
          if (rto[r] < 0x8000) want(rto[r]);
          else if (sin[rto[r] & 0x7fff] == 0) sin[rto[r] & 0x7fff] = 1;
          r = rnext[r];
        }
      }
      s++;
    }
  } while (any);
}
/* all sections of this file go in */
void whole() {
  u16 s;
  s = ffirst[file];
  while (s < flast[file]) sin[s++] = 1;
}
/* is there a name with this first letter that nobody has? */
u8 missing(u8 c) {
  u16 i;
  i = 1;
  while (i <= nsym) {
    if (gneed[i] && gsec[i] == NOWHERE) {
      if (c == 0 || pool[gname[i]] == c) return 1;
    }
    i++;
  }
  return 0;
}
u8 msize[] = {1, 2, 0, 4, 8};
u8 mname[] = "brwdq";
void readall() {
  u8 first;
  u8 again;
  u8 i;
  file = 0;
  readobj();
  whole();
  if (org == 0) {
    file = 1;
    readobj();
    whole();
    for (file = 2; file < nfile; file++) readobj();
    /* the math that is missing. the names tell the size */
    first = nfile;
    addfile("math8.o");
    addfile("math16.o");
    addfile("wide.o");
    addfile("math32.o");
    addfile("math64.o");
    do {
      again = 0;
      follow();
      for (i = 0; i < 5; i++) {
        file = first + i;
        if (fin[file] == 0) {
          if ((msize[i] & allmath) != 0 || missing(tochar(mname[i]))) {
            readobj();
            if (msize[i] & allmath) whole();
            follow();
            again = 1;
          }
        }
      }
    } while (again);
    file = nfile;
  }
  follow();
  if (org) {
    /* an overlay: crt is in the main program, and all the libraries too */
    nfile = 1;
    if (oversym[0]) { addfile(oversym); file = 1; readobj(); }
    file = nfile;
  }
  addfile("kernal.o");
  addfile("c64.o");
  if (missing(0)) readobj();
  file++;
  if (missing(0)) readobj();
}

/* ------------------------------------------------ the end */
/* where everything goes */
void layout() {
  u8 f;
  u8 i;
  u16 s;
  u16 n;
  u16 a;
  a = org ? org : 0x801;
  for (i = 0; i < nfile; i++) {
    f = i;
    if (org == 0 && i < 2) f ^= 1;
    if (fin[f]) {
      s = ffirst[f];
      while (s < flast[f]) {
        n = sbase[s];
        if (sin[s] != 0 && s != varsec && s != highsec) {
          sbase[s] = a;
          a += n;
          if (a < n) fatal("program too big");
        }
        s++;
      }
    }
  }
  code = a;
  own("eand", a);
  if (varsec != NOWHERE) {
    n = sbase[varsec];
    sbase[varsec] = a;
    a += n;
    if (a < n) fatal("program too big");
  }
  top = a;
  own("tatop", a);
  a = 0xd000;
  own("ahigh", a);
  if (highsec != NOWHERE) {
    n = sbase[highsec];
    sbase[highsec] = a;
    a += n;
  }
  own("thigh", a);
  if (org == 0 && top > 0xcc00) {
    print("too big: the variables end at $");
    puthex(top);
    print(", $cc00 is the limit");
    putch(CR);
    quit(1);
  }
}
/* all that is needed, and nowhere */
void complain() {
  u16 i;
  i = 1;
  while (i <= nsym) {
    if (gneed[i] && gsec[i] == NOWHERE) {
      print("not found: ");
      print(pool + gname[i]);
      putch(CR);
      errors++;
    }
    i++;
  }
  if (errors) quit(1);
}
/* a new file, of type p or s */
void openout(u8 *s, u8 t) {
  u8 i;
  u8 d;
  scratch(s);
  i = 0;
  while (s[i]) { text[i] = s[i]; i++; }
  text[i++] = ',';
  text[i++] = t;
  text[i++] = ',';
  text[i++] = 'w';
  text[i] = 0;
  d = device(8);
  device(d);
  if (dopenx(3, d, 3, text) != 0 || dstatus((u8 *)0) > 19) { print("cannot write "); fatal(s); }
}
void closeout() {
  flushout();
  dclose(3);
  if (dstatus((u8 *)0) > 19) fatal("disk error");
}
/* the symbols, for overlays */
void symbols() {
  u16 i;
  u16 n;
  u8 *p;
  openout(export, 's');
  i = 1;
  while (i <= nsym) {
    n = i;
    while (gsec[n] == SAME) n = gval[n];
    if (gsec[n] == FIXED || gsec[n] < SAME && sin[gsec[n]] != 0) {
      wr(OABS);
      p = pool + gname[i];
      while (*p) wr(*p++);
      wr(0);
      wr2(where(i));
    }
    i++;
  }
  wr(0);
  closeout();
}
#ifdef HOST
void symmap() {
  u16 i;
  for (i = 1; i <= nsym; i++) if (gsec[i] == FIXED || gsec[i] == SAME || gsec[i] < SAME && sin[gsec[i]] != 0) hmap(pool + gname[i], where(i));
}
#endif
int main() {
  print("prd labs link\n");
#ifndef HOST
  /* did cc start us? */
  if (*(u8 *)0x33c == 0xcc) {
    *(u8 *)0x33c = 0;
    strcp(fname, (u8 *)0x33d);
    strcp(prog, (u8 *)0x34e);
  }
  else
#endif
  {
    print("object file: ");
    gets(fname, 16);
    print("program: ");
    gets(prog, 16);
  }
  nfile = 1;
  addfile("crt.o");
  varsec = highsec = NOWHERE;
  own("eand", 0);
  own("tatop", 0);
  own("ahigh", 0);
  own("thigh", 0);
  readall();
  complain();
  layout();
  second = 1;
  openout(prog, 'p');
  wr2(org ? org : 0x801);
  for (file = 0; file < nfile; file++) {
    /* the runtime is the first in the program */
    if (org == 0 && file < 2) { file ^= 1; readobj(); file ^= 1; }
    else if (fin[file] != 0 && none(ffirst[file]) == 0) readobj();
  }
  closeout();
  if (errors) { scratch(prog); return 1; }
  if (export[0]) symbols();
#ifdef HOST
  symmap();
#endif
  print(prog);
  print(": ");
  putdec(code - (org ? org : 0x801));
  print(" bytes, to $");
  puthex(code);
  print(", with variables to $");
  puthex(top);
  putch(CR);
  return 0;
}
