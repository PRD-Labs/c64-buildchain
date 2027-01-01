/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* math with 32 bits, for what the operators do not have */
#ifndef MATH32H
#define MATH32H
#lib "libm32.n"
#lib "libm32.s"
u32 min32(u32 a, u32 b);
u32 max32(u32 a, u32 b);
s32 smin32(s32 a, s32 b);                /* with signs */
s32 smax32(s32 a, s32 b);
u32 abs32(s32 a);
s8 sgn32(s32 a);                        /* -1, 0 or 1 */
u16 sqrt32(u32 n);                      /* rounded down */
u32 gcd32(u32 a, u32 b);
u32 pow32(u32 a, u8 n);                /* a to the power n, low 32 bits */
u32 divmod32(u32 a, u32 b, u32 *rest);  /* both from one division */
u32 muldiv32(u32 a, u32 b, u32 c);         /* a * b / c. a * b may be bigger */
#endif
