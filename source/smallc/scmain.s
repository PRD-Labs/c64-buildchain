; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; prd labs small c, in masm assembly. it
; writes assembly for masm, and is there to
; make the first cc: smallc cc.c, then masm.
; the comments are the same in c. masm
; builds it from this file
allram .set 1
 .include "crt.s"
 .include "scmacs.i"
 .include "scdefs.i"
; tables with their values
ztsize .byte 1,1,1,2,2,4,4,8,8
zhlet .text "brdq",0
zhname .text "addsubandoraxorucmurccmprcmmulmlwsmwmucmscudvumddivmodshlusrshrnegnot",0
zprec .byte 0,10,10,10,9,9,8,8,7,7,7,7,6,6,5,4
 .byte 3,2,1
 .include "scout.s"
 .include "scin.s"
 .include "scconst.s"
 .include "scval.s"
 .include "scval2.s"
 .include "scexpr.s"
 .include "scdecl.s"
 .include "scstat.s"
 .include "scend.s"
; what the libraries are to put in
uputch .set 1
uprint .set 1
uputdec .set 1
uputbig .set 1
ugets .set 1
uquit .set 1
udopen .set 1
udclose .set 1
udread .set 1
udwrite .set 1
nbmlw .set 1
nbshl .set 1
nmath8 .set 1
nradd .set 1
nrsub .set 1
nrxor .set 1
nrucm .set 1
nrurc .set 1
nrcmp .set 1
nrmul .set 1
nrudv .set 1
nrumd .set 1
nmath16 .set 1
ndadd .set 1
nmath32 .set 1
nqadd .set 1
nqsub .set 1
nqand .set 1
nqora .set 1
nqxor .set 1
nqucm .set 1
nqurc .set 1
nqmuc .set 1
nqudv .set 1
nqumd .set 1
nqshl .set 1
nqusr .set 1
nqnot .set 1
nmath64 .set 1
nwide .set 1
 .include "libdir.n"
 .include "libdir.n"
 .include "libscr.s"
 .include "libdisk.s"
 .include "libdir.s"
 .ifdef nmath8
 .include "math8.s"
 .endif
 .include "math16.s"
 .ifdef nwide
 .include "wide.s"
 .endif
 .ifdef nmath32
 .include "math32.s"
 .endif
 .ifdef nmath64
 .include "math64.s"
 .endif
 .include "scvars.i"
