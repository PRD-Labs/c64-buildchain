/* Copyright (C) 2026 PRD Labs
   SPDX-License-Identifier: GPL-3.0-or-later WITH GCC-exception-3.1 */
/* prd labs cc library: sets of variables, in the reu or in spare memory */
#library "libshunt.n" r
#include "shunt.h"

struct shrec {
  u8 set;
  u8 chips;
  u8 *mem;
  u16 n;
  u32 at;               /* where copy 0 is. the others follow it */
};
struct shrec shrecs[SHRANGES];
u8 shcopies[SHSETS + 1];        /* of set 1 to 16 */
u32 shused[SHSETS + 1];         /* a bit for each copy that was put */
u8 shnsets = 0;
u8 shnrecs = 0;
u8 shkind = 0;
u8 *shspare = 0;
u32 shpos = 0;                  /* the next free byte, and the last one + 1 */
u32 shend = 0;

/* cmd: 0 to the reu, 1 from it, 2 both */
void shdma(u8 cmd, u8 *mem, u16 at, u8 bank, u16 n, u8 chips) {
#asm
 ioin
 lda {mem}
 sta reuclo
 lda {mem}+1
 sta reuclo+1
 lda {at}
 sta reurlo
 lda {at}+1
 sta reurlo+1
 lda {bank}
 sta reubnk
 lda {n}
 sta reullo
 lda {n}+1
 sta reullo+1
 lda #0
 sta reuimr
 sta reuacr
 lda {cmd}
 ora #$90
 .ifdef allram
 ldx {chips}
 bne shnow
 and #$ef ;it starts at the write to $ff00,
 sta reucmd ;when all ram can be seen
 ioout
 lda $ff00
 sta $ff00
 jmp shdone
shnow sta reucmd
 ioout
shdone
 .else
 sta reucmd
 .endif
#endasm
}
/* the same with spare memory, byte by byte: the chips have to be there for one
   side, and must not for the other */
void shcopy(u8 cmd, u8 *mem, u8 *to, u16 n, u8 chips) {
#asm
 lda {mem}
 sta shc1+1
 sta shc4+1
 lda {mem}+1
 sta shc1+2
 sta shc4+2
 lda {to}
 sta shc2+1
 sta shc3+1
 lda {to}+1
 sta shc2+2
 sta shc3+2
 ldx #0
 ldy {n}
 beq shc6
 inc {n}+1
shc6
 .ifdef allram
 lda {chips}
 beq shc1
 ioin
 .endif
shc1 lda $ffff,x
 sta shcm
 ioout
shc2 lda $ffff,x
 sta shct
 lda {cmd}
 cmp #1
 beq shc5
 lda shcm
shc3 sta $ffff,x
 lda {cmd}
 beq shc7
shc5
 .ifdef allram
 lda {chips}
 beq shcx
 ioin
 .endif
shcx lda shct
shc4 sta $ffff,x
 ioout
shc7 inx
 bne shc8
 inc shc1+2
 inc shc2+2
 inc shc3+2
 inc shc4+2
shc8 dey
 bne shc6
 dec {n}+1
 bne shc6
 jmp shc9
shcm .byte 0
shct .byte 0
shc9
#endasm
}
u8 shinit(u8 bank, void *spare, u16 size) {
  u8 n;
  shnsets = shnrecs = shkind = 0;
  shpos = shend = 0;
  n = reubanks();
  if (n > bank) {
    shpos = (u32)bank << 16;
    shend = (u32)n << 16;
    shkind = SHREU;
  }
  else if (size) {
    shspare = spare;
    shend = size;
    shkind = SHRAM;
  }
  return shkind;
}
u8 shnew(u8 copies) {
  if (shkind == 0 || shnsets == SHSETS || copies == 0 || copies > 32) return 0;
  shnsets++;
  shcopies[shnsets] = copies;
  shused[shnsets] = 0;
  return shnsets;
}
u8 shnot(u8 set) {
  return set == 0 || set > shnsets;
}
u8 shrec1(u8 set, u8 *mem, u16 n, u8 chips) {
  struct shrec *r;
  u32 all;
  if (shnot(set) || n == 0 || shnrecs == SHRANGES) return 1;
  if (shused[set]) return 1;
  all = n * shcopies[set];
  if (all > shend - shpos) return 1;
  r = &shrecs[shnrecs++];
  r->set = set;
  r->chips = chips;
  r->mem = mem;
  r->n = n;
  r->at = shpos;
  shpos += all;
  return 0;
}
u8 shadd(u8 set, void *mem, u16 n) {
  return shrec1(set, mem, n, 0);
}
u8 shrange(u8 set, u16 from, u16 to) {
  if (to < from) return 1;
  return shrec1(set, (u8 *)from, (u16)(to - from + 1), 0);
}
u8 shchips(u8 set, u16 at, u16 n) {
  if (at < 0xd000 || at > 0xdfff || n > 0xe000 - at) return 1;
  return shrec1(set, (u8 *)at, n, 1);
}
u8 shmove(u8 cmd, u8 set, u8 copy) {
  struct shrec *r;
  u8 i;
  u32 at;
  u16 low;
  u16 first;
  u32 bit;
  if (shnot(set) || copy >= shcopies[set]) return 1;
  bit = (u32)1 << copy;
  if (cmd && (shused[set] & bit) == 0) return 1;
  shused[set] |= bit;
  r = shrecs;
  for (i = 0; i < shnrecs; i++) {
    if (r->set == set) {
      at = r->at + r->n * copy;
      low = (u16)at;
      if (shkind == SHRAM) shcopy(cmd, r->mem, shspare + low, r->n, r->chips);
      else {
        /* a range can go over the end of a bank. the reu itself may not */
        first = (u16)(0 - low);
        if (low == 0 || first >= r->n) shdma(cmd, r->mem, low, (u8)(at >> 16), r->n, r->chips);
        else {
          shdma(cmd, r->mem, low, (u8)(at >> 16), first, r->chips);
          shdma(cmd, r->mem + first, 0, (u8)((at >> 16) + 1), r->n - first, r->chips);
        }
      }
    }
    r++;
  }
  return 0;
}
u8 shput(u8 set, u8 copy) {
  return shmove(0, set, copy);
}
u8 shget(u8 set, u8 copy) {
  return shmove(1, set, copy);
}
u8 shswap(u8 set, u8 copy) {
  return shmove(2, set, copy);
}
u32 shfree() {
  return shend - shpos;
}
