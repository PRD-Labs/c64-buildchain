/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* programs on tape in the format of turbo tape 64, 1983, and all that came after
   it. about 450 bytes a second.
   what the functions return is in tapeio.h, and the last header in tapeh.
   tapeboot.h makes tapes that a c64 can load without any program */
#ifndef TURBOH
#define TURBOH
#include "tapeio.h"
#lib "libturbo.n"
#lib "libturbo.s"

/* these are like tapenext, tapeload and tapesave in tape.h */
u8 tunext();
u8 tuload(u8 *name, void *where, u16 max);
u8 tusave(u8 *name, void *mem, u16 n, u16 addr);
#endif
