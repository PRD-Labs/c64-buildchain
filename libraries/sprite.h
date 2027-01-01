/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* the 8 sprites.

     if (spopen()) return 1;            the program is too long
     spshape(0, ship);                  63 bytes: 21 rows of 3
     spset(0, 0, 7);                    sprite 0 has shape 0 and is yellow
     spat(0, 100, 80);
     spshow(0, 1);
     spclose();

   0, 0 is the top left corner of the text, and of a bitmap. sprites can go off
   the screen to any side. move them right after irqwait (irq.h), or they flicker */
#ifndef SPRITEH
#define SPRITEH
#include "vic.h"
#lib "libsprite.n"
#lib "libsprite.s"

u8 spopen();                    /* like gfxopen. all sprites off */
void spclose();                 /* and the graphics too */

/* shapes 0 to 31. 32 to 158 too as long as there is no bitmap */
void spshape(u8 shape, u8 *data);
void spset(u8 n, u8 shape, u8 color);
void spframe(u8 n, u8 shape);   /* only another shape, for movement */
void spat(u8 n, s16 x, s16 y);
void spshow(u8 n, u8 on);

void spbig(u8 n, u8 wide, u8 high);     /* 1 = twice as large */
void spbehind(u8 n, u8 on);     /* 1 = behind the text */
void spmulti(u8 n, u8 on);      /* 12 broad dots with 4 colors: 1 and 3 are those */
void spcolors(u8 c1, u8 c3);    /* of spcolors, for all sprites. 2 is its own */

/* who touched whom since the last call? a bit for each sprite, 1 << n */
u8 sphit();                     /* another sprite */
u8 sptouch();                   /* text or picture */
#endif
