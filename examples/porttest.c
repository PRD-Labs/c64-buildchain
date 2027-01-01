/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* shows both controller ports live. run/stop ends it */
#include "screen.h"
#include "joy.h"
#include "koala.h"
#include "mouse.h"
#include "pen.h"
struct koala k;
struct mouse m;
struct pen n;
u8 kport;
u8 mport;

void num(u8 x, u8 y, u16 n) {
  gotoxy(x, y);
  putdec(n);
  if (n < 100) putch(' ');
  if (n < 10) putch(' ');
}
void lamp(u8 x, u8 y, u8 on) {
  putat(x, y, on ? 81 : 87, on ? 1 : 11);       /* a full or an empty circle */
}
void port(u8 p, u8 x) {
  u8 j;
  u8 a;
  u8 b;
  j = joy(p);
  lamp(x + 4, 5, j & JOYUP);
  lamp(x + 4, 7, j & JOYDOWN);
  lamp(x + 2, 6, j & JOYLEFT);
  lamp(x + 6, 6, j & JOYRIGHT);
  lamp(x + 4, 6, j & JOYFIRE);
  potread(p, &a, &b);
  num(x + 9, 10, a);
  num(x + 9, 11, b);
  lamp(x + 14, 10, j & JOYLEFT);
  lamp(x + 14, 11, j & JOYRIGHT);
}
void show(u8 color) {
  background(color);
  border(color);
  textcolor(color ? 0 : 15);
  cls();
}
/* the light pen needs a bright screen */
void pentest() {
  u8 c;
  show(1);
  peninit(&n);
  print("light pen in port 1\n\nhold it to the ball and press c.\nthen the star should follow it.\nrun/stop: end");
  putat(20, 12, 81, 0);
  c = 0;
  while (stopkey() == 0) {
    if (penread(&n)) {
      putat(20, 12, 81, 0);
      num(0, 23, n.rx);
      num(5, 23, n.ry);
      num(12, 23, n.x);
      num(17, 23, n.y);
      if (c == 'c') pencal(&n, 164, 100);
      if (n.y < 184) { gotoxy((u8)(n.x >> 3), n.y >> 3); putch('*'); }
    }
    else { gotoxy(0, 23); print("no light          "); }
    c = kbhit();
  }
  while (stopkey()) ;
}
void screen() {
  show(0);
  print("controller ports.   run/stop: end\n\n\n     port 1              port 2");
  gotoxy(0, 9);
  print("  paddle    button     paddle    button\n    x:                   x:\n    y:                   y:");
  gotoxy(0, 14);
  print("koala pad: touch nothing, then f1 = it\nis in port 1, f7 = port 2\n1351 mouse: f3 = port 1, f5 = port 2\nlight pen: p");
}
int main() {
  u8 c;
  screen();
  kport = 0;
  mport = 0;
  while (stopkey() == 0) {
    port(1, 3);
    port(2, 24);
    c = kbhit();
    if (c == 133 || c == 136) {
      kport = c == 133 ? 1 : 2;
      koalainit(&k, kport);
      gotoxy(0, 19);
      print("untouched:  x ");
      putdec(k.restx);
      print("  y ");
      putdec(k.resty);
      print("     \npad  x:     y:     screen x:     y:\nbuttons:");
    }
    if (c == 134 || c == 135) {
      mport = c == 134 ? 1 : 2;
      mouseinit(&m, mport);
      gotoxy(0, 22);
      print("mouse x:     y:     buttons:");
    }
    if (c == 'p') { pentest(); screen(); kport = 0; mport = 0; }
    if (mport) {
      mouseread(&m);
      num(8, 22, m.x);
      num(15, 22, m.y);
      lamp(29, 22, m.left);
      lamp(31, 22, m.right);
    }
    if (kport) {
      koalaread(&k);
      num(8, 20, k.x);
      num(14, 20, k.y);
      num(28, 20, k.sx);
      num(34, 20, k.sy);
      lamp(37, 19, k.down);
      lamp(9, 21, k.left);
      lamp(11, 21, k.right);
    }
  }
  while (kbhit()) ;
  textcolor(14);
  cls();
  return 0;
}
