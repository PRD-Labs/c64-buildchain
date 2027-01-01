/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* the bare lines of the two controller ports. port is 1 or 2, as it says on the
   c64. what plugs in there has headers of its own: joy.h paddle.h koala.h
   mouse.h pen.h. they include this one */
#ifndef PORTSH
#define PORTSH
#lib "libport.n"
#lib "libport.s"

/* up down left right fire are bits 0 to 4. 1 = open, 0 = connected to ground */
u8 portread(u8 port);
/* the analog lines, both at once. 255 = nothing there */
void potread(u8 port, u8 *x, u8 *y);
/* the lines as outputs, for things of your own. the keyboard uses the same
   ones: portkeys(0) stops the kernal looking at it. then the keyboard, the
   cursor and the clock stop, until portkeys(1), which sets all back.
   do not put a 1 out on a line that a switch can connect to ground */
void portkeys(u8 on);
void portdir(u8 port, u8 out);          /* bits that are 1 are outputs */
void portwrite(u8 port, u8 bits);
/* for code of your own: interrupts off and the chips there, also with #allram.
   s = portopen(); ... portclose(s); */
u8 portopen();
void portclose(u8 state);
#endif
