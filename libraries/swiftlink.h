/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* a swiftlink cartridge, or one that works like it, as a turbo232.
   see serial.h */
#ifndef SWIFTLINKH
#define SWIFTLINKH
#include "serial.h"
#lib "libsl.n"
#lib "libsl.s"
extern u16 serbase;     /* where it is. it is $de00: set another one, as $df00,
                           before seropen. with an reu it can not be $df00 */
#endif
