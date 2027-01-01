/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: sound */
#library "libsnd.n" so
#include "sound.h"

struct sovoice {
  u8 *p;                /* the music, or 0 */
  u8 *start;
  u8 loop;
  u16 wait;             /* pictures until the next note */
  u8 rest;              /* and 1/16 that are left over */
  u8 len;
  u8 oct;
  u8 wave;
  u8 n;                 /* pictures of the effect */
  u8 last;              /* a length, and its time */
  u16 dur;
  u8 fwave;
  u16 f;
  s16 step;
};
struct sovoice sov[3];
u16 sowhole = 1600;     /* a whole note, in 1/16 pictures */
u8 sofres = 0;          /* these registers can not be read */
u8 sovol = 15;
u16 sotop[12] = {17820, 18880, 20003, 21192, 22452, 23787, 25202, 26700, 28288, 29970, 31752, 33640};    /* octave 6 */
u16 sotopn[12] = {17167, 18188, 19270, 20415, 21629, 22916, 24278, 25722, 27251, 28872, 30589, 32407};

void sndpoke(u8 r, u8 v) {
#asm
 ldx {r}
 ldy {v}
 ioin
 tya
 sta $d400,x
 ioout
#endasm
}
/* sndtick can come at any time, in an interrupt, and uses the same routines and
   variables as the functions for programs. so they lock it out while they work. it
   makes up for that the next time */
u8 solock = 0;
u8 somiss = 0;
u8 sobase(u8 voice) {
  static u8 t[3] = {0, 7, 14};
  return t[voice];
}
/* note 0 to 13 of an octave. octave 7 can be too high for the chip */
u16 sopit(u8 note, u8 o) {
  u16 f;
  if (note >= 12) { note -= 12; o++; }
  f = *(u8 *)0x2a6 ? sotop[note] : sotopn[note];
  if (o >= 7) return f >= 0x8000 ? 0xffff : f << 1;
  while (o < 6) { f >>= 1; o++; }
  return f;
}
u16 sopitch(u8 note) {
  return sopit(note % 12, note / 12);
}
void sopoke2(u8 r, u16 v) {
  sndpoke(r, (u8)v);
  sndpoke(r + 1, (u8)(v >> 8));
}
void sofreqs(u8 voice, u16 f) {
  sopoke2(sobase(voice), f);
}
void soctrl(u8 voice, u8 v) {
  sndpoke(sobase(voice) + 4, v);
}
/* gate off and on again: it begins with the attack */
void soplay(u8 voice, u16 f, u8 wave) {
  sofreqs(voice, f);
  soctrl(voice, wave);
  soctrl(voice, wave | 1);
}

/* ---------------------------------------- for programs */
void sndvolume(u8 v) {
  solock++;
  sovol = (sovol & 0xf0) | (v & 15);
  sndpoke(24, sovol);
  solock--;
}
void sndsound(u8 voice, u8 wave, u8 a, u8 d, u8 s, u8 r) {
  solock++;
  sov[voice].wave = wave;
  sndpoke(sobase(voice) + 5, (a << 4) | (d & 15));
  sndpoke(sobase(voice) + 6, (s << 4) | (r & 15));
  solock--;
}
void sndwidth(u8 voice, u16 w) {
  solock++;
  sopoke2(sobase(voice) + 2, w);
  solock--;
}
void sndnote(u8 voice, u8 note) {
  solock++;
  soplay(voice, sopitch(note), sov[voice].wave);
  solock--;
}
void sndfreq(u8 voice, u16 f) {
  solock++;
  sofreqs(voice, f);
  solock--;
}
void sndoff(u8 voice) {
  solock++;
  soctrl(voice, sov[voice].wave);
  solock--;
}
void sndfilter(u8 type, u16 cut, u8 res, u8 voices) {
  solock++;
  sndpoke(21, (u8)cut & 7);
  sndpoke(22, (u8)(cut >> 3));
  sndpoke(23, (res << 4) | (type ? voices & 7 : 0));
  sovol = (sovol & 15) | (type & 0x70);
  sndpoke(24, sovol);
  solock--;
}
void sndopen() {
  u8 i;
  solock++;
  for (i = 0; i < 25; i++) sndpoke(i, 0);
  sovol = 15;
  sndpoke(24, 15);
  for (i = 0; i < 3; i++) {
    sov[i].p = 0;
    sov[i].n = 0;
    sov[i].wave = SNDPULSE;
    sopoke2(sobase(i) + 2, 2048);
  }
  sowhole = *(u8 *)0x2a6 ? 1600 : 1920;         /* 120 quarters a minute */
  solock--;
}
void sndclose() {
  sndopen();
  sndvolume(0);
}
void sndeffect(u8 voice, u8 wave, u16 f, s16 step, u8 n) {
  struct sovoice *v;
  solock++;
  v = &sov[voice];
  v->fwave = wave;
  v->f = f;
  v->step = step;
  v->n = n;
  soplay(voice, f, wave);
  solock--;
}
void sndplay(u8 voice, u8 *music, u8 loop) {
  struct sovoice *v;
  solock++;
  v = &sov[voice];
  v->p = v->start = music;
  v->loop = loop;
  v->wait = v->rest = 0;
  v->len = v->oct = 4;
  v->last = 0;
  solock--;
}
void sndstop(u8 voice) {
  solock++;
  sov[voice].p = 0;
  solock--;
  sndoff(voice);
}
u8 sndbusy(u8 voice) {
  return sov[voice].p != 0;
}

