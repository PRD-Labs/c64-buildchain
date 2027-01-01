/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* joysticks. port is 1 or 2, as it says on the c64.
   keys alone never show up here, but a key held down together with joystick 2
   can look like joystick 1. and joystick 1 types: the kernal takes it for keys.
   with a kbhit() now and then they are gone. port 2 is the better one */
#ifndef JOYH
#define JOYH
#include "ports.h"
#lib "libjoy.n"
#lib "libjoy.s"
/* what is pressed, added up */
#define JOYUP 1
#define JOYDOWN 2
#define JOYLEFT 4
#define JOYRIGHT 8
#define JOYFIRE 16
u8 joy(u8 port);        /* if (joy(2) & JOYFIRE) ... */
s8 joyx(u8 port);       /* -1 left, 0, 1 right */
s8 joyy(u8 port);       /* -1 up, 0, 1 down */
#endif
