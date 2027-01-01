/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* a tape that starts by itself: LOAD on any c64 with the tape routines in its
   kernal, and the rest comes in at turbo speed. */
#ifndef TAPEBOOTH
#define TAPEBOOTH
#include "tape.h"
#include "turbo.h"
#lib "libtboot.n"
#lib "libtboot.s"

/* n bytes at mem, for the address addr. it is started with a jump to start, or
   with RUN if start is 0. from $0400 to $cfff. tuload can read it too */
u8 tapeboot(u8 *name, void *mem, u16 n, u16 addr, u16 start);
#endif