/* ---------------------------------------- music */
u8 *soat;               /* where we read */
u16 sonum() {
  u16 n;
  n = 0;
  while (*soat >= '0' && *soat <= '9') {
    n = (u16)(n * 10) + (u8)(*soat - '0');
    soat++;
  }
  return n;
}
/* the next note of a voice: sets wait */
void sonext(u8 voice, struct sovoice *v) {
  static u8 notes[7] = {9, 11, 0, 2, 4, 5, 7};
  static u8 waves[5] = {64, 16, 32, 64, 128};
  u8 c;
  u8 c2;
  u8 note;
  u8 o;
  u8 any;
  u16 n;
  soat = v->p;
  any = 0;
  while (1) {
    c = *soat;
    if (c == 0) {
      /* the end. a text without a note would keep us here for ever */
      if (v->loop && any == 0) { soat = v->start; any = 1; continue; }
      v->p = 0;
      if (v->n == 0) soctrl(voice, v->wave);
      return;
    }
    soat++;
    if (c == 'o') { v->oct = (u8)sonum() & 7; continue; }
    if (c == '>') { if (v->oct < 7) v->oct++; continue; }
    if (c == '<') { if (v->oct) v->oct--; continue; }
    if (c == 'l') { n = sonum(); if (n && n < 65) v->len = (u8)n; continue; }
    if (c == 'w') { n = sonum(); if (n < 5) v->wave = waves[n]; continue; }
    if (c == 't') {
      n = sonum();
      if (n >= 20) sowhole = (u16)((*(u8 *)0x2a6 ? 0x2ee00 : 0x38400) / n);
      sov[0].last = sov[1].last = sov[2].last = 0;
      continue;
    }
    if (c == 'r' || (c >= 'a' && c <= 'g')) break;
  }
  if (c != 'r') {
    note = notes[(u8)(c - 'a')];
    o = v->oct;
    if (*soat == '+' || *soat == '#') { note++; soat++; }
    else if (*soat == '-') {
      soat++;
      if (note) note--;
      else if (o) { note = 11; o--; }
    }
  }
  c2 = *soat;
  n = c2 >= '0' && c2 <= '9' ? sonum() : 0;
  if (n == 0 || n > 64) n = v->len;
  if ((u8)n != v->last) {               /* to divide takes its time */
    v->last = (u8)n;
    v->dur = sowhole / n;
  }
  n = v->dur;
  if (*soat == '.') { n += n >> 1; soat++; }
  n += v->rest;
  v->rest = (u8)n & 15;
  v->wait = n >> 4;
  v->p = soat;
  if (v->n) return;                     /* an effect has the voice */
  if (c == 'r') soctrl(voice, v->wave);
  else soplay(voice, sopit(note, o), v->wave);
}
void sotick() {
  u8 i;
  struct sovoice *v;
  v = sov;
  for (i = 0; i < 3; i++) {
    if (v->n) {
      v->n--;
      if (v->n) {
        v->f += (u16)v->step;
        sofreqs(i, v->f);
      }
      else soctrl(i, v->fwave);
    }
    if (v->p) {
      if (v->wait) v->wait--;
      if (v->wait == 0) sonext(i, v);
      else if (v->wait == 1 && v->n == 0) soctrl(i, v->wave);   /* a gap */
    }
    v++;
  }
}
void sndtick() {
  if (solock) { somiss++; return; }
  sotick();
  while (somiss) { somiss--; sotick(); }
}
