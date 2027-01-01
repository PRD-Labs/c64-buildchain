/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* strings and characters. a string ends with a 0.
   lower case letters are 65 to 90, capitals 193 to 218 or 97 to 122 */
#ifndef STRINGSH
#define STRINGSH
#lib "libstr.n"
#lib "libstr.s"
/* one character: 1 or 0 */
u8 isdigit(u8 c);
u8 isxdigit(u8 c);
u8 islower(u8 c);
u8 isupper(u8 c);
u8 isalpha(u8 c);
u8 isalnum(u8 c);
u8 isspace(u8 c);                       /* space, shift space, return, tab */
u8 isprint(u8 c);
u8 tolower(u8 c);
u8 toupper(u8 c);
u8 scrcode(u8 c);                       /* to a screen code, for putat */
/* length and copying. there has to be room. they return to */
u16 strlen(u8 *s);
u8 *strcpy(u8 *to, u8 *from);
u8 *strcat(u8 *to, u8 *from);           /* add to the end */
u8 *strmid(u8 *to, u8 *from, u16 start, u16 n); /* n characters. the first is 0 */
/* safe copying: size is that of to. 1 if something was cut off */
u8 strlcpy(u8 *to, u8 *from, u16 size);
u8 strlcat(u8 *to, u8 *from, u16 size);
/* comparing: -1 if a comes first, 0 if equal, 1 */
s8 strcmp(u8 *a, u8 *b);
s8 strncmp(u8 *a, u8 *b, u16 n);        /* the first n only */
s8 stricmp(u8 *a, u8 *b);               /* small and capital letters are equal */
/* searching: a pointer to the place, or 0 */
u8 *strchr(u8 *s, u8 c);
u8 *strrchr(u8 *s, u8 c);               /* the last one */
u8 *strstr(u8 *s, u8 *what);
u16 strspn(u8 *s, u8 *set);             /* how many at the start are in set */
u16 strcspn(u8 *s, u8 *set);            /* and how many are not */
u8 *strtok(u8 *s, u8 *set);             /* next word. first s, then 0. changes s */
/* changing a string where it is. they return s */
u8 *strlwr(u8 *s);
u8 *strupr(u8 *s);
u8 *strrev(u8 *s);
u8 *strtrim(u8 *s);                     /* spaces off both ends */
u8 *strpad(u8 *s, u16 width);           /* spaces at the end */
/* numbers to text. they return to */
u8 *utoa(u16 n, u8 *to);                /* 6 bytes */
u8 *itoa(s16 n, u8 *to);                /* 7 */
u8 *ultoa(u64 n, u8 *to);               /* 21 */
u8 *ltoa(s64 n, u8 *to);                /* 21 */
u8 *htoa(u64 n, u8 *to, u8 digits);     /* hex, digits + 1 */
/* text to numbers. spaces first are fine, it ends at what is no digit */
u16 atou(u8 *s);
s16 atoi(u8 *s);
u64 atoul(u8 *s);
s64 atol(u8 *s);
u8 strnum(u8 *s, u64 *n);               /* 123 $7b 0x7b %1111011. returns how many
                                           characters, 0 = no number or too big */
/* memory */
s8 memcmp(void *a, void *b, u16 n);
void *memchr(void *a, u8 c, u16 n);
#endif
