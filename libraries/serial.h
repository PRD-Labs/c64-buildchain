/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* a serial line: what the two drivers have in common. do not include this one,
   but the one for your hardware. it has the same functions:
     userport.h    the user port: 300 to 2400 baud
     swiftlink.h   a swiftlink, or a turbo232: 300 to 38400 baud
   8 bits, no parity, 1 stop bit.
   before you use the disk: serpause(1). after it: serpause(0). and call serclose
   before the program ends */
#ifndef SERIALH
#define SERIALH
#lib "libser.n"
#lib "libser.s"
/* ---- in the drivers */
u8 seropen(u16 baud);           /* 0 if all is well, 1 = no such speed, 2 = no
                                   swiftlink there */
void serclose();
s16 serget();                   /* a character, or -1 if there is none */
u8 serread(void *buf, u8 n);    /* copies what is there, n at most, and returns how
                                   many that was. for speed */
u8 serput(u8 c);                /* 0, or 1 if it can not go: the other side does not
                                   take it, or so much came in that you have to
                                   read first. then try it again */
u8 sercount();                  /* how many wait to be read. 255 at most */
void serpause(u8 on);           /* 1: the other side is to be quiet. it needs the
                                   rts line for that */
u8 sercarrier();                /* 1 = there is a connection */
void serdtr(u8 on);             /* 0 makes most modems hang up */
u8 sererror();                  /* what went wrong since the last call: */
#define SERLOST 1               /* characters came too fast */
#define SERBAD 2                /* or had errors */
/* ---- for all */
void serputs(u8 *s);
u16 serwrite(void *buf, u16 n); /* returns how many went out */
s16 sergetw(u8 time);           /* waits for a character, time/60 s at most */
void serwait(u8 time);          /* just waits, time/60 s */
u16 serticks();                 /* the clock, in 1/60 s */
/* the line speaks ascii, the c64 petscii */
u8 toascii(u8 c);
u8 topet(u8 c);
#endif
