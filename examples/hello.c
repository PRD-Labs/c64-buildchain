/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
#include "screen.h"
int fib(int n) {
  if (n < 2) return n;
  return fib(n - 1) + fib(n - 2);
}
int main() {
  int i;
  print("hello\n");
  for (i = 0; i < 12; i++) { putint(fib(i)); putch(' '); }
  putch(CR);
  return 0;
}
