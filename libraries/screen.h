/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* screen and keyboard */
#ifndef SCREENH
#define SCREENH
#lib "libscr.s"
#define CR 13
void putch(u8 c);               /* one character */
void print(u8 *s);              /* a string */
void puts(u8 *s);               /* a string and return */
void putdec(u16 n);
void putint(s16 n);             /* with a sign */
void putbig(u64 n);             /* any size */
void putsbig(s64 n);            /* any size, with a sign */
void puthex(u16 n);             /* 4 digits */
u8 getkey();                    /* waits for a key */
u8 kbhit();                     /* a key, or 0 */
u8 stopkey();                   /* 1 if run/stop is down */
u8 *gets(u8 *buf, u8 max);      /* a line, up to max characters */
void cls();
void gotoxy(u8 x, u8 y);
u8 wherex();
u8 wherey();
void textcolor(u8 c);
void background(u8 c);
void border(u8 c);
void reverse(u8 on);
void lowercase(u8 on);
/* straight to screen memory, with screen codes */
void putat(u8 x, u8 y, u8 code, u8 color);
void fillrect(u8 x, u8 y, u8 w, u8 h, u8 code, u8 color);
void scrollup(u8 top, u8 bottom);
void quit(u8 n);                /* leave the program */
#endif
