/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: directory and relative files */
#library "libdir.n" f
#include "disk.h"

u8 relwait = 5;

/* the drive in use */
u8 thisdrive() {
  u8 *p;
  p = (u8 *)0xba;
  if (*p < 8) *p = 8;
  return *p;
}
u8 dgets(u8 file, u8 *buf, u8 max) {
  return dgetto(file, buf, max, 13);
}
/* a and b to t. returns the end */
u8 *djoin(u8 *t, u8 *a, u8 *b) {
  while (*t = *a++) t++;
  if (b) { while (*t = *b++) t++; }
  return t;
}
/* open, and see what the drive says */
u8 dopenst(u8 file, u8 sa, u8 *name) {
  u8 s;
  s = dopenx(file, thisdrive(), sa, name);
  if (s == 0) {
    s = dstatus(0);
    if (s < 20) return 0;
  }
  dclose(file);
  return s;
}

/* ---------------------------------------- directory */
u8 dopendir(u8 file, u8 *what) {
  u8 t[100];
  u8 s;
  djoin(t, "$", what);
  s = dopenst(file, 0, t);
  if (s == 0) dread(file, t, 2);        /* the address of a program */
  return s;
}
/* a line looks like a line of basic: 2 bytes that are 0 at the end, the
   blocks, then text up to a 0. from the first quote on it has
     "name of 16 chars" *prg<
   where the second quote is right after the name, and what is behind it
   up to the 18th character is no type */
u8 dreaddir(u8 file, struct dirent *d) {
  u8 t[84];
  u8 *p;
  u8 *q;
  u8 *k;
  u8 n;
  u8 c;
  if (dread(file, t, 4) != 4) return 0;
  if (t[0] == 0 && t[1] == 0) return 0;
  d->blocks = *(u16 *)(t + 2);
  d->type = DTFREE;
  d->locked = 0;
  d->bad = 0;
  d->name[0] = 0;
  d->kind[0] = 0;
  if (dgetto(file, t, 84, 0) == 255) return 0;
  p = t;
  while (*p != '"') {
    if (*p == 0) return 1;              /* no name: blocks free */
    if (*p == 18) d->type = DTHEAD;     /* reverse */
    p++;
  }
  p++;
  q = d->name;
  n = 0;
  while (n < 16 && p[n] != '"' && p[n] != 0) { *q++ = p[n]; n++; }
  *q = 0;
  /* past the 16 characters and the quote, unless the line is short */
  c = 0;
  while (c < 17 && *p != 0) { p++; c++; }
  while (*p == ' ') p++;
  if (*p == '*') { d->bad = 1; p++; }
  k = d->kind;
  n = 0;
  while (n < 3 && *p > ' ') { *k++ = *p++; n++; }
  *k = 0;
  if (*p == '<') d->locked = 1;
  if (d->type == DTHEAD) return 1;
  /* the types by their first letters */
  k = "delseqprgusrrelcbmdir";
  c = DTDEL;
  while (*k) {
    if (*k == d->kind[0] && k[1] == d->kind[1]) break;
    k += 3;
    c++;
  }
  d->type = c;
  return 1;
}

/* ---------------------------------------- relative files */
u8 dopenrel(u8 file, u8 *name, u8 size) {
  u8 t[106];
  u8 *p;
  if (size) {
    p = djoin(t, name, ",l,");
    *p++ = size;
    /* the drive drops a return at the end */
    if (size == 13) *p++ = 13;
    *p = 0;
  }
  else djoin(t, name, 0);
  return dopenst(file, file, t);
}
/* go to the first byte of a record. returns the status */
u8 relpos(u8 file, u16 rec) {
  u8 t[6];
  u8 s;
  t[0] = 'p';
  t[1] = file + 96;
  *(u16 *)(t + 2) = rec;
  t[4] = 1;
  /* a drive looks for a return in the last two bytes, and one there would
     cut the number of the record. so give it one to drop */
  t[5] = 13;
  s = dcmd(t, 6);
#asm
 ldy {file}
 lda #0
 sta rdeof,y
#endasm
  return s;
}
/* after each access: go there again, look at the status and wait. dos has
   errors, the 1571 the worst, that ruin files if this is not done */
u8 relend(u8 file, u16 rec) {
  u8 s;
  u8 n;
  u8 t;
  s = relpos(file, rec);
  n = relwait;
  while (n--) {
    t = *(u8 *)0xa2;
    while (*(u8 *)0xa2 == t) ;
  }
  return s;
}
s16 drread(u8 file, u16 rec, void *buf, u8 size) {
  u16 n;
  u16 k;
  u8 *p;
  if (relpos(file, rec)) {
    relend(file, rec);
    return -1;
  }
  n = dread(file, buf, size);
  /* the drive leaves out the zeros at the end */
  p = buf;
  k = n;
  while (k < size) p[k++] = 0;
  relend(file, rec);
  return (s16)n;
}
u8 drwrite(u8 file, u16 rec, void *buf, u8 size) {
  u8 s;
  u8 t;
  relpos(file, rec);                    /* 50 is no error: it is a new one */
  dwrite(file, buf, size);
  s = dstatus(0);
  if (s == 50) s = 0;
  t = relend(file, rec);
  if (s < 20) s = t;
  if (s < 20) return 0;
  return s;
}
