/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* an example for shunt.h: an environment with 8 saved states. type anything.
   f1 keeps the state, f3 goes back one, f7 ends it. without an reu it uses the
   memory in spare, and has 2 states then */
#include "screen.h"
#include "shunt.h"
u8 spare[4100];
u8 x;
u8 y;
u16 keys;

int main() {
  u8 s;
  u8 k;
  u8 n;
  u8 max;
  max = shinit(8, spare, sizeof spare) == SHREU ? 8 : 2;
  s = shnew(max);
  shrange(s, 0x400, 0x7e7);             /* the screen */
  shchips(s, 0xd800, 1000);             /* its colors */
  shadd(s, &x, sizeof x);                      /* and our variables */
  shadd(s, &y, sizeof y);
  if (shadd(s, &keys, sizeof keys)) { puts("no room"); return 1; }
  cls();
  x = y = 0;
  keys = 0;
  n = 0;
  while (1) {
    gotoxy(x, y);
    k = getkey();
    if (k == 136) break;
    if (k == 133) { if (n < max) shput(s, n++); }
    else if (k == 134) { if (n) shget(s, --n); }
    else {
      putch(k);
      *(u8 *)0xd4 = 0;                  /* no quote mode */
      x = wherex();
      y = wherey();
      keys++;
    }
  }
  cls();
  putdec(keys);
  puts(" keys");
  return 0;
}
