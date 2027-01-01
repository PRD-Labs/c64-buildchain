/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* an example for cartio.h: look at the registers of a cartridge, and change
   them. all numbers are hexadecimal:
     de20       shows the 8 registers from $de20
     de20 5f    writes $5f there
     return     ends it
   to read a register can already do something. see the cartridge's manual */
#include "screen.h"
#include "cartio.h"
u8 line[16];
u8 pos;
u8 digits[] = "0123456789abcdef";

/* the next number of the line. 0xffff if there is none */
u16 hex() {
  u16 v;
  u8 c;
  u8 n;
  v = 0;
  n = 0;
  while (line[pos] == ' ') pos++;
  while (1) {
    c = line[pos];
    if (c >= '0' && c <= '9') c -= '0';
    else if (c >= 'a' && c <= 'f') c -= 'a' - 10;
    else break;
    v = (v << 4) | c;
    pos++;
    n++;
  }
  return n ? v : 0xffff;
}
int main() {
  u16 at;
  u16 v;
  u8 i;
  while (1) {
    print("\n: ");
    gets(line, 12);
    putch(CR);
    if (line[0] == 0) return 0;
    pos = 0;
    at = hex();
    v = hex();
    if (at < IO1 || at > 0xdfff) { puts("de00 to dfff"); continue; }
    if (v != 0xffff) { iowrite(at, (u8)v); continue; }
    puthex(at);
    for (i = 0; i < 8 && at + i <= 0xdfff; i++) {
      putch(' ');
      v = ioread(at + i);
      putch(digits[v >> 4]);
      putch(digits[v & 15]);
    }
  }
}
