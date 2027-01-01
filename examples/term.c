/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* a small terminal, as an example for the modem libraries. this is the one for
   the user port. termsl.c is the same for the swiftlink.
   f1 dials, f3 hangs up, f5 sets the speed, f7 ends it. everything else you
   type goes out */
#include "screen.h"
#include "strings.h"
#ifdef swift
#include "swiftlink.h"
#define SPEED 9600
#else
#include "userport.h"
#define SPEED 1200
#endif
#include "modem.h"
u8 line[41];
u8 in[40];

void cursor(u8 on) {
  putat(wherex(), wherey(), on ? 160 : 32, 1);
}
/* what comes in: ascii. most of its control codes do nothing here */
void show(u8 c) {
  c &= 127;
  if (c < 32 && c != 13 && c != 8) return;
  putch(topet(c));
  *(u8 *)0xd4 = 0;              /* no quote mode */
}
u8 speed() {
  u8 e;
  print("\nspeed: ");
  gets(line, 6);
  putch(CR);
  e = seropen(line[0] ? atou(line) : SPEED);
  if (e == 1) puts("not that one");
  if (e == 2) puts("no swiftlink there");
  return e;
}
void say(u8 r) {
  if (r == MDTIMEOUT) puts("no answer from the modem");
  else puts(mdline);
}
void dial() {
  print("\nnumber: ");
  gets(line, 40);
  putch(CR);
  if (line[0]) say(mddial(line, 60));
}
int main() {
  u8 n;
  u8 i;
  u8 k;
  lowercase(1);
  textcolor(1);
  puts("f1 dial  f3 hang up  f5 speed  f7 end");
  while (n = speed()) if (n == 2) return 0;
  say(mdinit());
  serputs("ate1\n");            /* now we want to see what we type */
  cursor(1);
  while (1) {
    n = serread(in, 40);
    if (n) {
      cursor(0);
      for (i = 0; i < n; i++) show(in[i]);
      cursor(1);
    }
    k = kbhit();
    if (k == 0) continue;
    if (k >= 133 && k <= 136) cursor(0);
    if (k == 133) dial();
    else if (k == 134) { puts("\nhanging up"); say(mdhangup()); }
    else if (k == 135) speed();
    else if (k == 136) break;
    else { serput(toascii(k)); continue; }
    cursor(1);
  }
  if (sererror() & SERLOST) puts("some characters were lost");
  serclose();
  return 0;
}
