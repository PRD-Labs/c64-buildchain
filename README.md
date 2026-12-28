# c64-buildchain

A development system for the Commodore 64 that runs on the Commodore 64: a
monitor, assemblers, a C compiler and its libraries. It starts from a BASIC
listing you can type in, and ends with a C compiler that compiles itself.

    BASIC listing -> monitor -> assembler in hex -> LASM -> MASM
      -> Small C -> first cc and link -> final cc and link -> libraries

**It has been tested on a simulated C64 only, not on real hardware yet.**

## Start here

Put `disks/cc.d81` or `disks/cc-1541.d64` in drive 8:

    LOAD"CC",8
    RUN
    source: hello.c
    program: hello

`cc` writes an object file and starts `link`, which writes the program. An REU is
not needed.

- [cc-manual.txt](cc-manual.txt): the language, the libraries, the limits
- [bootstrap.txt](bootstrap.txt): the whole chain, step by step, from a bare C64
- [bootstrap/masm-manual.txt](bootstrap/masm-manual.txt): the macro assembler

## What is where

| | |
|---|---|
| `cc.prg` `link.prg` `smallc.prg` | the compiler, its linker, and the bootstrap compiler |
| `disks/` | disk images: `cc` for daily use, the others for the bootstrap |
| `bootstrap/` | the listings to type in |
| `source/` | `cc.c`, `link.c`, the runtime, the libraries, Small C, MASM, the first tools |
| `source/host/` | to compile `cc.c` on a PC with gcc |
| `libraries/` | headers and object files (`.r` is for programs with `#allram`) |
| `examples/` | programs, with source |

## Two compilers

`cc` and `link` are written in the C dialect that `cc` compiles. Small C is
written in MASM assembly and writes assembly for MASM. It is only there to make
the first `cc`, so `cc.c` and `link.c` use nothing that Small C does not know.
