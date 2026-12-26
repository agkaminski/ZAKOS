"""ZAKOS in the simulator: runs one program (and its children) in ucsim_z80.

The simulated machine has one flat 64 KB address space and no MMU, so this is
a model of the kernel interface, not the ZAKOS kernel: the system calls are
implemented here, in memory of the host. Processes do not run in parallel: a
child runs from fork() until it exits, the parent waits in a saved copy.
"""

import os
import re
import select
import shutil
import struct
import subprocess
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))

PROG_START, STACK_BOTTOM, MEM_END = 0x1000, 0xF000, 0x10000
REGS = 0x0F80
GARBAGE = 0xA5

O_CREAT, O_TRUNC, O_RDONLY, O_WRONLY, O_RDWR, O_APPEND = 1, 2, 4, 8, 0x10, 0x20
S_IFREG, S_IFBLK, S_IFDIR, S_IFCHR, S_IFIFO = 0x10, 8, 4, 2, 1
S_IR, S_IW, S_IX = 0x80, 0x40, 0x20

NOW = 5000000000    # does not fit in 32 bits
OPEN_MAX = 16
NAME_MAX = 31


def read_errno():
    text = open(os.path.join(HERE, '../include/errno.h')).read()
    return {m[1]: int(m[2]) for m in re.finditer(r'#define\s+(E\w+)\s+(\d+)', text)}


def read_table(name):
    calls = {}
    for line in open(os.path.join(HERE, name)):
        fields = line.split()
        if len(fields) == 2 and fields[1].isdigit():
            calls[int(fields[1])] = fields[0]
    return calls


E = read_errno()
CALLS = read_table('../src/sys/syscalls.tbl') | read_table('proposed.tbl')


class Failure(Exception):
    """The program did something the kernel interface does not allow"""


class Err(Exception):
    def __init__(self, name):
        super().__init__(name)
        self.errno = E[name]


class Node:
    def __init__(self, attr, data=b''):
        self.attr = attr
        self.data = bytearray(data)
        self.times = [NOW, NOW, NOW]    # ctime atime mtime

    @property
    def is_dir(self):
        return bool(self.attr & S_IFDIR)


class Tty(Node):
    def __init__(self, data):
        super().__init__(S_IFCHR | S_IR | S_IW)
        self.input = bytearray(data)
        self.output = bytearray()
        self.termios = bytes(range(1, 24))


class File:
    def __init__(self, node, mode, name):
        self.node, self.mode, self.name = node, mode, name
        self.pos = len(node.data) if mode & O_APPEND else 0
        self.refs = 1


class Machine:
    """ucsim with kernel.s in it"""

    def __init__(self, kernel_ihx, deadline):
        self.dir = tempfile.mkdtemp(prefix='zsim')
        self.deadline = deadline
        to_sim, from_sim = self.dir + '/in', self.dir + '/out'
        os.mkfifo(to_sim)
        os.mkfifo(from_sim)
        # O_RDWR: do not block until ucsim opens the other end
        self.wfd = os.open(to_sim, os.O_RDWR)
        self.rfd = os.open(from_sim, os.O_RDWR)
        self.buf = b''
        ucsim = shutil.which('ucsim_z80') or shutil.which('sdcc-ucsim_z80')
        if not ucsim:
            raise SystemExit('ucsim_z80 not found')
        self.log = self.dir + '/log'
        self.proc = subprocess.Popen([ucsim, '-tz180', kernel_ihx], stdin=subprocess.PIPE,
                                     stdout=open(self.log, 'w'), stderr=subprocess.STDOUT)
        cmds = ['set error stack off', 'set error memory off', 'set error non-classified off',
                'set hw simif rom 0x0fff', f'set hw simif fin "{to_sim}"',
                f'set hw simif fout "{from_sim}"', 'run']
        self.proc.stdin.write(('\n'.join(cmds) + '\n').encode())
        self.proc.stdin.flush()

    def close(self):
        self.proc.kill()
        self.proc.wait()
        os.close(self.wfd)
        os.close(self.rfd)
        shutil.rmtree(self.dir)

    def recv(self, n):
        while len(self.buf) < n:
            left = self.deadline - time.time()
            if left <= 0:
                raise Failure('timeout')
            if select.select([self.rfd], [], [], min(left, 1))[0]:
                self.buf += os.read(self.rfd, 65536)
            elif 'Stop at' in (log := open(self.log).read()):
                raise Failure('the simulator stopped: ' + log[-400:])
        data, self.buf = self.buf[:n], self.buf[n:]
        return data

    def send(self, data):
        # See get in kernel.s
        out = bytearray()
        for b in data:
            out += bytes((0xFD, b - 0xFD)) if b >= 0xFD else bytes((b,))
        view = memoryview(out)
        while view:
            view = view[os.write(self.wfd, view[:4096]):]

    def read(self, addr, n):
        if n == 0:
            return b''
        self.send(struct.pack('<cHH', b'R', addr, n))
        return self.recv(n)

    def write(self, addr, data):
        if data:
            self.send(struct.pack('<cHH', b'W', addr, len(data)) + data)

    def fill(self, addr, n, value):
        self.send(struct.pack('<cHHB', b'F', addr, n, value))

    def wait_call(self):
        if self.recv(1) != b'S':
            raise Failure('protocol error')


