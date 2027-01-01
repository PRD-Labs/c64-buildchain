#!/bin/sh
# Copyright (C) 2026 PRD Labs. SPDX-License-Identifier: GPL-3.0-or-later
# cc and link on a pc: cchost SOURCE.C PROGRAM, then linkhost OBJECT.O PROGRAM.
# all files have to be in the current directory
cd "$(dirname "$0")" || exit 1
O="-w -DHOST -funsigned-char -fwrapv -include host.h"
gcc $O -o cchost ../cc.c
gcc $O -DHRAW=1 -o linkhost ../link.c
