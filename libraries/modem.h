/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* modems with the hayes commands (at...), and those for wifi that act like one.
   include userport.h or swiftlink.h too, and call seropen first */
#ifndef MODEMH
#define MODEMH
#include "serial.h"
#lib "libmodem.n"
#lib "libmodem.s"
/* what a modem says */
#define MDOK 0
#define MDCONNECT 1
#define MDRING 2                /* somebody calls: use mdanswer */
#define MDNOCARRIER 3
#define MDERROR 4
#define MDNODIAL 6              /* no dial tone */
#define MDBUSY 7
#define MDNOANSWER 8
#define MDNOTHING 254           /* nothing so far */
#define MDTIMEOUT 255
extern u8 mdline[41];           /* the last line it sent, as "connect 2400" */
u8 mdinit();                    /* is there a modem? MDOK if so */
u8 mdcmd(u8 *s, u8 seconds);    /* sends at and s, waits for the answer */
u8 mddial(u8 *number, u8 seconds);      /* 60 is a good time. also "host:port" */
u8 mdanswer(u8 seconds);
u8 mdhangup();                  /* MDOK if it worked */
u8 mdpoll();                    /* did it say something? does not wait. use it
                                   to wait for MDRING or for a key */
u8 mdresult(u8 seconds);        /* waits for it */
#endif
