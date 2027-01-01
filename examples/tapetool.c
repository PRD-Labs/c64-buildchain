/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
/* an example for the tape libraries, and the tool to go with them: programs from
   disk to tape and back. works with jiffydos, as nothing here uses the kernal's
   tape routines */
#include "screen.h"
#include "disk.h"
#include "tapeboot.h"
#define MAX 32000
u8 buf[MAX];
u8 name[17];
u8 status[41];
u16 addr;
u16 size;

void say(u8 e) {
  if (e == TAPEOK) puts("ok");
  else if (e == TAPEPLAY) puts("no key pressed on the recorder");
  else if (e == TAPESTOP) puts("stopped");
  else if (e == TAPEBAD) puts("read error");
  else if (e == TAPEBIG) puts("too big");
  else if (e == TAPEEND) puts("end of tape");
  else puts("can not do that");
}
/* 0 = go on */
u8 press(u8 *what) {
  print("press ");
  print(what);
  puts(" on tape");
  while (tapebutton() == 0) if (stopkey()) return 1;
  return 0;
}
void ask() {
  print("name: ");
  gets(name, 16);
  putch(CR);
}
/* what the drive says. 1 = an error */
u8 drive() {
  if (dstatus(status) == 0) return 0;
  puts(status);
  return 1;
}
u8 fromdisk() {
  u8 h[2];
  if (dopenx(2, 8, 2, name)) { puts("disk error"); return 1; }
  if (drive()) { dclose(2); return 1; }
  size = 0;
  if (dread(2, h, 2) == 2) size = dread(2, buf, MAX);
  dclose(2);
  if (size == 0) { puts("empty"); return 1; }
  if (size == MAX) { puts("too big"); return 1; }
  addr = ((u16)h[1] << 8) | h[0];
  return 0;
}
void todisk() {
  u8 h[2];
  u8 bad;
  h[0] = (u8)tapeh.from;
  h[1] = (u8)(tapeh.from >> 8);
  size = tapeh.to - tapeh.from;
  if (dopenx(2, 8, 1, tapeh.name)) { puts("disk error"); return; }
  bad = drive();
  if (bad == 0) bad = dwrite(2, h, 2) != 2 || dwrite(2, buf, size) != size;
  dclose(2);
  if (bad || drive()) puts("not saved");
  else puts("saved");
}
void found() {
  print(tapeh.name);
  print("  ");
  puthex(tapeh.from);
  putch('-');
  puthex(tapeh.to);
  putch(CR);
}
int main() {
  u8 k;
  u8 e;
  while (1) {
    puts("\ndisk to tape: 1 normal 2 turbo\n 3 turbo, starts by itself");
    puts("tape to disk: 4 normal 5 turbo");
    puts("what is on it: 6 normal 7 turbo");
    puts("8 end");
    k = getkey();
    if (k == '8') return 0;
    if (k < '1' || k > '7') continue;
    if (k < '6') ask();
    if (k <= '3') {
      if (fromdisk()) continue;
      if (press("record and play")) continue;
      if (k == '1') e = tapesave(name, buf, size, addr);
      else if (k == '2') e = tusave(name, buf, size, addr);
      else e = tapeboot(name, buf, size, addr, addr == 0x801 ? 0 : addr);
      say(e);
      continue;
    }
    if (press("play")) continue;
    if (k <= '5') {
      e = k == '4' ? tapeload(name, buf, MAX) : tuload(name, buf, MAX);
      if (e == TAPEOK) { found(); todisk(); }
      else say(e);
    }
    else {
      while (1) {
        e = k == '6' ? tapenext() : tunext();
        if (e) break;
        found();
      }
      say(e);
    }
  }
}
