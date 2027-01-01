/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
#include "screen.h"
#include "disk.h"
#include "reu.h"
char buf[300]; char buf2[310]; int bad;
void ck(u8 id, s32 got, s32 want) { if (got != want) { bad++;
  print("bad "); putdec(id); putch(' '); putsbig(got); putch(' '); putsbig(want); putch(CR); } }
int main() {
  int i; int n; char *p;
  puts("libraries"); putint(-1234); putch(' '); puthex(0xbeef); putch(CR);
  gotoxy(5, 10);
  print("x");
  ck(1, wherex(), 6);
  ck(2, wherey(), 10); gotoxy(0, 4);
  fillrect(30, 2, 4, 3, 1, 2); putat(39, 24, 2, 7);
  ck(3, *(char *) (0x400 + 2 * 40 + 30), 1);
  ck(4, *(char *) (0x400 + 4 * 40 + 33), 1);
  ck(5, *(char *) (0x400 + 5 * 40 + 33) != 1, 1);
  ck(6, *(char *) 0x7e7, 2);
  for (i = 0; i < 300; i++) buf[i] = (u8) i;
  ck(10, dopen(2, "data", 1), 0);
  ck(11, dwrite(2, buf, 300), 300);
  dputc(2, 'z');
  dclose(2);
  ck(12, dopen(2, "data", 1), 63);
  dstatus(buf2);
  ck(13, dopen(2, "data", 0), 0);
  memfill(buf2, 0, 300);
  ck(14, dread(2, buf2, 290), 290);
  ck(15, dread(2, buf2 + 290, 100), 11);
  ck(16, dread(2, buf2, 5), 0);
  ck(17, dgetc(2), -1);
  dclose(2);
  n = 0;
  for (i = 0; i < 300; i++) if (buf[i] != buf2[i]) n++;
  ck(18, n, 0);
  ck(19, dopen(3, "nofile", 0), 62);
  ck(20, dcommand("s0:data"), 1);
  ck(21, dopen(2, "data", 0), 62);
  ck(22, dopen(2, "data", 1), 0);
  for (p = "hi there"; *p; p++) dputc(2, *p);
  dclose(2);
  dopen(2, "data", 0);
  n = 0; while ((i = dgetc(2)) != -1) n += i;
  dclose(2);
  ck(23, n, 'h' + 'i' + 32 + 't' + 'h' + 'e' + 'r' + 'e');
  memmove(buf + 1, buf, 299);
  ck(30, buf[299], (298 & 255));
  ck(31, buf[1], 0);
  memmove(buf, buf + 1, 299);
  ck(32, buf[298], 298 & 255);
  ck(33, buf[0], 0);
  n = reubanks();
  print("banks "); putint(n); putch(CR);
  if (n) { memfill(buf, 7, 300); reuput(buf, 1000, 1, 300);
  memfill(buf, 0, 300); reuget(buf, 1100, 1, 10);
  ck(40, buf[9], 7);
  ck(41, buf[10], 0); buf2[0] = 99; reuswap(buf2, 1000, 1, 1);
  ck(42, buf2[0], 7); reuget(buf, 1000, 1, 1);
  ck(43, buf[0], 99); }
  ck(50, dsave("prog", buf, buf + 20), 0); buf2[3] = 1;
  ck(51, dload("prog", buf2), 0);
  ck(52, buf2[3], buf[3]);
  ck(53, dload("none", 0) != 0, 1);
  print("name? "); gets(buf, 10);
  print(buf); putch(CR);
  ck(60, buf[3], 'n');
  putint(bad); puts(" bad"); quit(3);
}
