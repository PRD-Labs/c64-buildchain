# PRD Labs C64 build chain

A development system for the Commodore 64 that runs on the Commodore 64. It starts
from a BASIC listing you can type in, and ends with a C compiler that compiles
itself.

| Tool | | Written in |
|---|---|---|
| **PRD Labs MON** | machine language monitor | assembly, typed in from BASIC |
| **PRD Labs ASM** | assembler without labels | assembly, typed in as hex |
| **PRD Labs SEQW** | writes text files | assembly, typed in as hex |
| **PRD Labs LASM** | assembler with labels | built by ASM, then by itself |
| **PRD Labs MASM** | macro assembler | built by LASM, then by itself |
| **PRD Labs Small C** | makes the first `cc` | MASM assembly |
| **PRD Labs CC** and **LINK** | C compiler and linker | C, built by Small C, then by themselves |

**All of it has been tested on a simulated C64 only, not on real hardware yet.**

## Start here

Put `disks/cc.d81` or `disks/cc-1541.d64` in drive 8:

    LOAD"CC",8
    RUN
    source: hello.c
    program: hello

`cc` writes an object file and starts `link`, which writes the program. An REU is
not needed.

- [manuals/cc.txt](manuals/cc.txt): the language, the libraries, the limits
- [manuals/masm.txt](manuals/masm.txt): the macro assembler
- [manuals/lads.txt](manuals/lads.txt): how to bring LADS source to MASM
- [manuals/bootstrap.txt](manuals/bootstrap.txt): the whole chain, step by step,
  from a bare C64

## What is where

| | |
|---|---|
| `programs/` | the tools, ready to run |
| `disks/` | `cc.d81` and `cc-1541.d64` for daily use, `1-` to `4-` for the bootstrap |
| `type-in/` | the listings for the first two steps |
| `libraries/` | headers and object files (`.r` is for programs with `#allram`) |
| `examples/` | programs, with source |
| `source/` | every tool, the runtime and the libraries |
| `source/cc/host/` | to compile `cc` on a PC with gcc |

`cc.c` and `link.c` use nothing that Small C does not know, so there is always a
way back to a working compiler. Please keep it that way.

## License

Copyright (C) 2026 PRD Labs.

This program is free software: you can redistribute it and/or modify it under the
terms of the GNU General Public License as published by the Free Software
Foundation, either version 3 of the License, or (at your option) any later
version. It comes without any warranty. See [LICENSE](LICENSE).

The name **PRD Labs** is a trademark and is not covered by that license. Changed
versions need a name of their own. See [TRADEMARK.md](TRADEMARK.md).

**Your own programs can have any license you like**, closed ones included. What
`cc` puts into them, the runtime, the libraries and the headers, has the GCC
Runtime Library Exception 3.1 as an additional permission: see
[LICENSE.RUNTIME](LICENSE.RUNTIME). It is the one the GNU compilers use, and works
for any compiler. It covers `libraries/`, `source/libraries/`,
`source/cc/runtime/`, and `c64.i` and `macros.i` of MASM. If you change one of
these files and pass on the changed file, that file stays under the GPL.

The tools themselves and the examples are under the GPL without the exception.
