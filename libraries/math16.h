/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* math with 16 bits, for what the operators do not have */
#ifndef MATH16H
#define MATH16H
#lib "libm16.n"
#lib "libm16.s"
u16 min16(u16 a, u16 b);
u16 max16(u16 a, u16 b);
s16 smin16(s16 a, s16 b);                /* with signs */
s16 smax16(s16 a, s16 b);
u16 abs16(s16 a);
s8 sgn16(s16 a);                        /* -1, 0 or 1 */
u8 sqrt16(u16 n);                      /* rounded down */
u16 gcd16(u16 a, u16 b);
u16 pow16(u16 a, u8 n);                /* a to the power n, low 16 bits */
u16 divmod16(u16 a, u16 b, u16 *rest);  /* both from one division */
u16 muldiv16(u16 a, u16 b, u16 c);         /* a * b / c. a * b may be bigger */
#endif
