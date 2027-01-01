/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: the strings library */
#library "libstr.n" c
#include "strings.h"

/* ---------------------------------------- characters */
u8 isdigit(u8 c) {
  return c >= '0' && c <= '9';
}
u8 islower(u8 c) {
  return c >= 65 && c <= 90;
}
u8 isupper(u8 c) {
  return c >= 193 && c <= 218 || c >= 97 && c <= 122;
}
u8 isalpha(u8 c) {
  return islower(c) || isupper(c);
}
u8 isalnum(u8 c) {
  return isdigit(c) || isalpha(c);
}
u8 isspace(u8 c) {
  return c == 32 || c == 160 || c == 13 || c == 141 || c == 9;
}
u8 isprint(u8 c) {
  return (c & 127) > 31;
}
u8 tolower(u8 c) {
  if (c >= 193 && c <= 218) return c - 128;
  if (c >= 97 && c <= 122) return c - 32;
  return c;
}
u8 toupper(u8 c) {
  if (islower(c)) return c + 128;
  return c;
}
u8 isxdigit(u8 c) {
  c = tolower(c);
  return isdigit(c) || c >= 65 && c <= 70;
}
u8 scrcode(u8 c) {
  if (c == 255) return 94;
  if (c < 32) return c + 128;           /* control codes: reversed */
  if (c < 64) return c;
  if (c < 96) return c - 64;
  if (c < 128) return c - 32;
  if (c < 160) return c + 64;
  if (c < 192) return c - 64;
  return c - 128;
}

/* ---------------------------------------- copying */
u16 strlen(u8 *s) {
  u8 *p;
  p = s;
  while (*p) p++;
  return p - s;
}
u8 *strcpy(u8 *to, u8 *from) {
  u8 *p;
  p = to;
  while (*p++ = *from++) ;
  return to;
}
u8 *strcat(u8 *to, u8 *from) {
  strcpy(to + strlen(to), from);
  return to;
}
u8 strlcpy(u8 *to, u8 *from, u16 size) {
  if (size == 0) return 1;
  while (--size) {
    if ((*to++ = *from++) == 0) return 0;
  }
  *to = 0;
  return *from != 0;
}
u8 strlcat(u8 *to, u8 *from, u16 size) {
  while (size) {
    if (*to == 0) return strlcpy(to, from, size);
    to++;
    size--;
  }
  return 1;
}
u8 *strmid(u8 *to, u8 *from, u16 start, u16 n) {
  u8 *p;
  p = to;
  while (start) {
    if (*from == 0) break;
    from++;
    start--;
  }
  while (n) {
    if (*from == 0) break;
    *p++ = *from++;
    n--;
  }
  *p = 0;
  return to;
}

/* ---------------------------------------- comparing */
s8 strcmp(u8 *a, u8 *b) {
  u8 c;
  u8 d;
  do {
    c = *a++;
    d = *b++;
    if (c != d) return c < d ? -1 : 1;
  } while (c);
  return 0;
}
s8 strncmp(u8 *a, u8 *b, u16 n) {
  u8 c;
  u8 d;
  while (n) {
    c = *a++;
    d = *b++;
    if (c != d) return c < d ? -1 : 1;
    if (c == 0) break;
    n--;
  }
  return 0;
}
s8 stricmp(u8 *a, u8 *b) {
  u8 c;
  u8 d;
  do {
    c = tolower(*a++);
    d = tolower(*b++);
    if (c != d) return c < d ? -1 : 1;
  } while (c);
  return 0;
}
s8 memcmp(void *a, void *b, u16 n) {
  u8 *p;
  u8 *q;
  u8 c;
  u8 d;
  p = a;
  q = b;
  while (n) {
    c = *p++;
    d = *q++;
    if (c != d) return c < d ? -1 : 1;
    n--;
  }
  return 0;
}

/* ---------------------------------------- searching */
u8 *strchr(u8 *s, u8 c) {
  while (*s != c) {
    if (*s == 0) return 0;
    s++;
  }
  return s;
}
u8 *strrchr(u8 *s, u8 c) {
  u8 *p;
  p = 0;
  while (1) {
    if (*s == c) p = s;
    if (*s == 0) return p;
    s++;
  }
}
void *memchr(void *a, u8 c, u16 n) {
  u8 *p;
  p = a;
  while (n) {
    if (*p == c) return p;
    p++;
    n--;
  }
  return 0;
}
u8 *strstr(u8 *s, u8 *what) {
  u16 n;
  n = strlen(what);
  while (strncmp(s, what, n)) {
    if (*s == 0) return 0;
    s++;
  }
  return s;
}
u16 strspn(u8 *s, u8 *set) {
  u16 n;
  n = 0;
  while (*s) {
    if (strchr(set, *s) == 0) break;
    s++;
    n++;
  }
  return n;
}
u16 strcspn(u8 *s, u8 *set) {
  u16 n;
  n = 0;
  while (*s) {
    if (strchr(set, *s)) break;
    s++;
    n++;
  }
  return n;
}
u8 *strtok(u8 *s, u8 *set) {
  static u8 *at;
  if (s == 0) s = at;
  if (s == 0) return 0;
  s += strspn(s, set);
  at = 0;
  if (*s == 0) return 0;
  at = s + strcspn(s, set);
  if (*at) { *at = 0; at++; }
  else at = 0;
  return s;
}

