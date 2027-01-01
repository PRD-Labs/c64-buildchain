/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* hp-gl to a 1520 plotter: from a file, or live from the serial line, as if this
   were a hewlett-packard plotter. this one is for the user port. plotfsl.c is
   the same for the swiftlink.
   the serial line and the plotter take turns, so what sends has to wait when it
   is told to: with xon/xoff, or with the rts line */
#include "screen.h"
#include "strings.h"
#ifdef swift
#include "swiftlink.h"
#define SPEED 9600
#else
#include "userport.h"
#define SPEED 1200
#endif
#include "hpgl.h"
#define XON 17
#define XOFF 19
#define SIZE 1024
u8 line[41];
u8 buf[SIZE];

void ask(u8 *what) {
  print(what);
  gets(line, 20);
  putch(CR);
}
/* the file to hpput. 1 = an error */
u8 file() {
  u16 n;
  u8 e;
  if (e = dopen(2, line, 0)) {
    print("disk error ");
    putdec(e);
    putch(CR);
    return 1;
  }
  while (n = dread(2, buf, SIZE)) {
    hpwrite(buf, n);
    if (stopkey()) break;
  }
  dclose(2);
  return 0;
}
void disk() {
  ask("file: ");
  puts("looking how large it is");
  hpopen();
  hpmeasure(1);
  if (file()) { hpmeasure(0); return; }
  if (hpmeasure(0)) { puts("nothing to plot"); return; }
  puts("plotting. run/stop ends it");
  file();
  hpclose();
}
/* what comes in, until it is quiet: then nothing is under way any more */
u16 take() {
  u16 n;
  u16 t;
  u8 k;
  u8 held;
  n = 0;
  held = 0;
  t = serticks();
  while (n <= SIZE - 128) {
    k = serread(&buf[n], 128);
    if (k) {
      n += k;
      t = serticks();
    }
    if (n == 0) return 0;
    if (held == 0 && (n > 100 || serticks() - t > 3)) {
      serput(XOFF);
      held = 1;
      t = serticks();
    }
    if (held && serticks() - t > 8) break;
  }
  return n;
}
void live() {
  u16 n;
  u8 k;
  hpopen();
  ask("paper: 1 a4 2 a3 ");
  if (line[0] == '2') hpfit(0, 0, 16160, 11040, 1);
  ask("speed: ");
  k = seropen(line[0] ? atou(line) : SPEED);
  if (k) { puts(k == 1 ? "not that one" : "no swiftlink there"); return; }
  puts("send now. return: new paper  f7: end");
  serput(XON);
  while (1) {
    n = take();
    if (n) {
      serpause(1);
      hpwrite(buf, n);
      serpause(0);
      serput(XON);
    }
    k = kbhit();
    if (k == 136) break;
    if (k == CR) {
      serpause(1);
      hpclose();
      serpause(0);
    }
  }
  serpause(1);
  hpclose();
  serpause(0);
  if (sererror()) puts("some characters were lost");
  serclose();
}
int main() {
  u8 k;
  if (plopen(6)) { puts("no plotter"); return 1; }
  while (1) {
    puts("\n1 plot a file\n2 plot what comes in\n3 end");
    k = getkey();
    if (k == '1') disk();
    if (k == '2') live();
    if (k == '3') break;
    if (plerror()) puts("the plotter does not answer");
  }
  plclose();
  return 0;
}
