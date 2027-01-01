/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: serial lines, what does not depend on the hardware */
#library "libser.n" o
#include "serial.h"

void serputs(u8 *s) {
  while (*s) serput(*s++);
}
u16 serwrite(void *buf, u16 n) {
  u8 *p;
  u16 k;
  p = buf;
  k = 0;
  while (k < n) {
    if (serput(*p++)) break;
    k++;
  }
  return k;
}
u16 serticks() {
  u8 h;
  u8 l;
  do {
    h = *(u8 *)0xa1;
    l = *(u8 *)0xa2;
  } while (h != *(u8 *)0xa1);
  return ((u16)h << 8) | l;
}
void serwait(u8 time) {
  u16 t;
  t = serticks();
  while (serticks() - t < time) ;
}
s16 sergetw(u8 time) {
  u16 t;
  s16 c;
  t = serticks();
  do {
    c = serget();
    if (c >= 0) return c;
  } while (serticks() - t < time);
  return -1;
}
u8 toascii(u8 c) {
  if (c >= 65 && c <= 90) return c + 32;
  if (c >= 193 && c <= 218) return c - 128;
  if (c >= 97 && c <= 122) return c - 32;
  if (c == 20) return 8;                /* delete */
  if (c == 164) return 95;              /* _ */
  return c;
}
u8 topet(u8 c) {
  c &= 127;
  if (c >= 97 && c <= 122) return c - 32;
  if (c >= 65 && c <= 90) return c + 128;
  if (c == 8 || c == 127) return 20;
  if (c == 95) return 164;
  return c;
}