class Kernel:
    def __init__(self, kernel_ihx, files, stdin=b'', stack_args=True, timeout=60):
        self.stack_args = stack_args
        self.tty = Tty(stdin)
        self.fs = {'/': Node(S_IFDIR | S_IR | S_IW), '/DEV/UART1': self.tty}
        for path, data in files.items():
            attr = S_IFREG | S_IR | S_IW | (S_IX if path.endswith('.ZEX') else 0)
            self.fs[path] = Node(attr, data)
        for path in list(self.fs):
            while (path := os.path.dirname(path)) != '/':
                self.fs.setdefault(path, Node(S_IFDIR | S_IR | S_IW))
        self.fds = [None] * OPEN_MAX
        tty = File(self.tty, O_RDWR, '/DEV/UART1')
        tty.refs = 3
        self.fds[:3] = [tty] * 3
        self.cwd = '/'
        self.pid, self.next_pid = 1, 2
        self.parents = []       # saved processes
        self.zombies = {}       # parent pid -> [(pid, status)]
        self.killed = []
        self.slept = 0
        self.trace = []
        self.m = Machine(kernel_ihx, time.time() + timeout)

    def run(self, path, argv):
        """Returns the exit status of the program"""
        try:
            self.m.wait_call()
            self.load(path, [os.fsencode(a) for a in argv], None)
            self.go(0)
            while True:
                self.m.wait_call()
                status = self.call()
                if status is not None:
                    return status
        except Failure as e:
            last = ', '.join(self.trace[-5:])
            raise Failure(f'{e} (last calls: {last})') from None
        finally:
            self.m.close()

    # Memory of the process

    def user(self, addr, n):
        if addr + n > MEM_END or addr < PROG_START:
            raise Failure(f'{self.trace[-1]}: bad pointer {addr:#06x}, size {n}')
        if self.stack_args and addr < STACK_BOTTOM:
            raise Failure(f'{self.trace[-1]}: pointer {addr:#06x} is not on the stack')

    def get(self, addr, n):
        self.user(addr, n)
        return self.m.read(addr, n)

    def put(self, addr, data):
        self.user(addr, len(data))
        self.m.write(addr, data)

    def string(self, addr):
        s = b''
        while b'\0' not in s:
            self.user(addr + len(s), 1)
            s += self.m.read(addr + len(s), min(32, MEM_END - addr - len(s)))
        return s[:s.index(b'\0')]

    def strings(self, addr):
        out = []
        while ptr := struct.unpack('<H', self.get(addr, 2))[0]:
            out.append(self.string(ptr))
            addr += 2
        return out

    def path(self, addr):
        return self.norm(os.fsdecode(self.string(addr)))

    def norm(self, path):
        if not path:
            raise Err('ENOENT')
        return os.path.normpath(os.path.join(self.cwd, path)).replace('//', '/')

    # Processes

    def load(self, path, argv, envp):
        node = self.fs.get(path)
        if node is None:
            raise Err('ENOENT')
        if node.is_dir:
            raise Err('EISDIR')
        self.m.fill(PROG_START, MEM_END - PROG_START, GARBAGE)
        self.m.write(PROG_START, bytes(node.data))
        top = MEM_END
        arrays = []
        for strs in (argv, envp or []):
            ptrs = []
            for s in strs:
                top -= len(s) + 1
                self.m.write(top, s + b'\0')
                ptrs.append(top)
            arrays.append(ptrs + [0])
        addrs = []
        for ptrs in arrays:
            top -= 2 * len(ptrs)
            self.m.write(top, struct.pack(f'<{len(ptrs)}H', *ptrs))
            addrs.append(top)
        frame = struct.pack('<4H', PROG_START, len(argv), addrs[0], addrs[1])
        self.sp = top - len(frame)
        self.m.write(self.sp, frame)
        self.ix = self.iy = 0

    def go(self, ret):
        ret &= 0xFFFFFFFF
        self.m.write(REGS, struct.pack('<5H', self.sp, self.ix, self.iy, ret & 0xFFFF, ret >> 16))
        self.m.send(b'G')

    def call(self):
        self.sp, self.ix, self.iy, _, _, num = struct.unpack('<5HB', self.m.read(REGS, 11))
        name = CALLS.get(num)
        self.trace.append(name or f'#{num}')
        if self.sp < STACK_BOTTOM:
            raise Failure(f'{self.trace[-1]}: stack overflow, SP = {self.sp:#06x}')
        self.sp += 2        # return address of rst
        if name is None:
            raise Failure(f'system call {num} does not exist')
        frame = self.m.read(self.sp + 2, min(16, MEM_END - self.sp - 2))
        self.frame = frame + bytes(16 - len(frame))
        try:
            ret = getattr(self, 'sys_' + name)()
        except Err as e:
            ret = -e.errno
        if name == 'exit':
            if not self.parents:
                return self.status
            ret = self.resume()
        self.go(ret)
        return None

    def args(self, fmt):
        return struct.unpack_from('<' + fmt, self.frame)

    def resume(self):
        pid = self.pid
        self.pid, self.sp, self.ix, self.iy, self.fds, self.cwd, mem = self.parents.pop()
        self.m.write(PROG_START, mem)
        self.zombies.setdefault(self.pid, []).append((pid, self.status))
        return pid

    def file(self, fd):
        if not 0 <= fd < OPEN_MAX or self.fds[fd] is None:
            raise Err('EBADF')
        return self.fds[fd]

    def new_fd(self, file, first=0):
        for fd in range(first, OPEN_MAX):
            if self.fds[fd] is None:
                self.fds[fd] = file
                return fd
        raise Err('EMFILE')

    def drop(self, fd):
        self.fds[fd].refs -= 1
        self.fds[fd] = None

    def is_open(self, node):
        tables = [self.fds] + [p[4] for p in self.parents]
        return any(f and f.node is node for t in tables for f in t)

    # System calls of the kernel

    def sys_fork(self):
        mem = self.m.read(PROG_START, MEM_END - PROG_START)
        self.parents.append((self.pid, self.sp, self.ix, self.iy, self.fds, self.cwd, mem))
        self.fds = list(self.fds)
        for f in self.fds:
            if f:
                f.refs += 1
        self.pid = self.next_pid
        self.next_pid += 1
        return 0

    def sys_waitpid(self):
        pid, status, options = self.args('hHb')
        zombies = self.zombies.get(self.pid, [])
        for i, (zpid, zstatus) in enumerate(zombies):
            if pid in (-1, zpid):
                self.put(status, struct.pack('<h', zstatus))
                del zombies[i]
                return zpid
        raise Err('ECHILD')

    def sys_exit(self):
        self.status, = self.args('h')
        for fd, f in enumerate(self.fds):
            if f:
                self.drop(fd)
        return 0

    def sys_msleep(self):
        self.slept += self.args('I')[0]
        return 0

    def sys_execv(self):
        path, argv = self.args('HH')
        path = self.path(path)
        self.load(path, self.strings(argv), None)
        return 0

    def sys_open(self):
        path, mode, attr = self.args('HBB')
        path = self.path(path)
        node = self.fs.get(path)
        if node is None:
            if not mode & O_CREAT:
                raise Err('ENOENT')
            parent = self.fs.get(os.path.dirname(path))
            if parent is None:
                raise Err('ENOENT')
            if not parent.is_dir:
                raise Err('ENOTDIR')
            if len(os.path.basename(path)) > NAME_MAX:
                raise Err('ENAMETOOLONG')
            node = self.fs[path] = Node(attr)
            if not attr & S_IFREG:
                raise Failure(f'open: attr {attr:#x} is not a regular file')
        if node.is_dir and mode & (O_WRONLY | O_RDWR):
            raise Err('EISDIR')
        fd = self.new_fd(None)
        if mode & O_TRUNC:
            node.data.clear()
        self.fds[fd] = File(node, mode, path)
        return fd

    def sys_close(self):
        fd, = self.args('b')
        self.file(fd)
        self.drop(fd)
        return 0

    def sys_read(self):
        fd, buf, n = self.args('bHH')
        f = self.file(fd)
        if isinstance(f.node, Tty):
            # The driver blocks until it has all of n (issue #5)
            if n > 1 and n > len(f.node.input):
                raise Failure(f'read: {n} bytes from the terminal would block')
            data = bytes(f.node.input[:n])
            del f.node.input[:n]
        elif f.node.attr & S_IFIFO:
            data = bytes(f.node.data[:n])
            del f.node.data[:n]
        else:
            data = bytes(f.node.data[f.pos:f.pos + n])
            f.pos += len(data)
        if data:
            self.put(buf, data)
        return len(data)

    def sys_write(self):
        fd, buf, n = self.args('bHH')
        f = self.file(fd)
        data = self.get(buf, n)
        if isinstance(f.node, Tty):
            f.node.output += data
        elif f.node.attr & S_IFIFO:
            f.node.data += data
        else:
            f.node.data += bytes(max(0, f.pos - len(f.node.data)))
            f.node.data[f.pos:f.pos + n] = data
            f.pos += n
        return n

    def resize(self, node, size):
        if node.is_dir:
            raise Err('EISDIR')
        del node.data[size:]
        node.data += bytes(size - len(node.data))
        return 0

    def lookup(self, addr):
        node = self.fs.get(self.path(addr))
        if node is None:
            raise Err('ENOENT')
        return node

    def sys_truncate(self):
        path, size = self.args('Hi')
        return self.resize(self.lookup(path), size)

    def sys_ftruncate(self):
        fd, size = self.args('bi')
        return self.resize(self.file(fd).node, size)

    def sys_readdir(self):
        fd, dentry, idx = self.args('bHH')
        f = self.file(fd)
        if not f.node.is_dir:
            raise Err('EINVAL')
        prefix = f.name.rstrip('/') + '/'
        names = sorted(p[len(prefix):] for p in self.fs
                       if p.startswith(prefix) and p != '/' and '/' not in p[len(prefix):])
        if f.name != '/':
            names = ['.', '..'] + names
        # The first entry is a removed one
        if idx == 0:
            raise Err('EAGAIN')
        if idx > len(names):
            raise Err('ENOENT')
        name = names[idx - 1]
        self.put(dentry, self.dentry(self.fs[self.norm(prefix + name)], name))
        return 0

    def dentry(self, node, name=''):
        return struct.pack('<B3qi32s', node.attr, *node.times, len(node.data), name.encode())

    def sys_remove(self):
        path, = self.args('H')
        node = self.lookup(path)
        if node.is_dir:
            raise Err('EISDIR')
        if self.is_open(node):
            raise Err('EBUSY')
        del self.fs[self.path(path)]
        return 0

    def sys_dup2(self):
        old, new = self.args('bb')
        f = self.file(old)
        if new >= OPEN_MAX:
            raise Err('EBADF')
        if new < 0:
            new = self.new_fd(f)
        elif new == old:
            return new
        else:
            if self.fds[new]:
                self.drop(new)
            self.fds[new] = f
        f.refs += 1
        return new

    # Calls the kernel does not have yet, as described in src/sys/syscall.h

    def sys_lseek(self):
        fd, offs, whence = self.args('biB')
        f = self.file(fd)
        if f.node.attr & (S_IFCHR | S_IFIFO):
            raise Err('ESPIPE')
        if whence > 2:
            raise Err('EINVAL')
        pos = offs + (0, f.pos, len(f.node.data))[whence]
        if pos < 0:
            raise Err('EINVAL')
        f.pos = pos
        return pos

    def sys_stat(self):
        path, dentry = self.args('HH')
        self.put(dentry, self.dentry(self.lookup(path)))
        return 0

    def sys_fstat(self):
        fd, dentry = self.args('bH')
        self.put(dentry, self.dentry(self.file(fd).node))
        return 0

    def sys_rename(self):
        old, new = self.args('HH')
        node = self.lookup(old)
        old, new = self.path(old), self.path(new)
        for path in [p for p in self.fs if p == old or p.startswith(old + '/')]:
            self.fs[new + path[len(old):]] = self.fs.pop(path)
        return 0

    def sys_mkdir(self):
        path, attr = self.args('HB')
        path = self.path(path)
        if path in self.fs:
            raise Err('EEXIST')
        if os.path.dirname(path) not in self.fs:
            raise Err('ENOENT')
        self.fs[path] = Node(attr)
        return 0

    def sys_rmdir(self):
        path, = self.args('H')
        node, path = self.lookup(path), self.path(path)
        if not node.is_dir:
            raise Err('ENOTDIR')
        if any(p.startswith(path + '/') for p in self.fs):
            raise Err('ENOTEMPTY')
        del self.fs[path]
        return 0

    def sys_chmod(self):
        path, attr = self.args('HB')
        node = self.lookup(path)
        node.attr = node.attr & 0x1F | attr & 0xE0
        return 0

    def sys_utime(self):
        path, times = self.args('HH')
        node = self.lookup(path)
        node.times[1:] = struct.unpack('<2q', self.get(times, 16)) if times else (NOW, NOW)
        return 0

    def sys_ioctl(self):
        fd, req, data = self.args('bHH')
        f = self.file(fd)
        if not isinstance(f.node, Tty):
            raise Err('ENOTTY')
        size = req >> 8 & 0x3F
        if req & 0xFF == 1:
            self.put(data, f.node.termios[:size])
        elif req & 0xFF in (2, 3, 4):
            f.node.termios = self.get(data, size)
        return 0

    def sys_fcntl(self):
        fd, cmd, arg = self.args('bBh')
        f = self.file(fd)
        if cmd == 0:
            new = self.new_fd(f, arg)
            f.refs += 1
            return new
        if cmd == 3:
            return f.mode
        return 0

    def sys_pipe(self):
        fds, = self.args('H')
        node = Node(S_IFIFO | S_IR | S_IW)
        rd = self.new_fd(File(node, O_RDONLY, ''))
        wr = self.new_fd(File(node, O_WRONLY, ''))
        self.put(fds, struct.pack('<hh', rd, wr))
        return 0

    def sys_chdir(self):
        path, = self.args('H')
        if not self.lookup(path).is_dir:
            raise Err('ENOTDIR')
        self.cwd = self.path(path)
        return 0

    def sys_getcwd(self):
        buf, n = self.args('HH')
        cwd = self.cwd.encode() + b'\0'
        if len(cwd) > n:
            raise Err('ERANGE')
        self.put(buf, cwd)
        return 0

    def sys_execve(self):
        path, argv, envp = self.args('HHH')
        path = self.path(path)
        self.load(path, self.strings(argv), self.strings(envp))
        return 0

    def sys_getpid(self):
        return self.pid

    def sys_getppid(self):
        return self.parents[-1][0] if self.parents else 0

    def sys_kill(self):
        self.killed.append(self.args('hB'))
        return 0

    def sys_alarm(self):
        return 7

    def sys_time(self):
        now, = self.args('H')
        self.put(now, struct.pack('<q', NOW))
        return 0

    def sys_times(self):
        times, = self.args('H')
        self.put(times, struct.pack('<4i', 1500, 20, 300, 4))
        return 123456

    def sys_sync(self):
        return 0
