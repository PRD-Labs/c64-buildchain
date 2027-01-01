/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* math with 8 bits, for what the operators do not have */
#ifndef MATH8H
#define MATH8H
#lib "libm8.n"
#lib "libm8.s"
u8 min8(u8 a, u8 b);
u8 max8(u8 a, u8 b);
s8 smin8(s8 a, s8 b);                /* with signs */
s8 smax8(s8 a, s8 b);
u8 abs8(s8 a);
s8 sgn8(s8 a);                        /* -1, 0 or 1 */
u8 sqrt8(u8 n);                      /* rounded down */
u8 gcd8(u8 a, u8 b);
u8 pow8(u8 a, u8 n);                /* a to the power n, low 8 bits */
u8 divmod8(u8 a, u8 b, u8 *rest);  /* both from one division */
u8 muldiv8(u8 a, u8 b, u8 c);         /* a * b / c. a * b may be bigger */
#endif
