/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* commodore's matrix printers on the serial bus.

     if (propen(4, MPS801)) { puts("no printer"); return 1; }
     prwide(1); prputs("report"); prwide(0);
     prtext("sum"); prtab(20); prdec(sum); prputs("");
     prclose();

   models: MPS801 is also for the 803, the 1525, and others while they work
   like a commodore printer. MPS802 is also for the 1526 and the 4023: it prints
   text only, no dots */
#ifndef PRINTERH
#define PRINTERH
#include "disk.h"
#lib "libprint.n"
#lib "libprint.s"
#define MPS801 0
#define MPS802 1

/* device 4 or 5. 0 = all is well, 1 = no printer there. uses file 4. have the
   paper at the top of a page: prpage counts from here */
u8 propen(u8 device, u8 model);
void prclose();
u8 prerror();                   /* 1 = something did not get there. forgets it */

/* text. it is sent when a line is complete, or with prflush */
void prputc(u8 c);
void prtext(u8 *s);
void prputs(u8 *s);             /* and return */
void prdec(u16 n);
void prtab(u8 column);          /* spaces up to that column, from 0 */
void prflush();
void prfeed(u8 lines);
void prpage();                  /* to the next page, of 66 lines */

/* how. these two end with prwide(0) and prreverse(0). reverse ends with the line
   too. after an odd number of quotation marks in a line the printer does not
   obey them: it prints a sign instead */
void prwide(u8 on);
void prreverse(u8 on);
/* 1 = lower and upper case, 0 = upper case and graphic characters. at the
   beginning of a line. propen sets it to 0 */
void prlower(u8 on);

/* dots, MPS801 only. they return 1 if the printer can not do it.
   prdots: n columns of 7 dots, from dot x. there are 480 in a line. bit 0 of each
   byte is the dot at the top. then return: the next row fits right below */
u8 prdots(u16 x, u8 *columns, u16 n);
/* a picture of 320 * 200, as the vic has it: 8000 bytes. in the middle */
u8 prbitmap(u8 *bitmap);
/* the text screen, with any printer. in a line with reverse characters a "
   becomes a ' */
void prscreen();
#endif
