/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* disk drive. files are numbers from 2 to 14 */
#ifndef DISKH
#define DISKH
#lib "libdisk.s"
#lib "libdir.n"
#lib "libdir.s"
u8 dopen(u8 file, u8 *name, u8 write);      /* 0 if all is well. write: 1 = new
                                               seq file, 0 = read any file */
u8 dopenx(u8 file, u8 device, u8 sa, u8 *name); /* everything explicit */
void dclose(u8 file);
s16 dgetc(u8 file);                         /* -1 at the end */
u8 dputc(u8 file, u8 c);                    /* 0 if all is well */
u16 dread(u8 file, void *buf, u16 n);       /* how many bytes were read */
u16 dwrite(u8 file, void *buf, u16 n);      /* how many were written */
u8 dgetto(u8 file, u8 *buf, u8 max, u8 stop); /* the text before character stop,
                                               max - 1 at most. its length, 255 at
                                               the end of the file */
u8 dgets(u8 file, u8 *buf, u8 max);         /* the same, one line */
u8 dstatus(u8 *buf);                        /* drive message, returns its number */
u8 dcommand(u8 *s);                         /* "s0:name" and so on, returns the status */
u8 dcmd(void *s, u8 n);                      /* the same, n bytes of any value */
u8 dload(u8 *name, void *where);            /* prg file. where 0: its own address */
u8 dsave(u8 *name, void *from, void *to);
u8 device(u8 n);                            /* use drive n. returns the one before */

/* the directory. what is 0 for everything, or a pattern like ":a*".
   ":*=s" is all seq files. on cmd drives "2:*" is partition 2, "=p" the list
   of partitions. 0 if all is well. then read it until there is a 0:
     if (dopendir(2, 0) == 0) { while (dreaddir(2, &d)) puts(d.name); dclose(2); }  */
u8 dopendir(u8 file, u8 *what);
struct dirent {
  u16 blocks;           /* size. free ones for DTFREE */
  u8 type;              /* see below */
  u8 locked;            /* 1 = can not be scratched */
  u8 bad;               /* 1 = was never closed */
  u8 name[17];
  u8 kind[4];           /* the type as text: prg */
};
u8 dreaddir(u8 file, struct dirent *d);
#define DTFREE 1        /* the last line: blocks free */
#define DTHEAD 2        /* the first line: the name of the disk */
#define DTDEL 3
#define DTSEQ 4
#define DTPRG 5
#define DTUSR 6
#define DTREL 7
#define DTCBM 8         /* a partition of the 1581 */
#define DTDIR 9         /* a subdirectory of a cmd drive */
#define DTOTHER 10

/* relative files. records have numbers from 1, and up to 254 bytes. on a
   1541 and 1571 one other file at most can be open at the same time */
u8 dopenrel(u8 file, u8 *name, u8 size);    /* size of a record. 0 = as it is in the
                                               file. 0 if all is well */
s16 drread(u8 file, u16 rec, void *buf, u8 size);  /* -1 = no such record. bytes
                                               after the last that is not 0 are not
                                               counted, but set to 0 in buf. a
                                               record never written starts with 255 */
u8 drwrite(u8 file, u16 rec, void *buf, u8 size);  /* 0 if all is well. the file grows
                                               if it has to */
extern u8 relwait;      /* pause after each access, in 1/60 s. it is 5, as the 1541
                           and 1571 have errors without. can be 0 for others */
#endif
