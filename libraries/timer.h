/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* time and random numbers. */
#ifndef TIMERH
#define TIMERH
#lib "libtimer.n"
#lib "libtimer.s"

u8 ispal();                     /* 1 = 50 pictures a second, 0 = 60 (ntsc) */

/* since the c64 was turned on, in 1/60 s. it stands still while tapes run, and
   loses a little when disks do */
u32 jiffies();
void waitms(u16 ms);            /* waits, 1/1000 s. exact to 1 or 2 % */

/* the clock of the cia chip. it follows the mains, and nothing in the c64 can
   make it slow. clkopen finds out if that has 50 or 60 cycles, which takes half
   a second. nothing remembers the time when the power is off */
struct clock {
  u8 hour;                      /* 0 to 23 */
  u8 min;
  u8 sec;
  u8 tenth;
};
void clkopen();
void clkset(u8 hour, u8 min, u8 sec);
void clkget(struct clock *t);

/* a stopwatch, in cycles of the processor: 985248 a second for pal, 1022727 for
   ntsc. up to 70 minutes. it uses both timers of cia 2: not together with a
   modem at the user port, or a tape */
void swstart();
u32 swread();

/* random numbers. rndstart begins somewhere by chance, rndseed always with the
   same ones. call one of them first */
void rndstart();
void rndseed(u16 seed);
u8 rnd8();                      /* 0 to 255 */
u16 rnd16();
u16 rndto(u16 n);               /* 0 to n - 1 */
#endif
