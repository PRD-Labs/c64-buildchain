/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* tests a drive: files, directory, relative files. it writes the files
   cc-test1 and cc-test2, and removes them. needs 130 free blocks */
#include "screen.h"
#include "strings.h"
#include "disk.h"
#define NREC 9
struct dirent d;
u8 b[254];
u8 z[256];
u8 size;
u16 bad;
u16 list[NREC] = {1, 2, 13, 14, 256, 269, 3328, 3341, 300};

void check(u8 *what, s16 got, s16 want) {
  if (got == want) { putch('.'); return; }
  bad++;
  putch(CR);
  print(what);
  print(": got ");
  putint(got);
  print(", not ");
  putint(want);
  putch(CR);
}
/* what belongs in a record: some end in zeros, some have returns */
void fill(u16 rec) {
  u8 i;
  for (i = 0; i < size; i++) b[i] = (u8)(rec * 7) ^ i;
  if (rec & 1) b[(u8)(size - 1)] = 0;
  else b[(u8)(size - 1)] = 13;
}
s16 differs() {
  u8 i;
  for (i = 0; i < size; i++) if (b[i] != z[i]) return i;
  return -1;
}
void rel(u8 n, u8 count) {
  u8 i;
  size = n;
  print("\nrelative file, records of ");
  putdec(size);
  putch(CR);
  check("open", dopenrel(3, "cc-test1", size), 0);
  for (i = 0; i < count; i++) {
    fill(list[i]);
    check("write", drwrite(3, list[i], b, size), 0);
  }
  for (i = 0; i < count; i++) {
    fill(list[i]);
    check("read", drread(3, list[i], z, size) >= 0, 1);
    check("contents", differs(), -1);
  }
  check("no such record", drread(3, 20000, z, size), -1);
  check("too long", drwrite(3, 2, b, size + 1), 51);
  /* a file next to it */
  check("2nd file", dopen(4, "cc-test2", 1), 0);
  check("2nd write", (int)dwrite(4, "one\ntwo\n\nend", 12), 12);
  fill(13);
  drread(3, 13, z, size);
  check("both", differs(), -1);
  dclose(4);
  dclose(3);
  check("open again", dopenrel(3, "cc-test1", 0), 0);
  fill(14);
  drread(3, 14, z, size);
  check("contents again", differs(), -1);
  dclose(3);
  check("wrong size", dopenrel(3, "cc-test1", size + 1), 50);
  check("lines", dopen(2, "cc-test2", 0), 0);
  check("line 1", dgets(2, z, 80), 3);
  check("line 2", dgets(2, z, 80), 3);
  check("line 3", dgets(2, z, 80), 0);
  check("line 4", dgets(2, z, 80), 3);
  check("end", dgets(2, z, 80), 255);
  dclose(2);
  check("scratch", dcommand("s0:cc-test1,cc-test2"), 1);
}
int main() {
  u16 files;
  u8 seen;
  u8 n;
  print("drive (8-30)? ");
  gets(z, 3);
  n = (u8)atou(z);
  device(n);
  /* a reset. the message has the version */
  if (dopenx(15, n, 15, "ui")) { puts("no such drive"); return 1; }
  z[0] = 0;
  dgets(15, z, 80);
  puts(z);
  dclose(15);
  check("test file", dopen(2, "cc-test1", 0), 62);
  if (bad) { puts("not this disk, or no disk"); dclose(2); return 1; }
  files = 0;
  if (dopendir(2, 0) == 0) {
    while (dreaddir(2, &d)) {
      files++;
      if (d.type == DTHEAD) { print("disk "); puts(d.name); }
      if (d.type == DTFREE) { putdec(d.blocks); puts(" blocks free"); }
      if (d.type == DTOTHER) { print("unknown type "); puts(d.kind); }
    }
  }
  else check("directory", 1, 0);
  dclose(2);
  putdec(files - 2);
  puts(" files");
  rel(45, 6);
  rel(13, 6);
  rel(8, NREC);
  /* the directory with a pattern */
  check("make", dopen(2, "cc-test2", 1), 0);
  dputc(2, 'x');
  dclose(2);
  seen = 0;
  check("dir", dopendir(2, ":cc-test*"), 0);
  while (dreaddir(2, &d)) if (strcmp(d.name, "cc-test2") == 0) seen = d.type;
  dclose(2);
  check("in the directory", seen, DTSEQ);
  dcommand("s0:cc-test2");
  putch(CR);
  putdec(bad);
  puts(" errors. all done");
  return bad != 0;
}
