/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* interrupts at lines of the screen.

     void tick() { ... }

     irqframe(tick);            tick is called 50 or 60 times a second
     irqsplit(150, 0x21, 6);    from line 150 on the background is blue
     irqsplit(250, 0x21, 0);    and black again before the next picture
     irqstop();                 always before the program ends

   lines: 0 to 311 (262 for ntsc). the first line of text is 51, the last 250.
   a function called like this must not print, read keys or use files, and must
   not call a function that the main program uses too: they would use the same
   variables. what it does to global variables, the main program sees */
#ifndef IRQH
#define IRQH
#lib "libirq.n"
#lib "libirq.s"

/* these give 0 if all is well, 1 if there are 16 already */
u8 irqframe(void *f);           /* a function, below the picture */
u8 irqline(u16 line, void *f);  /* a function, at any line. it takes some 10
                                   lines until it runs */
u8 irqsplit(u16 line, u8 reg, u8 v);    /* v to register $d000 + reg, at the
                                   beginning of that line. exact to about a line */
void irqclear();                /* forget all of them */
void irqstop();                 /* and everything back to normal */

/* waits until the picture is done. needs no interrupts */
void irqwait();
#endif
