/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* paddles. number 1 and 2 are in port 1, 3 and 4 in port 2 */
#ifndef PADDLEH
#define PADDLEH
#include "ports.h"
#lib "libpad.n"
#lib "libpad.s"
u8 paddle(u8 n);        /* 0 to 255. it takes 1/500 s */
u8 padfire(u8 n);       /* 1 = its button is pressed */
#endif
