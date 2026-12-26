# What the library needs from the kernel

`src/sys/syscall.h` has the exact prototypes and semantics of the proposed
calls. All of them use the present convention: arguments on the stack
(`__sdcccall(0)`), a negated `errno` on failure. `test/zsim.py` has a model of
each of them.

## Changes to the present calls

| Call | Change | Issue |
|---|---|---|
| all | An unknown number should return `-ENOSYS`. Now the kernel jumps to a random address | #8 |
| `waitpid` | Waiting for a given child hangs when another one has ended | #1 |
| `waitpid` | `WNOHANG` with nothing to collect should be 0, not `-EAGAIN` (the library translates it) | |
| `fork` | The child has to get its own memory. Now it runs in the memory of the parent until `execv` | #11 |
| `fork`, `execv` | The page allocator breaks after a few processes | #12 |
| `dup2` | A closed `oldfd` | #2 |
| all with `fd` | Descriptor 16 is accepted | #3 |
| `open` | `O_APPEND` has to work for every write | #4 |
| `read` | A terminal has to return what it has, not wait for the whole buffer. The library reads the terminal by single characters because of that | #5 |
| `open` | `O_EXCL`. The library rejects it with `EINVAL` | |
| `open` | An empty path should give `-ENOENT`, not `-EINVAL` | |
| `remove` | An open file: remove the name now, the data on the last `close` | |

## New calls

In the order of what they give to programs.

| Call | What it is for |
|---|---|
| `lseek` | `fseek()`, `ftell()`, `rewind()`, files open for reading and writing |
| `stat`, `fstat` | `stat()`, a real `access()`. All data are in `struct fs_dentry` |
| `ioctl` | `isatty()`, so that `stdout` to a file is fully buffered; `tcgetattr()`, `tcsetattr()` |
| `rename`, `mkdir`, `rmdir` | |
| `time` | `time()`. Needs a clock, the library has the calendar |
| `execve` | The environment. `main()` finds `envp` on the stack after `argv`; `crt0.s` has to set `environ` from it then |
| `chdir`, `getcwd` | Kept by `fork()` and `execve()` |
| `fcntl` | `F_DUPFD`, `F_GETFL`, `F_SETFL`, `F_GETFD`, `F_SETFD` |
| `pipe` | `popen()`, pipelines in the shell |
| `getpid`, `getppid` | |
| `kill`, `alarm` | Signals from outside of the process. Needs also a way to run the handler, the call for that is not designed yet |
| `times` | `times()`, `clock()` |
| `chmod`, `utime`, `sync` | |

`brk` is not needed: the heap is everything from `.bss` to the stack.

## The interface as it is used

- `exit`: the library passes 0-255 for an exit status and 0x100 + signal for a
  process killed by its own signal. The kernel should do the same for signals
  it handles.
- `readdir` returns `-ENOENT` at the end and `-EAGAIN` for a removed entry,
  which the library skips.
- `errno`: numbers 1-26 are those of the kernel, the library adds its own from
  27. `make test` compares them, and the flags of `open()`, with the headers of
  the kernel and `zlibc`.
