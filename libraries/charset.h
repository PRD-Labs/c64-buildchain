/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* characters of your own, tiles, and scrolling.

     if (chopen()) return 1;            the program is too long
     chset(1, face);                    8 bytes for what was the a
     puts("a");
     chclose();

   characters have screen codes here: a is 1, @ is 0, and 128 more is the reverse
   one. putat of screen.h uses them too */
#ifndef CHARSETH
#define CHARSETH
#include "vic.h"
#lib "libchars.n"
#lib "libchars.s"

u8 chopen();                    /* like gfxopen. the characters are as before */
void chclose();
void chset(u8 code, u8 *data);
void chsets(u8 first, u8 *data, u16 n);         /* n in a row, 256 at most */
void chget(u8 code, u8 *data);
void chrom(u8 lower);           /* all as in the rom again. 1 = with lower case.
                                   instead of lowercase() */
/* broad dots with 4 colors for characters whose own color is 8 to 15. c1 and c2
   are the colors of 01 and 10, 11 is its own, less 8 */
void chmulti(u8 on, u8 c1, u8 c2);

/* a block of w * h characters, one row after the other, to column x and row y.
   what is off the screen is left out */
void chtile(s8 x, s8 y, u8 *codes, u8 w, u8 h, u8 color);

/* scrolling. chfine moves the picture 0 to 7 dots to the right and down.
   chnarrow(1) hides the edges: 38 columns, 24 rows. chleft and so on move all of
   the text by one character, with its colors. what is new is empty: fill it in */
void chfine(u8 x, u8 y);
void chnarrow(u8 on);
void chleft();
void chright();
void chup();
void chdown();
#endif
