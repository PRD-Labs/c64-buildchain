/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
#overlay 0x9000 "main.i"
#entry dowork
#entry dotitle
extern int shared;
extern char unused;
void say(char *s);
int locala = 10;
int dowork(int n) { say("from overlay a"); return (int) (n * locala) + shared; }
char *dotitle() { return "overlay a"; }
