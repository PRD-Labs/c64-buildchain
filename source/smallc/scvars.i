; Copyright (C) 2026 PRD Labs
; SPDX-License-Identifier: GPL-3.0-or-later
; cc: variables. nothing here goes into the
; program file
; the large tables, under the roms
 .var khigh
ahigh .ds 0
zpool .ds kpool
zsname .ds 2*kmaxsym
zsnext .ds 2*kmaxsym
zsclass .ds kmaxsym
zsflag .ds kmaxsym
zstype .ds kmaxsym
zsval .ds 2*kmaxsym
zsdim .ds 2*kmaxsym
zsns .ds kmaxsym
thigh .ds 0
; the others, after the program
eand
 .var eand
zhused .ds 92
zpoolp .ds 2
zhash .ds 128
znsym .ds 2
zfsym .ds 2*kmaxfn
zfsize .ds 2*kmaxfn
zfmark .ds kmaxfn
zfpar .ds 2*kmaxfn ;types of the arguments start here
znfn .ds 1
zptype .ds kmaxpar
znpar .ds 2
zecall .ds kmaxedge
zedest .ds kmaxedge
znedge .ds 2
zfedge .ds 2 ;where those of this function start
zcval .ds 2*kmaxcase
zclab .ds 2*kmaxcase
zncase .ds 1
zssize .ds 64 ;struct sizes
znstruct .ds 1
zline .ds 256 ;source line, 0 at the end
zlp .ds 2
zlineno .ds 2
zibuf .ds 254 ;file buffers
zip .ds 1
zin .ds 1
zobuf .ds 254
zop .ds 1
znout .ds 4 ;bytes written
zfiles .ds 68 ;four names of 17
zflines .ds 8
zdepth .ds 1
zskipping .ds 1 ;depth of false #ifdef
zlibs .ds 2*kmaxlib ;library files, in the pool
znlib .ds 1
zerrors .ds 1
zovl .ds 2 ;overlay: address, or 0
zlibn .ds 2 ;compiling a library: the name of its second file, in the pool
zislib .ds 1
zallram .ds 1
zallmath .ds 1 ;overlays may need any of it
zwide .ds 1 ;32 or 64 bit values are used
zpf .ds 1 ;letter in our labels,
zpf2 .ds 1 ;or two of them
ztok .ds 1
ztokv .ds 1 ;operator of  op=
ztnum .ds 8 ;number and its sign
ztneg .ds 1
zname .ds 24
zsbuf .ds 202
zslen .ds 1
zvk .ds 1 ;current value: kind, type,
zvt .ds 1
zvv .ds 2 ;offset, label or branch
zvs .ds 2 ;symbol
zcv .ds 8 ;constant, two's complement
zcneg .ds 1 ;1 = below 0
znote .ds 1
zpend .ds 1 ;left operand still to be pushed
zvctx .ds 1 ;value will not be used
zarr .ds 2 ;it is an array with so many elements, or 0
zmute .ds 1 ;in sizeof: no output
zlcv .ds 8 ;the same of a left operand
zlneg .ds 1
zlnote .ds 1
zwant .ds 1 ;size asked for by a cast
zmulm .ds 1 ;product: 0 all, 1 low part, 2 low and carry
zcflag .ds 1 ;1, 2: carry, not carry; 3, 4: overflow in v, c
zen .ds 2 ;number for e()
zcurfn .ds 1
zrtype .ds 1
zframe .ds 2
zmaxframe .ds 2
zlabel .ds 2
zbrk .ds 2
zcont .ds 2
zdeflab .ds 2
zswt .ds 1
zhidx .ds 1
zisext .ds 1
zisstat .ds 1
zisasm .ds 1
zdefining .ds 1 ;inside a #define: stop at the line end
; variables of the functions: function, x, name.
; each function has its own, in this order
;
fixchxc .ds 2
;
tocharxc .ds 2
;
ocxc .ds 2
;
osxs .ds 2
;
onxn .ds 2
;
onlxn .ds 2
;
olabxn .ds 2
;
onamexn .ds 2
onamexc .ds 1
;
flushpxp .ds 1
;
exs .ds 2
exc .ds 1
;
e1xs .ds 2
e1xn .ds 2
;
jumpxn .ds 2
;
placexn .ds 2
;
cwordsxn .ds 2
cwordsxp .ds 2
;
errorxs .ds 2
;
fatalxs .ds 2
;
sizeoftxt .ds 2
;
tnamext .ds 2
;
badtypesxa .ds 2
badtypesxb .ds 2
badtypesxs .ds 2
;
rdlinexc .ds 2
rdlinexn .ds 2
;
streqxa .ds 2
streqxb .ds 2
;
strcpxd .ds 2
strcpxs .ds 2
;
isalxc .ds 2
;
isnumxc .ds 2
;
getnamexn .ds 1
getnamexc .ds 1
;
getfilexq .ds 1
;
findxns .ds 2
findxh .ds 1
findxi .ds 2
findxp .ds 2
;
savexs .ds 2
savexp .ds 2
;
addxclass .ds 2
addxtype .ds 2
addxval .ds 2
addxns .ds 2
;
forgetxn .ds 2
forgetxh .ds 1
;
setconxs .ds 2
;
getconxs .ds 2
;
rawasmxc .ds 1
;
directivexs .ds 2
;
nextlinexi .ds 2
;
escapexc .ds 1
;
twoxc .ds 2
twoxt .ds 2
;
operxn .ds 2
;
numberxb .ds 1
numberxc .ds 1
numberxd .ds 1
numberxw .ds 2
;
nextxc .ds 1
nextxd .ds 2
;
acceptxt .ds 2
;
needxt .ds 2
;
truncxt .ds 2
truncxp .ds 2
truncxn .ds 1
;
cfitsxt .ds 2
cfitsxp .ds 2
cfitsxn .ds 1
cfitsxi .ds 1
;
litxt .ds 2
litxs .ds 1
;
swapvxv .ds 8
swapvxn .ds 1
;
fitsinxa .ds 2
fitsinxb .ds 2
;
checkxt .ds 2
;
foldxo .ds 2
foldxa .ds 8
foldxb .ds 8
foldxn .ds 1
foldxm .ds 1
foldxbad .ds 1
;
textoutxi .ds 1
textoutxq .ds 1
textoutxc .ds 1
textoutxn .ds 1
;
zrowxz .ds 2
;
mathxz .ds 2
mathxh .ds 2
mathxr .ds 1
mathxi .ds 1
;
pcodext .ds 2
pcodexz .ds 1
;
loadcxz .ds 2
;
loadxk .ds 1
loadxz .ds 1
;
convaccxf .ds 2
convaccxt .ds 2
convaccxa .ds 1
convaccxb .ds 1
convaccxs .ds 1
;
convxt .ds 2
convxf .ds 1
convxa .ds 2
convxb .ds 2
;
truthxk .ds 1
truthxz .ds 1
;
branchxb .ds 2
;
ifalsexl .ds 2
;
iftruexl .ds 2
;
falsetoxl .ds 2
falsetoxm .ds 2
falsetoxn .ds 2
;
scalexn .ds 2
;
joinxk .ds 2
joinxt .ds 2
joinxa .ds 1
;
ptrsxo .ds 2
ptrsxt .ds 2
ptrsxz .ds 2
;
routinexo .ds 2
routinexs .ds 2
routinexm .ds 2
routinexz .ds 2
;
byteopxo .ds 2
byteopxh .ds 2
byteopxr .ds 2
byteopxn .ds 1
;
applyxo .ds 2
applyxk .ds 2
applyxt .ds 2
applyxc .ds 1
applyxz .ds 1
applyxf .ds 1
applyxh .ds 1
applyxm .ds 1
applyxr .ds 1
applyxpt .ds 1
applyxnt .ds 1
applyxsh .ds 1
applyxd .ds 2
;
storexk .ds 2
storext .ds 2
storexs .ds 2
storexv .ds 2
storexz .ds 1
storexc .ds 1
;
postincxd .ds 2
postincxt .ds 1
postincxu .ds 1
postincxn .ds 2
postincxz .ds 1
;
assigntoxo .ds 2
assigntoxk .ds 1
assigntoxt .ds 1
assigntoxs .ds 2
assigntoxv .ds 2
;
preincxd .ds 2
preincxk .ds 1
preincxt .ds 1
preincxs .ds 2
preincxv .ds 2
;
basetypext .ds 1
basetypexs .ds 2
;
starsxt .ds 2
;
memberxt .ds 2
memberxs .ds 2
;
callxf .ds 2
callxn .ds 1
callxt .ds 1
callxs .ds 2
callxd .ds 1
;
indexxk .ds 1
indexxt .ds 1
indexxs .ds 2
indexxv .ds 2
indexxz .ds 2
;
primaryxs .ds 2
;
negatext .ds 2
negatexz .ds 1
;
sizeofstxp .ds 1
sizeofstxf .ds 1
sizeofstxm .ds 1
sizeofstxw .ds 1
sizeofstxn .ds 2
;
unaryxt .ds 1
unaryxl .ds 2
;
binaryxp .ds 2
binaryxo .ds 1
binaryxk .ds 1
binaryxt .ds 1
binaryxw .ds 1
binaryxn .ds 1
binaryxg .ds 1
binaryxv .ds 8
binaryxl .ds 2
;
bothxk .ds 2
bothxt .ds 2
bothxs .ds 1
;
assignxl .ds 2
assignxm .ds 2
assignxq .ds 2
assignxt .ds 1
assignxk .ds 1
assignxn .ds 1
assignxg .ds 1
assignxv .ds 8
;
structdefxid .ds 2
structdefxt .ds 1
structdefxb .ds 1
structdefxs .ds 2
structdefxz .ds 2
structdefxn .ds 2
;
fillxn .ds 2
;
iarrayxt .ds 2
iarrayxd .ds 2
iarrayxn .ds 2
iarrayxi .ds 1
;
ivalxt .ds 2
ivalxs .ds 2
ivalxi .ds 1
ivalxdone .ds 1
;
initialxs .ds 2
initialxp .ds 2
initialxq .ds 2
initialxl .ds 2
initialxn .ds 2
;
localxb .ds 2
localxt .ds 1
localxst .ds 1
localxs .ds 2
localxn .ds 2
localxl .ds 2
;
statementxa .ds 2
statementxb .ds 2
statementxc .ds 2
statementxd .ds 2
;
switchstxa .ds 2
switchstxb .ds 2
switchstxc .ds 2
switchstxd .ds 1
switchstxt .ds 1
;
functionxs .ds 2
functionxn .ds 1
functionxt .ds 1
functionxf .ds 1
functionxnew .ds 1
functionxk .ds 2
functionxz .ds 2
;
externalxb .ds 1
externalxt .ds 1
externalxs .ds 2
;
enumdefxs .ds 2
;
circlesxi .ds 1
circlesxj .ds 2
circlesxn .ds 1
circlesxf .ds 1
;
hookxs .ds 2
hookxc .ds 2
hookxi .ds 2
;
inclxs .ds 2
;
unlessxs .ds 2
;
usedxs .ds 2
;
needsxr .ds 1
needsxh .ds 1
needsxi .ds 1
needsxk .ds 1
needsxany .ds 1
;
inclifxn .ds 2
inclifxs .ds 2
;
mathlibsxi .ds 1
mathlibsxk .ds 1
mathlibsxp .ds 2
;
globalsxhigh .ds 2
globalsxs .ds 2
globalsxn .ds 2
globalsxroom .ds 2
;
finishxi .ds 1
finishxs .ds 2
;
whoneedsxi .ds 1
whoneedsxk .ds 1
whoneedsxany .ds 1
whoneedsxj .ds 2
;
openoutxs .ds 2
;
initxi .ds 1
initxk .ds 2
initxn .ds 1
tatop .ds 0
 .if tatop>sbase
 .error "program too big"
 .endif
