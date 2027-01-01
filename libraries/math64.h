/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* math with 64 bits, for what the operators do not have */
#ifndef MATH64H
#define MATH64H
#lib "libm64.n"
#lib "libm64.s"
u64 min64(u64 a, u64 b);
u64 max64(u64 a, u64 b);
s64 smin64(s64 a, s64 b);                /* with signs */
s64 smax64(s64 a, s64 b);
u64 abs64(s64 a);
s8 sgn64(s64 a);                        /* -1, 0 or 1 */
u32 sqrt64(u64 n);                      /* rounded down */
u64 gcd64(u64 a, u64 b);
u64 pow64(u64 a, u8 n);                /* a to the power n, low 64 bits */
u64 divmod64(u64 a, u64 b, u64 *rest);  /* both from one division */
#endif
