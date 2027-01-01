/* Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later */
#include "screen.h"
#include "reu.h"
#define BIG 5000000000
#define NEG -70000
#define OCT 0777
#define HX 0xffffffffffffffff
enum { E0, E1, E9 = 9, E10, EM = -1, EZ };
u16 bad;
void cku(u8 id, u64 got, u64 want) { if (got != want) { bad++; putdec(id); print(" got "); putbig(got); putch(CR); } }
void cks(u8 id, s64 got, s64 want) { if (got != want) { bad++; putdec(id); print(" got "); putsbig(got); putch(CR); } }
struct in { u8 a; u32 b; };
struct mix { u8 tag; u16 w; s8 v[3]; u8 *name; struct in i; s64 q; u8 txt[4]; };
struct mix one = {1, 500, {-1, -2}, "first", {7, 100000}, -5, "ab"};
struct mix many[] = {{1, 2, {3, 4, 5}, "x\n", {6, 7}, 8, "abc"}, {11, 12}, 21, 22, 23, 24, 25, "flat", 26, 27, 28, "z"};
u8 *words[4] = {"zero", "one"};
s8 neg[] = {-1, -128, 127};
u32 wides[] = {1, 70000, 0xffffffff};
u16 target; u16 *where = &target; u8 *text = (u8 *) many;
struct in si[3];
u8 g8; u16 g16; u32 g32; u64 g64; s8 h8; s16 h16; s32 h32; s64 h64;
int n1() { static int k; k = k + 1; return k; }
int n2() { static int k = 5; k = k + 1; return k; }
u8 n3(u8 i) { static u8 t[] = {4, 5, 6}; static u8 *s = "hey"; t[i]++; return t[i] + (*s - 'h'); }
u32 mixargs(u8 a, u32 b, u16 c, u64 d) { return b + c + a + (u32) d; }
u16 last16(u64 a, s8 b, u16 c) { if (b != -3) return 0; return (u16) (a >> 32) + c; }
s64 one64(s64 x) { return -x; }
u32 fact(u32 n) { if (n < 2) return 1; return (u32) (n * fact(n - 1)); }
u8 sw(u32 x) { switch ((u16) x) { case 60000: return 1; case 0: return 2; } return 3; }
u8 sws(s8 x) { switch (x) { case -1: return 1; case -128: return 2; case 5: return 3; default: return 4; } }
u8 side; u8 bump() { side++; return side; }
int main() {
  u8 a; u8 b; u8 i; u16 w; u32 d; u64 q; s8 s; s16 t; s32 sd; u8 arr[4]; u32 *p; u8 *c; struct mix *m; u32 da[3]; u64 *qp;
  cku(1, 50000 / 3, 16666); cku(2, BIG, 5000000000); cks(3, NEG, -70000); cku(4, OCT, 511); cku(5, 010, 8); cku(6, HX, 18446744073709551615);
  cku(7, E10, 10); cks(8, EM, -1); cks(9, EZ, 0);
  n1(); cks(10, n1(), 2); n2(); cks(11, n2(), 7); n3(1); cku(12, n3(1), 7); cku(13, n3(2), 7);
  m = &one;
  cku(20, m->tag, 1); cku(21, m->w, 500); cks(22, m->v[1], -2); cks(23, m->v[2], 0); cku(24, m->name[4], 't'); cku(25, m->i.b, 100000); cks(26, m->q, -5);
  cku(27, m->txt[1], 'b'); cku(28, m->txt[3], 0);
  m = many; cku(30, many[0].name[1], 13); cku(31, many[1].w, 12); cku(32, many[1].i.b, 0); cku(33, many[2].tag, 21); cku(34, many[2].name[0], 'f');
  cks(35, many[2].q, 28); cku(36, many[2].txt[0], 'z'); cku(37, sizeof(struct mix), 25); cku(38, sizeof(many), 75);
  cku(39, words[1][2], 'e'); cku(40, words[2] == 0, 1); cks(41, neg[1], -128); cku(42, wides[2], 4294967295); cku(43, wides[1], 70000); *where = 99;
  cku(44, target, 99); cku(45, *text, 1);
  a = 200; b = 100; w = a * b; cku(50, w, 20000);
  a = a + b; if (carry) i = 1; else i = 0; cku(51, i, 1); cku(52, a, 44);
  a = 5; a = a - 10; i = carry; cku(53, i, 1); a -= 1; i = carry; cku(54, i, 0);
  s = 100; s = s + 100; i = overflow; cku(55, i, 1); s = 100; s -= 1; i = overflow; cku(56, i, 0);
  w = 65535; w += 1; i = !carry; cku(57, i, 0);
  d = 0xffffffff; d += 1; i = carry; cku(58, i, 1); d -= 1; i = carry; cku(59, i, 1);
  q = HX; q *= 2; i = carry; cku(60, i, 1); arr[1] = 250; i = 1; arr[i] += 10; b = carry; cku(61, b, 1); cku(62, arr[1], 4);
  sd = 0x7fffffff; sd += 1; i = overflow; cku(63, i, 1);
  /* conversions */
  s = -5; t = s; cks(70, t, -5); sd = s; cks(71, sd, -5); cks(72, s, -5); a = 250; t = a; cks(73, t, 250); sd = a; cks(74, sd, 250); w = 40000; sd = w;
  cks(75, sd, 40000); sd = -40000; cks(76, sd, -40000);
  cku(77, (u16) s, 65531); cku(78, (u8) sd, 192); cku(79, (u16) sd, 25536); cks(80, (s8) 200, -56); d = (u32) s; cku(81, d, 4294967291);
  cku(82, (u64) s, 18446744073709551611); q = 0x123456789abcdef0; cku(83, (u8) q, 0xf0); cku(84, (u16) q, 0xdef0); cku(85, (u32) q, 0x9abcdef0);
  cku(86, (u8) (q >> 56), 0x12);
  a = q & 0x7f; cku(87, a, 0x70); a = (u8) (w % 10) + '0'; cku(88, a, '0'); a = w >> 8; cku(89, a, 156);
  /* arguments and results */
  cku(90, mixargs(1, 100000, 1000, 5000000000), 100000 + 1001 + 705032704); cku(91, last16(0x500000000, -3, 7), 12); cks(92, one64(-9000000000), 9000000000);
  cku(93, fact(12), 479001600); cku(94, (u64) 1 + mixargs(1, mixargs(1, 2, 3, 4), 1, 1) + 1, 15);
  cku(95, sw(60000), 1); cku(96, sw(65536), 2); cku(97, sws(-1), 1); cku(98, sws(-128), 2); cku(99, sws(6), 4); cku(100, sws(5), 3);
  /* ++ and so on */
  d = 0xffff; cku(110, d++, 65535); cku(111, d, 65536); cku(112, --d, 65535); d++; d++; cku(113, d, 65537); p = &d; cku(114, (*p)--, 65537); cku(115, ++*p, 65537);
  da[0] = 10; da[1] = 20; da[2] = 30; p = da; cku(116, *p++, 10); cku(117, *p, 20); p += 1; cku(118, *p, 30); cku(119, p - da, 2); i = 2; cku(120, da[i]--, 30);
  cku(121, da[i], 29);
  q = 0; q--; cku(122, q, HX); arr[2] = 7; i = 2; arr[i]++; cku(123, arr[i]++, 8); cku(124, ++arr[i], 10); cku(125, *&arr[i], 10); c = &arr[i]; cku(126, *c, 10);
  sd = 0; sd--; cks(127, sd, -1); h8 = 0; h8--; cks(128, h8--, -1); cks(129, h8, -2);
  /* ? and logic */
  s = i ? 1 : -1; cks(130, s, 1); i = 0; s = i ? 1 : -1; cks(131, s, -1); d = i ? 1 : 70000; cku(132, d, 70000); i = 1; d = i ? 1 : 70000; cku(133, d, 1);
  d = i ? g8 : g32; a = 77; g32 = 88888; cku(134, i ? a : g32, 77); i = 0; cku(135, i ? a : g32, 88888); i = 1; cks(136, i ? s : sd, -1);
  cku(137, d != 0 && g32, 0); g32 = 0x10000; cku(138, g32 ? 5 : 6, 5); if (g32) i = 9; cku(139, i, 9); i = !g32; cku(140, i, 0); g64 = 0x100000000000000;
  cku(141, !!g64, 1); s = (s8) ((i == 0) + (a > 5)); cks(142, s, 2);
  c = i ? "yes" : "no"; cku(143, *c, 'n'); c = i ? c : 0; cku(144, c == 0, 1);
  /* shifts, ~ and masks */
  g8 = 1; g16 = (u16) g8 << 12; cku(150, g16, 4096); g8 <<= 3; cku(151, g8, 8); g32 = 1; g32 <<= 20; cku(152, g32, 1048576); g32 >>= 4; cku(153, g32, 65536);
  h64 = -4000000000; h64 >>= 2; cks(154, h64, -1000000000); g16 = 0xffff; g16 &= ~15; cku(155, g16, 0xfff0); g16 = ~g16; cku(156, g16, 15);
  cku(157, (u8) ~g8, 0xf7); g64 = ~g64; cku(158, g64 >> 60, 15); 
  /* pushing */
  d = 100000; q = 5; cku(160, d * (q + d), 10000500000); cku(161, (u32) ((d + 1) - (d - (bump() + d))), 100002);
   cku(162, (u32) (7 - (d / 50000)), 5); cku(163, 1000000 / (u32) (d + 0), 10); cku(164, (u8) (1 << (g8 >> 2)), 4);
  w = 300; a = 7; cku(165, (u32) ((w - 1) * 2 + a), 605); cku(166, (u16) (w - 1) / a, 42); cku(167, a * (u8) (a + 1), 56); cks(168, h8 * (s8) (h8 - 1), 6); cku(169, (u16) (w * w), 24464);
  cku(170, (u16) (w * 300), 24464); cku(171, w * w, 90000);
  si[2].b = 123456; si[2].a = 1; i = 2; cku(180, si[i].b, 123456); si[i].b += si[i].a; cku(181, si[i].b, 123457); si[i].b = (u32) (si[i].b * 0) + 5; cku(182, si[2].b, 5);
  qp = &g64; *qp = 5; *qp += 6; cku(183, g64, 11); *qp = *qp * *qp; cku(184, g64, 121); q = d = w = 5; cku(185, q + d + w, 15);
  i = 0; while (g64) { g64 >>= 1; i++; } cku(186, i, 7); for (d = 0; d < 3; d++) i++; cku(187, i, 10);
  arr[0] = 1; arr[1] = 2; i = 0; arr[(u16) i + 1] = arr[i]; cku(188, arr[1], 1); i = 1; arr[i] = arr[i] + bump(); cku(189, arr[1], 3); arr[i] = (3, 9);
  cku(190, arr[1], 9);
  putbig(0); putch(' '); putbig(HX); putch(' '); putsbig(-9223372036854775808); putch(' '); putbig(100); putch(CR);
  putdec(bad); puts(" bad"); return 0;
}
