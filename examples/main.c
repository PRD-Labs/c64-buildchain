/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
#include "screen.h"
#include "reu.h"
#include "disk.h"
#export "main.i"
int shared;
void say(char *s) { print("main says "); puts(s); shared++; }
/* entries of the two overlays, both at $9000 */
int work(int n) = 0x9000;
char *title() = 0x9003;
int main() {
  int i;
  shared = 0;
  if (ovload(1, "ova", 0x9000) || ovload(2, "ovb", 0x9000)) { puts("no overlays"); quit(1); }
  for (i = 0; i < 4; i++) {
    ovuse((u8) (1 + (i & 1)));
    print(title()); putch(' '); putint(work(i + 5)); putch(CR);
  }
  putint(shared); putch(CR);
  return 0;
}
