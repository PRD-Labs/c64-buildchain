/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
#include "screen.h"
#include "reu.h"
#define N 5
struct pt { int x; char tag; int v[3]; struct pt *next; };
struct pt a, b, arr[4];
int g = 7; char msg[] = "abc\n\"q\\"; int tab[N] = {1, 2, -3, 0x1234}; char *names[] = {"one", "two", "three"};
char *gp = "ptr";
unsigned u; char c; int n; int *ip;
int bad;
void show(u8 id, s32 got, s32 want) { bad++; print("bad "); putdec(id); putch(' '); putsbig(got); putch(' '); putsbig(want); putch(CR); }
void ck(u8 id, s16 got, s16 want) { if (got != want) show(id, got, want); }
void cku(u8 id, u16 got, u16 want) { if (got != want) show(id, got, want); }
u16 len(char *s) { char *p; p = s; while (*p) p++; return p - s; }
int three(int x, char y, int z) { return (s16) (x * 100) + (s16) (y * 10) + z; }
int side; int hit(int v) { side++; return v; }
int even(int n); int odd(int n) { if (n == 0) return 0; return even(n - 1); }
int even(int n) { if (n == 0) return 1; return odd(n - 1); }
int ack(int m, int n) { if (m == 0) return n + 1; if (n == 0) return ack(m - 1, 1); return ack(m - 1, ack(m, n - 1)); }
int sw(int v) { int r; r = 0; switch (v) { case 1: r = 10; break; case 'a': r = 20; case -5: r = r + 1; break; default: r = 99; } return r; }
int asmadd(int p, int q) {
#asm
 lda {p}
 clc
 adc {q}
 sta {p}
 lda {p}+1
 adc {q}+1
 sta {p}+1
#endasm
  return p;
}
void plotc(int x) = 0xffd2;
int main() {
  int i, j; char d; int loc[6]; char *s; unsigned w; struct pt *q;
  ck(1, g, 7); cku(2, len(msg), 7); ck(3, msg[3], 13); ck(4, tab[2], -3); ck(5, tab[4], 0); cku(6, len(names[2]), 5); cku(7, len(gp), 3);
  ck(8, 7 * -6, -42); i = -100; j = 7; ck(9, i / j, -14); ck(10, i % j, -2); ck(11, (int) (i * j), -700); ck(12, i - j, -107); ck(13, i >> 2, -25); ck(14, j << 5, 224);
  w = 50000;
  cku(15, w / 3, 16666);
  ck(16, w % 7, 6);
  ck(17, w > 40000u, 1);
  cku(18, w >> 1, 25000);
  ck(19, i < j, 1);
  ck(20, i > j, 0);
  ck(21, i <= -100, 1);
  ck(22, j >= 8, 0);
  ck(23, -1 < 1, 1);
  ck(24, w < 5, 0);
  c = 250;
  cku(25, (u16) c + 10, 260); c = c + 10;
  ck(26, c, 4); d = 'x';
  ck(27, d == 'x', 1);
  ck(28, d < 'y', 1);
  ck(29, d > 'w', 1);
  ck(30, d <= 'w', 0); c = 'x';
  ck(31, c == d, 1);
  ck(32, c != d, 0);
  ck(33, c > d, 0);
  ck(34, c >= d, 1);
  ck(35, three(1, 2, 3), 123); ck(36, three(three(0, 0, 1), (char) three(0, 0, 2), hit(3)), 123); ck(37, 1 + 2 * 3 - 4 / 2, 5); ck(38, (int) ((1 + 2) * (i + 103)), 9);
  side = 0;
  ck(39, hit(0) && hit(1), 0);
  ck(40, side, 1);
  ck(41, hit(1) || hit(1), 1);
  ck(42, side, 2);
  ck(43, !(i < 0 && j > 0), 0);
  ck(44, !i, 0);
  ck(45, !(i < 0) || j == 7, 1);
  ck(46, (i > 0 || j > 0) && (j < 0 || g == 7), 1);
  for (i = 0; i < 6; i++) loc[i] = (int) (i * i);
  ck(47, loc[5] + loc[2], 29); i = 3; loc[i++] = 50;
  ck(48, i, 4);
  ck(49, loc[3], 50); loc[i] += 5;
  ck(50, loc[4], 21); loc[--i] -= 8;
  ck(51, loc[3], 42);
  ck(52, loc[i]++, 42);
  ck(53, loc[i], 43);
  ck(54, ++loc[i], 44);
  s = msg; ck(55, *s++, 'a'); ck(56, *s, 'b'); cku(57, s - msg, 1); *s = 'z'; ck(58, msg[1], 'z'); s += 2; ck(59, *(s - 1), 'c'); ck(60, s[-3], 'a');
  a.x = 5; a.tag = 't'; a.v[2] = 9; a.next = &b; b.x = 77; q = &a;
  ck(61, q->next->x, 77); q->next->v[1] = 12;
  ck(62, b.v[1], 12);
  ck(63, a.v[2] + q->x, 14);
  ck(64, sizeof(struct pt), 11); i = 2; arr[i].x = 6; arr[i].v[i] = 8; q = arr + 2;
  ck(65, q->x + q->v[2], 14);
  cku(66, q - arr, 2); arr[i].tag = 3; arr[i].tag++;
  ck(67, arr[2].tag, 4);
  ip = tab; ip++;
  ck(68, *ip, 2);
  ck(69, *(ip + 2), 0x1234);
  ck(70, ip[1] < 0 ? 1 : 2, 1); i = 0; while (1) { if (i == 5) break; i++; if (i == 2) continue; j = i; } ck(71, j, 5); do i--; while (i > 2);
  ck(72, i, 2);
  ck(73, sw(1), 10); ck(74, sw('a'), 21); ck(75, sw(-5), 1); ck(76, sw(9), 99); ck(77, even(10), 1); ck(78, odd(7), 1); ck(79, ack(2, 3), 9); ck(80, asmadd(1000, 234), 1234);
  cku(81, 0xf0f0 & 0xff00, 0xf000); w = 0x0ff0;
  ck(82, w & 0xff, 0xf0);
  cku(83, w | 1, 0x0ff1);
  cku(84, w ^ 0xffff, 0xf00f);
  cku(85, ~w, 0xf00f);
  cku(86, 5 - w, 61461);
  ck(87, 100 / i, 50); c = 3; tab[c] = 5;
  ck(88, tab[3], 5); c <<= 2;
  ck(89, c, 12); w >>= 4;
  cku(90, w, 255); i = j = 4;
  ck(91, i + j, 8); c = 200; c = (u8) (c * 2);
  ck(92, c, 144);
  ck(93, (char) 0x1234, 0x34); c--;
  ck(94, c, 143);
  ck(95, -(s16) c, -143);
  ck(96, i == 4 ? c > 100 : 0, 1);
  ck(97, sizeof(tab), 10);
  cku(98, w = 5, 5);
  ck(99, (i = 3, i + 1), 4);
  s = msg; i = 1; ck(100, s[i], 'z'); ck(101, names[i][0], 't'); c = 1; ck(102, names[c][2], 'o'); ck(103, *names[0], 'o');
  putint(bad); print(" bad\n"); plotc('!'); putch(CR);
  return 0;
}
