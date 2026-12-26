# ZAKOS libc

The C library and the SDK for ZAKOS programs. C90 with parts of C99
(`snprintf`, `stdint.h`, `//`, `long long` integers) and a POSIX layer on top
of the system calls the kernel has.

It started from the MINIX 2 library (BSD licence, see `LICENSE`) and is now
written for ZAKOS only: 16-bit `int`, sdcc 4.6.0 or 4.5.0, one process per 56 KB
address space.

## Building

    make                    # the SDK, in build/sdk (about 30 s)
    make test               # tests in ucsim_z80, needs python3
    make test TESTS=stdio   # one of them

The same tests run on ZAKOS itself in the simulator of the computer,
[ZAKSIM](https://github.com/agkaminski/ZAKSIM). It needs ZAKOS compiled by
`build.sh`:

    python3 test/zaksim.py path/to/zaksim path/to/ZAKOS

With the kernel from 00e1f0e everything passes except `posix`, which fails
because of #11 and #12.

Programs are built with `build/sdk`, which can be copied anywhere. See
[sdk/README.md](sdk/README.md).

## Layout

| Directory | What is there |
|---|---|
| `include` | Headers. `stdarg.h`, `stddef.h`, `stdint.h` and `stdbool.h` come from sdcc |
| `src/sys` | Everything specific to the kernel: `crt0.s`, table of system calls, passing of memory |
| `src/posix` | `unistd.h`, `sys/*.h`, `dirent.h`, `termios.h`... |
| `src/ansi`, `src/stdio`, `src/math` | The C library |
| `src/regex` | Henry Spencer's `regcomp()` (its own licence, see `COPYRIGHT` there) |
| `sdk` | Copied to the SDK: the `zcc` driver, `zakos.mk`, an example |
| `test` | Tests. `zsim.py` is a model of the system calls, `prog` has the test programs. `zaksim.py` runs them on ZAKOS |

What the library needs from the kernel is in [KERNEL.md](KERNEL.md).

## Data for system calls: STACK_ARGS

During a system call the kernel sees the user stack, but not the rest of the
process. Wrappers copy everything else (paths, `read()` and `write()` buffers,
`argv`) through a buffer on the stack.

If the kernel gets `copy_from_user()` and `copy_to_user()`, build with

    make STACK_ARGS=0

and the copying is gone. `src/sys/bounce.h` is the only place which knows the
convention. The same variable tells the tests whether a pointer outside the
stack in a system call is an error. To change it for good, change the default
in the `Makefile`.

## Adding a system call

Put its number in `src/sys/syscalls.tbl` in place of `-`. The wrappers for the
proposed calls are written and tested already, prototypes are in
`src/sys/syscall.h`. Until then the calls fail with `ENOSYS` without entering
the kernel.

## Known limits

- `double` is a 32-bit `float`, as always with sdcc for Z180. Printing it and
  `strtod()` are correctly rounded. Functions in `math.h` are within a few
  units in the last place, `pow()` within some tens.
- `printf()`: precision of a number up to 80 digits, no `%lld`. `scanf()`:
  numbers up to 64 characters.
- Without `lseek()` in the kernel `fseek()`, `ftell()` and `rewind()` fail.
- `stdin` is not buffered and `stdout` is line buffered as long as the kernel
  cannot tell what is a terminal.
- `signal()`, `sigaction()`, `raise()` and `abort()` work within the process.
- `execv()` and the like lose the environment, `execve()` with a not empty one
  fails with `ENOSYS`.
- `system()` always fails, `popen()` needs `pipe()` and `zesh -c`.
- A file from `tmpfile()` is not removed: the kernel does not remove open files.
- `regcomp()` and `regexec()` together are 29 KB of code.

## Wrong code from sdcc 4.6.0

Worth knowing for every program and for the kernel:

1. Generalized constant propagation loses a sign extension, for example in
   `lseek(fd, (long)-len, 1)`. The library and `zcc` use `--nogenconstprop`.
2. `0x7FFFFFuL >> n` (a 32-bit constant with a zero byte, shifted by a
   variable) may not shift at all. The `Makefile` and `zcc` look for it in the
   generated code and stop with an error, see `sdk/share/check.awk`.
3. `(y + x - 0.5) - 0.5`: two float constants subtracted one after another from
   an expression, with an integer as the sum, become an integer addition to the
   bits of the float. Nothing detects it, write `y + x - 1.0`.
4. Values written to on-chip registers of Z180 (`out0`) are lost, unless the
   file is compiled with `--no-peep`. The library does not use them, the drivers
   of the kernel do (#13). 4.5.0 does not have this bug.

sdcc 4.5.0 loses assignments in a loop to a local variable which is not
initialized in its definition, seen once, in `p_ere()` in `src/regex/regcomp.c`.
