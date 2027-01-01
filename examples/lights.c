/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* an example for userraw.h: a light that runs along 7 leds at lines 0 to 6. a
   switch from line 7 to ground turns it around. any key ends it */
#include "screen.h"
#include "userraw.h"

int main() {
  s8 i;
  uropen(0x7f);
  i = 0;
  while (kbhit() == 0) {
    urwrite((u8)1 << (u8)i);
    uredgew(6);                 /* 1/10 s, as long as flag2 is not used */
    if (urget(7)) { if (++i > 6) i = 0; }
    else if (--i < 0) i = 6;
  }
  urclose();
  return 0;
}
