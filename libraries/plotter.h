/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* the 1520 plotter.

     if (plopen(6)) { puts("no plotter"); return 1; }
     plcolor(PLRED);
     plline(0, 0, 479, -200);
     plcircle(240, -100, 80);
     plclose();

   x goes from 0 to 479, to the right. y goes up. a step is 0.2 mm. 0, 0 is where
   the pen was at plopen or plnew. plots go down from there with negative y, onto
   new paper. y can be -998 to 998. what is outside is cut off */
#ifndef PLOTTERH
#define PLOTTERH
#include "disk.h"
#lib "libplot.n"
#lib "libplot.s"
#define PLBLACK 0
#define PLBLUE 1
#define PLGREEN 2
#define PLRED 3

/* device 6 as a rule. 0 = all is well, 1 = no plotter there. uses file 6 */
u8 plopen(u8 device);
void plclose();                 /* pen black, everything back to normal */
u8 plerror();                   /* 1 = something did not get there. forgets it */

void plcolor(u8 color);
void pldash(u8 n);              /* 0 = a line, 1 to 15 = broken, short to long */

void plmove(s16 x, s16 y);      /* without drawing */
void pldraw(s16 x, s16 y);      /* a line from where it is */
void plline(s16 x1, s16 y1, s16 x2, s16 y2);
void plbox(s16 x1, s16 y1, s16 x2, s16 y2);
void plcircle(s16 x, s16 y, u16 r);
/* part of one. degrees, 0 is to the right, and positive ones go to the left */
void plarc(s16 x, s16 y, u16 r, s16 from, s16 degrees);
void plnew(s16 y);              /* goes to 0, y, and that is 0, 0 from now on */

/* text begins where the pen is. size: a character with its space is 6, 12, 24 or
   48 steps wide for 0, 1, 2, 3. turned = 1: a quarter to the right, it goes down */
void pltext(u8 *s, u8 size, u8 turned);

/* for calculating: 16384 * sine */
s16 plsin(s16 degrees);
#endif
