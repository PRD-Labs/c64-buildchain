/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* what tape.h and turbo.h have in common. they include it, you need not.
   nothing here or there uses the tape routines of the kernal: they work with
   jiffydos, which has none */
#ifndef TAPEIOH
#define TAPEIOH
#lib "libtio.n"
#lib "libtio.s"

/* what the tape functions return */
#define TAPEOK 0
#define TAPEPLAY 1              /* no key of the recorder is pressed */
#define TAPESTOP 2              /* run/stop was pressed, or the recorder's stop */
#define TAPEBAD 3               /* read errors */
#define TAPEBIG 4               /* more than max bytes: nothing was loaded */
#define TAPEEND 5               /* the end of tape mark */
#define TAPEARG 6               /* that can not be saved */

struct tapehead {
  u8 type;                      /* 1 program, 3 the same but always to its own
                                   address, 4 a file of data */
  u16 from;
  u16 to;                       /* the byte after the last one */
  u8 name[17];
};
extern struct tapehead tapeh;   /* the last one that was found */

u8 tapebutton();                /* 1 = play, or another key, is pressed */

/* for the two libraries */
extern u8 tperr;
extern u8 tpio;
extern u8 tpsp;
void tpopen();
void tpclose();
void tpread();
void tpwrite();
u8 tpname(u8 *want);
void tphead(u8 *b);
void tpmake(u8 *b, u8 *name, u16 from, u16 to);
#endif
