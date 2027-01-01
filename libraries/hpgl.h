/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* hp-gl, the language of the hewlett-packard plotters, for the 1520. it takes
   one character after the other, from a file, a
   modem, or anywhere:

     if (plopen(6)) return 1;
     hpopen();
     while ((c = dgetc(2)) >= 0) hpput((u8)c);
     hpclose();
     plclose();

   it knows IN DF PA PR PU PD SP LT CI AA AR EA ER RA RR IP SC SI SR DI DR CP LB
   DT SM PG AF. rectangles are not filled. everything else is passed over, and
   so are the plotter's escape sequences. it never answers: programs that ask the
   plotter something (OI, OE...) will wait in vain */
#ifndef HPGLH
#define HPGLH
#include "plotter.h"
#lib "libhpgl.n"
#lib "libhpgl.s"

void hpopen();
void hpput(u8 c);
void hpwrite(void *buf, u16 n);
void hpclose();                 /* ends the plot, and moves on to new paper */

/* what part of the hp's paper there is to see, in its units of 0.025 mm. it is
   made as large as the 1520 can. turn: 1 = a quarter to the right, so that the
   long side goes along the paper. 0 = not, 2 = whatever is larger.
   hpopen sets a whole sheet a4: 0, 0, 10900, 7650, 2 */
void hpfit(s16 x1, s16 y1, s16 x2, s16 y2, u8 turn);
/* for a plot that you can read twice: hpmeasure(1), all of it to hpput, and
   hpmeasure(0). that calls hpfit with what is really used. 1 = there is nothing.
   then all of it again */
u8 hpmeasure(u8 on);

/* the colors of pen 1, 2, 3, 4. 5 to 8 are the same again */
extern u8 hpcolors[4];
/* p1 and p2: these are of the 7475a with a4 paper */
extern s16 hpp0[4];
/* commands it did not know */
extern u16 hpskipped;
#endif
