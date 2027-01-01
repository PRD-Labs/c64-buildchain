/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: hayes modems */
#library "libmodem.n" t
#include "modem.h"

u8 mdline[41];
u8 mdlen = 0;
/* the code, then how the line starts */
u8 *mdwords[] = {"ok", "connect", "ring", "no carrier", "error", "", "no dial",
                 "busy", "no answer"};

u8 mdstarts(u8 *a, u8 *b) {
  while (*b) if (*a++ != *b++) return 0;
  return 1;
}
u8 mdpoll() {
  s16 k;
  u8 c;
  u8 i;
  while (1) {
    k = serget();
    if (k < 0) return MDNOTHING;
    c = (u8)k & 127;
    if (c >= 97 && c <= 122) c -= 32;
    if (c == 13 || c == 10) {
      if (mdlen) {
        mdline[mdlen] = 0;
        mdlen = 0;
        for (i = 0; i < 9; i++) if (i != 5 && mdstarts(mdline, mdwords[i])) return i;
      }
    }
    else if (c >= 32 && mdlen < 40) mdline[mdlen++] = c;
  }
}
u8 mdresult(u8 seconds) {
  u16 t;
  u8 r;
  t = serticks();
  do {
    r = mdpoll();
    if (r != MDNOTHING) return r;
  } while (serticks() - t < (u16)(seconds * 60));
  return MDTIMEOUT;
}
/* capitals stay capitals: a password for wifi needs them */
void mdputs(u8 *s) {
  while (*s) serput(toascii(*s++));
}
u8 mdcmd(u8 *s, u8 seconds) {
  while (serget() >= 0) ;       /* forget what was before */
  mdlen = 0;
  serputs("at");
  mdputs(s);
  if (serput(13)) return MDTIMEOUT;
  return mdresult(seconds);
}
u8 mdinit() {
  u8 i;
  for (i = 0; i < 3; i++) {
    /* no echo, answers, in words */
    if (mdcmd("e0q0v1", 2) == MDOK) return MDOK;
    serwait(30);
  }
  return MDTIMEOUT;
}
u8 mddial(u8 *number, u8 seconds) {
  u8 r;
  while (serget() >= 0) ;
  mdlen = 0;
  serputs("atdt");
  mdputs(number);
  serput(13);
  r = mdresult(seconds);
  if (r == MDTIMEOUT) {
    serput(13);                 /* any key makes it stop, and it says so */
    mdresult(3);
  }
  return r;
}
u8 mdanswer(u8 seconds) {
  return mdcmd("a", seconds);
}
u8 mdhangup() {
  serdtr(0);
  serwait(60);
  serdtr(1);
  serwait(30);
  /* if it takes commands it did. some do not care about the line */
  if (mdcmd("", 2) != MDOK) {
    serwait(75);
    serputs("+++");
    serwait(75);
    mdresult(1);
  }
  return mdcmd("h0", 3);
}
