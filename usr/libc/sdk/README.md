# ZAKOS SDK

The compiled C library, headers and tools to build programs for ZAKOS. Needs
sdcc 4.6.0 or 4.5.0 in `PATH` (also as `sdcc-sdcc`), or its path in `ZAKOS_SDCC`.

## Building a program

    bin/zcc -o HELLO.ZEX hello.c

`zcc` compiles and links. It prints the size and what is left for the heap, and
fails if the program does not fit. `zcc --help` lists the options, the most
useful ones are:

| Option | |
|---|---|
| `--nofloat` | `printf()` and `scanf()` without floating point, about 5 KB smaller |
| `-c`, `-o`, `-I`, `-D` | As in every compiler |
| `--map FILE` | What is where in the program |

With make:

    TARGET = hello
    SRC = main.c util.c
    include /path/to/sdk/share/zakos.mk

`example` has a complete program.

Copy the `.ZEX` file to `/BIN` on the disk.

## Memory

    0x0000  kernel entry
    0x1000  code, constants, data, heap
    0xF000  stack (4 KB)

The stack is small. `read()`, `write()` and calls with a path take up to about
1 KB of it, `exec*()` about 1.5 KB. Put big arrays in static memory or on the
heap.

## Writing code for sdcc

- `int` has 16 bits, `long` 32. `char` is unsigned. `double` is a 32-bit
  `float`.
- Name the parameters in a type of a pointer to a function:
  `int (*cmp)(const void *a, const void *b)`.
- sdcc 4.6.0 generates wrong code in some cases. `zcc` avoids or detects two of
  them. The third one it cannot see: do not subtract two float constants one
  after another, as in `(a * b - 0.5) - 0.5`.

## Licences

`LICENSE` is for the library. A program which uses `<regex.h>` also needs the
notice from `LICENSE.regex`. Parts of the run time support come from sdcc (GPL
with an exception which allows linking with any program).
