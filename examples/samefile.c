/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* are two files the same? for checking that a program made anew is the one
   there was */
#include "screen.h"
#include "disk.h"

u8 a[128];
u8 b[128];
u8 na[17];
u8 nb[17];

/* 1 = something is different */
u8 compare() {
  u32 n;
  u16 x;
  u16 y;
  u8 i;
  n = 0;
  do {
    x = dread(2, a, 128);
    y = dread(3, b, 128);
    for (i = 0; i < 128; i++) {
      if (i >= x || i >= y) break;
      if (a[i] != b[i]) { print("different at byte "); putbig((u32)(n + i)); putch(CR); return 1; }
    }
    if (x != y) { puts("one is longer"); return 1; }
    n = (u32)(n + x);
  } while (x == 128);
  print("the same: ");
  putbig(n);
  puts(" bytes");
  return 0;
}
int main() {
  u8 r;
  print("first file: ");
  gets(na, 16);
  print("second file: ");
  gets(nb, 16);
  r = 1;
  if (dopen(2, na, 0) || dopen(3, nb, 0)) puts("cannot open them");
  else r = compare();
  /* or the drive has no room for the next file */
  dclose(3);
  dclose(2);
  return r;
}
