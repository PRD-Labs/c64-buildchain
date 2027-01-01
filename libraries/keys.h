/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* all keys at once, as many as are held down.

     keyscan();
     if (keydown(KEYA)) ...             while it is held
     if (keynew(KEYSPACE)) ...          once each time it goes down

   the c64 can not tell some groups of three keys from four: if three of them are
   at the corners of a square in its 8 * 8 wires, the fourth seems to be pressed
   too. shift, control and c= are good partners for any others. restore is not
   among the keys, and a joystick in port 1 can look like keys */
#ifndef KEYSH
#define KEYSH
#lib "libkeys.n"
#lib "libkeys.s"
void keyscan();                 /* looks at all of them */
u8 keydown(u8 key);
u8 keynew(u8 key);
u8 keyany();                    /* 1 if there is any. shift counts too */
u8 keyfirst();                  /* the number of one that is down, or 255 */
/* 0: the kernal does not collect what is typed any more, so that it does not
   show up later. 1 = again */
void keykernal(u8 on);
#define KEYDEL 0
#define KEYRETURN 1
#define KEYRIGHT 2
#define KEYF7 3
#define KEYF1 4
#define KEYF3 5
#define KEYF5 6
#define KEYDOWN 7
#define KEY3 8
#define KEYW 9
#define KEYA 10
#define KEY4 11
#define KEYZ 12
#define KEYS 13
#define KEYE 14
#define KEYLSHIFT 15
#define KEY5 16
#define KEYR 17
#define KEYD 18
#define KEY6 19
#define KEYC 20
#define KEYF 21
#define KEYT 22
#define KEYX 23
#define KEY7 24
#define KEYY 25
#define KEYG 26
#define KEY8 27
#define KEYB 28
#define KEYH 29
#define KEYU 30
#define KEYV 31
#define KEY9 32
#define KEYI 33
#define KEYJ 34
#define KEY0 35
#define KEYM 36
#define KEYK 37
#define KEYO 38
#define KEYN 39
#define KEYPLUS 40
#define KEYP 41
#define KEYL 42
#define KEYMINUS 43
#define KEYPERIOD 44
#define KEYCOLON 45
#define KEYAT 46
#define KEYCOMMA 47
#define KEYPOUND 48
#define KEYSTAR 49
#define KEYSEMICOLON 50
#define KEYHOME 51
#define KEYRSHIFT 52
#define KEYEQUAL 53
#define KEYUPARROW 54
#define KEYSLASH 55
#define KEY1 56
#define KEYLEFTARROW 57
#define KEYCTRL 58
#define KEY2 59
#define KEYSPACE 60
#define KEYCBM 61
#define KEYQ 62
#define KEYSTOP 63
#endif
