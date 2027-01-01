/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* the registers of a cartridge, whatever it is.
   a cartridge has two pages of them: IO1 is $de00 to $deff, IO2 $df00 to $dfff.
   where its registers are and what they do is in its manual:

     #define CARD (IO1 + 0x20)
     iowrite(CARD + 1, 5);
     if (iowait(CARD, 0x80, 0x80, 60)) ioreadn(CARD + 2, 1, buf, 512);

   $de20 and the rest of the numbers are only an example.

   every read or write here is exactly one on the bus. that matters: reading a
   register can change something. an address outside of the two pages is taken
   as one inside, so nothing here can hit the other chips by mistake.
   other things may live there: an reu at $df00 to $df0a, a swiftlink at $de00
   to $de03, and many cartridges switch memory if you write to $de00 */
#ifndef CARTIOH
#define CARTIOH
#lib "libcart.n"
#lib "libcart.s"
#define IO1 0xde00
#define IO2 0xdf00

/* one register, or two in a row: the low byte is at at, and goes first */
u8 ioread(u16 at);
void iowrite(u16 at, u8 v);
u16 ioreadw(u16 at);
void iowritew(u16 at, u16 v);
/* the same for chips that have the high byte at at. it goes first */
u16 ioreadwb(u16 at);
void iowritewb(u16 at, u16 v);

/* only the bits of mask become those of v. it reads and then writes, so not for
   registers that can only be written */
void iobits(u16 at, u8 mask, u8 v);
/* waits until the bits of mask are those of v, time/60 s at most. 1 = they are,
   0 = it took too long */
u8 iowait(u16 at, u8 mask, u8 v, u8 time);

/* n bytes from and to registers. span = how many registers take turns: 1 is a
   port where all of them go through, 2 a port with 16 bits, and with n itself
   they are simply one after the other. 512 at most */
void ioreadn(u16 at, u16 span, void *buf, u16 n);
void iowriten(u16 at, u16 span, void *buf, u16 n);

/* chips where you write a number to sel, and that register is at data then */
u8 ioreadx(u16 sel, u16 data, u8 number);
void iowritex(u16 sel, u16 data, u8 number, u8 v);

/* is there anything? iofound only reads: 0 = it is a different value all the
   time, as where nothing is connected. a guess: registers can change too, and
   an empty screen can look like something. iotest turns the bits of mask over,
   looks, and puts them back: 1 = they are a register. only for one that you
   know you can write to */
u8 iofound(u16 at);
u8 iotest(u16 at, u8 mask);
#endif
