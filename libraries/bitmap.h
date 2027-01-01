/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* pictures of 320 * 200 dots, or 160 * 200 with more colors.

     if (bmopen(0)) return 1;           the program is too long
     bmcls(1, 0);                       white on black
     bmline(0, 0, 319, 199, 1);
     bmcircle(160, 100, 50, 1);
     getkey();
     bmclose();                         back to the text

   0, 0 is at the top left. what is outside is left out, except for bmpaint.
   the color c of a dot: with bmopen(0), 0 = background, 1 = foreground, 2 = the
   other one of what is there. with bmopen(1), 0 to 3, and x goes to 159 */
#ifndef BITMAPH
#define BITMAPH
#include "disk.h"
#include "vic.h"
#lib "libbit.n"
#lib "libbit.s"

u8 bmopen(u8 multi);            /* like gfxopen. an empty picture. the text that was
                                   on the screen is lost */
void bmclose();                 /* back to an empty text screen */
/* empty, and the colors of all of it. the two of bmopen(0), or 1 and 2 of
   bmopen(1). see bmcolors for the others */
void bmcls(u8 fore, u8 back);
void bmcolors(u8 background, u8 third);         /* 0 and 3 of bmopen(1) */
/* other colors for w * h fields of 8 * 8 dots (4 * 8 with bmopen(1)), from column
   x and row y. third is for bmopen(1) only. each field has its own colors */
void bmcell(u8 x, u8 y, u8 w, u8 h, u8 fore, u8 back, u8 third);

void bmdot(s16 x, s16 y, u8 c);
u8 bmget(s16 x, s16 y);         /* which color is it? */
void bmline(s16 x1, s16 y1, s16 x2, s16 y2, u8 c);
void bmbox(s16 x1, s16 y1, s16 x2, s16 y2, u8 c);
void bmfill(s16 x1, s16 y1, s16 x2, s16 y2, u8 c);      /* a full box */
/* round on the screen in both modes: r is in dots of bmopen(0) */
void bmcircle(s16 x, s16 y, u8 r, u8 c);
void bmdisc(s16 x, s16 y, u8 r, u8 c);          /* a full circle */
/* fills what has the color of the dot at x, y, up to another color. not with
   color 2 of bmopen(0). 1 = it was too complicated, and is not full */
u8 bmpaint(s16 x, s16 y, u8 c);
/* text at column x and row y: 40 * 25. as in the characters at $d800 */
void bmtext(u8 x, u8 y, u8 *s);

/* a picture of a koala pad, after bmopen(1). 0 if all is well */
u8 bmkoala(u8 *name);
#endif
