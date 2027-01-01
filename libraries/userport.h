/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* a modem at the user port. the computer times every single bit itself: at 2400
   baud, and when both sides send, that takes most of its time. so read with
   serread then, and leave the sprites off. the lines are those of the commodore
   modems. it has the nmi and both timers of cia 2, and the restore key does
   nothing until serclose. see serial.h */
#ifndef USERPORTH
#define USERPORTH
#include "serial.h"
#lib "libup.n"
#lib "libup.s"
#endif
