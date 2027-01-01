/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* variables and other memory, out to the reu and back.
   a set is a list of ranges that belong together: one variable, or all that
   makes up an environment. each set has room for as many copies as you like, up
   to 32. define a set first, all of it, then use it:

     shinit(8, 0, 0);
     s = shnew(2);
     shadd(s, map, sizeof map);
     shadd(s, &player, sizeof player);
     shput(s, 0);     all of it goes out as copy 0
     shget(s, 0);     and comes back

   what gives a u8 back gives 0 if all is well, except shinit and shnew */
#ifndef SHUNTH
#define SHUNTH
#include "reu.h"
#lib "libshunt.n"
#lib "libshunt.s"
#define SHREU 1
#define SHRAM 2
#define SHSETS 16
#define SHRANGES 32
/* where the copies go: the reu from this bank on. the overlays of slot 0 to 7
   are in bank 0 to 7. without an reu, or without that bank, they go to the size
   bytes at spare. returns SHREU, SHRAM, or 0 if there is neither. forgets all
   sets */
u8 shinit(u8 bank, void *spare, u16 size);
u8 shnew(u8 copies);            /* a new set. its number, or 0 if there is none */
/* these three add a range. they fail if there is no room for it, or if the set
   is in use already */
u8 shadd(u8 set, void *mem, u16 n);
u8 shrange(u8 set, u16 from, u16 to);   /* from one address to another, with both */
u8 shchips(u8 set, u16 at, u16 n);      /* chips and color ram, $d000 to $dfff. in an
                                   #allram program shadd takes the ram there */
/* the whole set. they fail if there is no such set or copy, and shget and shswap
   if nothing was put there so far. nothing is changed then */
u8 shput(u8 set, u8 copy);
u8 shget(u8 set, u8 copy);
u8 shswap(u8 set, u8 copy);
u32 shfree();                   /* bytes there is still room for */
#endif
