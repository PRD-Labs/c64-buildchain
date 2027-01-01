/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* sprites, sound, a picture, interrupts, keys, time and random numbers together.
   move the ship with a and d, space shoots, q ends it */
#include "screen.h"
#include "sprite.h"
#include "bitmap.h"
#include "sound.h"
#include "irq.h"
#include "keys.h"
#include "timer.h"

u8 ship[63] = {
  0, 24, 0,  0, 24, 0,  0, 60, 0,  0, 60, 0,  0, 60, 0,  0, 126, 0,  0, 126, 0,
  0, 255, 0,  0, 255, 0,  1, 255, 128,  1, 255, 128,  3, 255, 192,  7, 255, 224,
  15, 255, 240,  31, 255, 248,  63, 255, 252,  127, 255, 254,  255, 255, 255,
  0, 126, 0,  0, 60, 0,  0, 24, 0
};
u8 shot[63] = {
  0, 24, 0,  0, 24, 0,  0, 24, 0,  0, 24, 0,  0, 24, 0,  0, 24, 0,  0, 24, 0
};
u8 rock[63] = {
  0, 0, 0,  0, 126, 0,  1, 255, 128,  7, 255, 192,  15, 247, 224,  31, 255, 240,
  63, 255, 248,  63, 191, 248,  127, 255, 252,  127, 255, 220,  127, 255, 252,
  127, 255, 252,  63, 247, 248,  63, 255, 248,  31, 255, 240,  15, 255, 224,
  7, 255, 192,  1, 255, 0,  0, 124, 0
};
u8 bass[] = "t132 w2 o1 l8 a a > a < a a a > c < g";
u8 tune[] = "o4 w3 l4 a > c < b g a2 r2 a > c e d c2 < b2";

u8 b[8];
u16 score = 0;
s16 rx[5];
s16 ry[5];

void number(u8 x, u16 n) {
  u8 i;
  i = 5;
  b[5] = 0;
  while (i) {
    b[--i] = (u8)(n % 10) + '0';
    n = n / 10;
  }
  bmtext(x, 0, b);
}
int main() {
  u8 i;
  s16 x;
  s16 sx;
  s16 sy;
  struct clock t;
  u8 was;
  if (bmopen(0)) return 1;
  rndstart();
  clkopen();
  /* stars, and a planet */
  bmcls(1, 0);
  for (i = 0; i < 100; i++) bmdot((s16)rndto(320), (s16)rndto(190) + 9, 1);
  bmcircle(260, 60, 25, 1);
  bmpaint(260, 60, 1);
  bmcell(28, 4, 9, 7, 2, 0, 0);
  bmtext(0, 0, "score       time");
  bmcell(0, 0, 40, 1, 7, 6, 0);
  spopen();
  spshape(0, ship);
  spshape(1, shot);
  spshape(2, rock);
  spset(0, 0, 14);
  spset(1, 1, 7);
  spshow(0, 1);
  for (i = 0; i < 5; i++) {
    spset(i + 2, 2, 8 + i);
    rx[i] = (s16)rndto(296);
    ry[i] = -(s16)rndto(200);
    spshow(i + 2, 1);
  }
  sndopen();
  sndsound(0, SNDSAW, 0, 6, 4, 3);
  sndsound(1, SNDPULSE, 1, 8, 6, 6);
  sndplay(0, bass, 1);
  sndplay(1, tune, 1);
  irqframe(sndtick);
  irqsplit(200, 0x20, 6);               /* the edge is blue at the bottom */
  irqsplit(30, 0x20, 0);
  keykernal(0);
  x = 148;
  sy = -30;
  sx = 0;
  was = 99;
  while (1) {
    irqwait();
    keyscan();
    if (keydown(KEYQ)) break;
    if (keydown(KEYA) && x > 0) x -= 3;
    if (keydown(KEYD) && x < 296) x += 3;
    if (keynew(KEYSPACE) && sy < -20) {
      sx = x;
      sy = 160;
      spshow(1, 1);
      sndeffect(2, SNDSAW, 12000, -500, 20);
    }
    if (sy >= -20) sy -= 5;
    spat(0, x, 175);
    spat(1, sx, sy);
    for (i = 0; i < 5; i++) {
      if (++ry[i] > 205) { ry[i] = -20; rx[i] = (s16)rndto(296); }
      if (sy > 0 && ry[i] > sy - 20 && ry[i] < sy + 8 && rx[i] > sx - 14 && rx[i] < sx + 14) {
        score++;
        number(6, score);
        ry[i] = -40;
        sy = -30;
        sndeffect(2, SNDNOISE, 6000, -200, 25);
      }
      spat(i + 2, rx[i], ry[i]);
    }
    clkget(&t);
    if (t.sec != was) {
      was = t.sec;
      number(17, (u16)(t.min * 60) + was);
    }
  }
  irqstop();
  sndclose();
  keykernal(1);
  spclose();
  print("score ");
  putdec(score);
  putch(CR);
  return 0;
}
