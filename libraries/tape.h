/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* programs on tape in the format of the kernal, for and from every c64. about 50
   bytes a second. turbo.h is the fast one.

     puts("press play");
     while (tapebutton() == 0) ;
     e = tapeload("game", 0, 0);

   the screen is off and the clock stands still while it works */
#ifndef TAPEH
#define TAPEH
#include "tapeio.h"
#lib "libtape.n"
#lib "libtape.s"

/* the next header, whatever it is. it is in tapeh then */
u8 tapenext();
/* looks for a program and loads it. a name can be the beginning of one, "" is
   any. where 0: to its own address. max 0: no limit */
u8 tapeload(u8 *name, void *where, u16 max);
/* n bytes at mem, as a program for the address addr. $0801 is for basic
   programs. record and play have to be pressed */
u8 tapesave(u8 *name, void *mem, u16 n, u16 addr);
/* the same, but writes the header and the block given: 192 bytes at head */
u8 tapewrite(u8 *head, void *mem, u16 n);
#endif
