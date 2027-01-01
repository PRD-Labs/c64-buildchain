/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* ram expansion unit, and overlays */
#ifndef REUH
#define REUH
#lib "libreu.s"
u8 reubanks();             /* 64k banks, 0 if there is no reu */
void reuput(void *mem, u16 at, u8 bank, u16 n);
void reuget(void *mem, u16 at, u8 bank, u16 n);
void reuswap(void *mem, u16 at, u8 bank, u16 n);
void memfill(void *mem, u8 c, u16 n);          /* these two need */
void memmove(void *to, void *from, u16 n);     /* no reu */
/* overlays: compiled code that takes turns in the same memory. each is a
   file made from source that starts with #overlay. slots are 0 to 7 */
u8 ovload(u8 slot, u8 *file, u16 where);  /* get ready. 0 if all is well */
u8 ovuse(u8 slot);         /* bring it in. from the reu, or from disk without one */
#endif