/* ---------------------------------------- changing */
u8 *strlwr(u8 *s) {
  u8 *p;
  p = s;
  while (*p) { *p = tolower(*p); p++; }
  return s;
}
u8 *strupr(u8 *s) {
  u8 *p;
  p = s;
  while (*p) { *p = toupper(*p); p++; }
  return s;
}
u8 *strrev(u8 *s) {
  u8 *a;
  u8 *b;
  u8 c;
  a = s;
  b = s + strlen(s);
  while (a < b) {
    b--;
    c = *a;
    *a++ = *b;
    *b = c;
  }
  return s;
}
u8 *strtrim(u8 *s) {
  u8 *p;
  p = s;
  while (isspace(*p)) p++;
  if (p != s) strcpy(s, p);
  p = s + strlen(s);
  while (p != s) {
    p--;
    if (isspace(*p) == 0) return s;
    *p = 0;
  }
  return s;
}
u8 *strpad(u8 *s, u16 width) {
  u16 n;
  u8 *p;
  n = strlen(s);
  p = s + n;
  while (n < width) { *p++ = ' '; n++; }
  *p = 0;
  return s;
}

/* ---------------------------------------- numbers */
u8 *utoa(u16 n, u8 *to) {
  u8 t[6];
  u8 i;
  i = 5;
  t[5] = 0;
  do {
    i--;
    t[i] = (u8)(n % 10) + '0';
    n /= 10;
  } while (n);
  return strcpy(to, t + i);
}
u8 *itoa(s16 n, u8 *to) {
  if (n >= 0) return utoa((u16)n, to);
  *to = '-';
  utoa((u16)-n, to + 1);
  return to;
}
u8 *ultoa(u64 n, u8 *to) {
  u8 t[21];
  u8 i;
  i = 20;
  t[20] = 0;
  do {
    i--;
    t[i] = (u8)(n % 10) + '0';
    n /= 10;
  } while (n);
  return strcpy(to, t + i);
}
u8 *ltoa(s64 n, u8 *to) {
  if (n >= 0) return ultoa((u64)n, to);
  *to = '-';
  ultoa((u64)-n, to + 1);
  return to;
}
u8 *htoa(u64 n, u8 *to, u8 digits) {
  u8 *p;
  u8 d;
  p = to + digits;
  *p = 0;
  while (p != to) {
    p--;
    d = (u8)n & 15;
    n >>= 4;
    *p = d > 9 ? d + 55 : d + '0';
  }
  return to;
}
u16 atou(u8 *s) {
  u16 n;
  n = 0;
  while (isspace(*s)) s++;
  while (isdigit(*s)) n = (u16)(n * 10) + (u8)(*s++ - '0');
  return n;
}
s16 atoi(u8 *s) {
  while (isspace(*s)) s++;
  if (*s == '-') return -(s16)atou(s + 1);
  if (*s == '+') s++;
  return (s16)atou(s);
}
u64 atoul(u8 *s) {
  u64 n;
  n = 0;
  while (isspace(*s)) s++;
  while (isdigit(*s)) n = n * 10 + (u8)(*s++ - '0');
  return n;
}
s64 atol(u8 *s) {
  while (isspace(*s)) s++;
  if (*s == '-') return -(s64)atoul(s + 1);
  if (*s == '+') s++;
  return (s64)atoul(s);
}
u8 strnum(u8 *s, u64 *n) {
  u8 i;
  u8 first;
  u8 base;
  u8 d;
  u64 v;
  u64 max;
  i = 0;
  while (isspace(s[i])) i++;
  base = 10;
  max = 1844674407370955161;
  if (s[i] == '$') { base = 16; i++; }
  else if (s[i] == '%') { base = 2; i++; }
  else if (s[i] == '0') {
    i++;
    if (tolower(s[i]) == 'x') { base = 16; i++; }
    else i--;
  }
  if (base == 16) max = 0x0fffffffffffffff;
  if (base == 2) max = 0x7fffffffffffffff;
  first = i;
  v = 0;
  while (1) {
    d = tolower(s[i]);
    if (d >= 65) { d -= 55; if (d < 10) d = 255; }
    else d -= '0';
    if (d >= base) break;
    if (v > max) return 0;
    v = v * base;
    v += d;
    if (carry) return 0;
    i++;
  }
  if (i == first) return 0;
  *n = v;
  return i;
}
