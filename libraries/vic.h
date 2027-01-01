/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* room for graphics: the vic chip moves to the last 16K of memory, most of which
   is hidden from programs, so this costs a program only 1K. sprite.h, charset.h
   and bitmap.h all build on it, and can be used together. they call gfxopen
   themselves. not in programs with #allram: that uses the same memory.

     $c800   the screen, or the colors of a bitmap. programs have to end below
     $d000   32 shapes for sprites
     $d800   the characters
     $e000   the bitmap, or 127 more shapes

   text output goes on as before, but lowercase() does not: see chrom in
   charset.h. call gfxclose before the program ends */
#ifndef VICH
#define VICH
#lib "libvic.n"
#lib "libvic.s"
#define GFXSCREEN 0xc800
#define GFXSHAPES 0xd000
#define GFXCHARS 0xd800
#define GFXBITMAP 0xe000

/* 0 if all is well, 1 = the program is too long. more than once does no harm */
u8 gfxopen();
void gfxclose();
/* the hidden memory: from and to it */
void gfxcopy(u16 to, void *from, u16 n);
void gfxread(void *to, u16 from, u16 n);
void gfxfill(u16 to, u8 v, u16 n);
/* text or bitmap. sprite.h and so on do it for you */
extern u8 gfxbits;
void gfxmode();
/* the character set of the rom to $d800. 1 = with lower case */
void gfxrom(u8 lower);
#endif
