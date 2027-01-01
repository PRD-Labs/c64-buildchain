/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* the bare lines of the user port, for hardware of your own. for a modem there
   is userport.h. do not use both in
   one program: they are the same lines.

     uropen(0x0f);              lines 0 to 3 are outputs, 4 to 7 inputs
     urset(2, 1);               line 2 high
     if (urget(7)) ...          is line 7 high?
     urclose();

   the lines are numbers. 0 to 7 are the data lines pb0 to pb7. 8 is pa2. a line
   that is an input, with nothing connected, is 1 */
#ifndef USERRAWH
#define USERRAWH
#lib "libraw.n"
#lib "libraw.s"
#define PA2 8

/* first and last. outs has a bit for each data line, 1 = output. outputs are
   high at first. pa2 is an output, and high. urclose makes all of them inputs
   again, but pa2: the c64 has it that way. for ursend and urrecv: uropen(0) */
void uropen(u8 outs);
void urclose();

/* all 8 data lines at once */
void urwrite(u8 v);
u8 urread();
/* one line, 0 to 8 */
void urpin(u8 line, u8 out);    /* 1 = output, 0 = input */
void urset(u8 line, u8 on);
u8 urget(u8 line);

/* flag2: did it go from high to low since the last time you asked? */
u8 uredge();
/* waits for that, time/60 s at most. 1 = it did, 0 = it did not */
u8 uredgew(u8 time);

/* whole blocks, a byte at a time, each one with a sign from the other side. pc2
   says that a byte is there or was taken, flag2 is where the other side says
   so. two c64s need pb0 to pb7, ground, and pc2 to flag2 both ways. they take
   care of the directions, and the lines are inputs afterwards. time is how long
   to wait for each byte. they return how many went over: fewer than n if the
   other side did not answer in time */
u16 ursend(void *buf, u16 n, u8 time);
u16 urrecv(void *buf, u16 n, u8 time);
/* 1: ursend makes pa2 low for a moment instead, for each byte. most printer
   cables want that */
extern u8 urstrobe;

/* bytes one bit after the other, by the chip itself: data on sp2, clock on
   cnt2, the highest bit first. a bit takes 2 * (urspeed + 1) cycles. for
   shift registers and the like. in: the clock comes from the other side.
   returns -1 if there is no byte in time/60 s */
extern u16 urspeed;
void urshout(u8 v);
s16 urshin(u8 time);

/* counts what comes in on cnt2: each time it goes from low to high */
void urcount0();                /* start, from 0 */
u16 urcount();
#endif
