#!/usr/bin/env python3
"""Tests of the library: programs built with the SDK, run by zsim.py.

usage: run.py [test...]     ("make test" builds the SDK first)

STACK_ARGS from the environment has to be the one the SDK was built with. If it
is 1, a pointer outside the stack in a system call is an error.
"""

import concurrent.futures
import math
import os
import random
import re
import shutil
import struct
import subprocess
import sys
import time
from fractions import Fraction

import zsim

HERE = os.path.dirname(os.path.abspath(__file__))
LIBC = os.path.dirname(HERE)
STACK_ARGS = os.environ.get('STACK_ARGS', '1') != '0'
OUT = f'{LIBC}/build/test{int(STACK_ARGS)}'
ZCC = f'{LIBC}/build/sdk/bin/zcc'
AS = os.environ.get('AS') or shutil.which('sdasz80') or 'sdcc-sdasz80'
CC = os.environ.get('CC') or shutil.which('sdcc') or 'sdcc-sdcc'
if not shutil.which(AS):
    AS = 'sdasz80'

DIR = {'/DIR/ONE': b'1', '/DIR/TWO': b'2', '/DIR/SUB/THREE': b'3', '/TMP/KEEP': b''}


def f32(x):
    """Bits of the float nearest to x"""
    try:
        f = struct.unpack('<f', struct.pack('<f', x))[0]
    except OverflowError:
        f = math.copysign(math.inf, x)
    return struct.unpack('<I', struct.pack('<f', f))[0]


def unf32(bits):
    return struct.unpack('<f', struct.pack('<I', bits))[0]


def f32_exact(string):
    """f32() of a decimal string without rounding twice"""
    want = Fraction(string)
    bits = f32(float(string))
    if bits & 0x7F800000 == 0x7F800000:
        return bits
    near = [b for b in (bits - 1, bits, bits + 1) if 0 <= b & 0x7FFFFFFF < 0x7F800000 and b >= 0]
    return min(near, key=lambda b: (abs(Fraction(unf32(b)) - want), b & 1))


def float_vectors():
    rnd = random.Random(1)
    lines = []

    def rand_float():
        while True:
            x = unf32(rnd.getrandbits(32))
            if math.isfinite(x):
                return x

    values = [0.0, 1.0, -1.0, 0.5, 1.5, 2.5, 0.1, 9.9999, 99999.95, 1e10, 1e-10, 123456.789,
              3.4028234e38, 1.17549435e-38, 1.4e-45, 1e5, 1e6, 999999.5, 0.0001, 0.00001]
    formats = ['%f', '%e', '%g', '%.0f', '%.3f', '%10.2f|', '%-12.4e|', '%+g', '%#g', '%.9g',
               '%012.3f', '%G', '%E', '%.0e', '% .2f', '%.15f', '%#.0f']
    values = [unf32(f32(v)) for v in values]
    for v in values:
        lines += [f'p\t{fmt}\t{f32(v):08x}\t{fmt % v}' for fmt in formats]
    for _ in range(250):
        v, fmt = rand_float(), rnd.choice(formats)
        lines.append(f'p\t{fmt}\t{f32(v):08x}\t{fmt % v}')
    for text in ('inf', '-inf', 'nan'):
        lines.append(f'p\t%f\t{f32(float(text)):08x}\t{text}')

    strings = ['0', '1', '-1', '.5', '5.', '1e5', '1E+5', '1e-5', '3.4028235e38', '1e39', '-1e39',
               '1e-46', '1.4e-45', '1.17549435e-38', '16777217', '16777219', '0.1', '123456789012',
               '00000.00001', '8388608.5', '8388609.5', '0.' + '0' * 30 + '1', '1' + '0' * 30]
    for _ in range(250):
        strings.append(f'{rand_float():.{rnd.randint(0, 14)}e}')
        strings.append(f'{rnd.uniform(-1e4, 1e4):.{rnd.randint(0, 9)}f}')
    lines += [f's\t{s}\t{f32_exact(s):08x}' for s in strings]

    uni = rnd.uniform
    functions = {
        'a': (math.sin, lambda: uni(-20, 20)), 'b': (math.cos, lambda: uni(-20, 20)),
        'c': (math.tan, lambda: uni(-1.5, 1.5)), 'd': (math.asin, lambda: uni(-1, 1)),
        'e': (math.acos, lambda: uni(-1, 1)), 'f': (math.atan, lambda: uni(-50, 50)),
        'h': (math.exp, lambda: uni(-80, 80)), 'i': (math.log, lambda: math.exp(uni(-80, 80))),
        'j': (math.log10, lambda: math.exp(uni(-80, 80))), 'k': (math.sqrt, lambda: abs(rand_float())),
        'm': (math.sinh, lambda: uni(-10, 10)), 'n': (math.cosh, lambda: uni(-10, 10)),
        'o': (math.tanh, lambda: uni(-5, 5)), 'p': (math.floor, lambda: uni(-1e5, 1e5)),
        'q': (math.ceil, lambda: uni(-1e5, 1e5)), 's': (math.fabs, rand_float),
        'u': (lambda x: x, rand_float),
    }
    functions2 = {
        'g': (math.atan2, lambda: (uni(-9, 9), uni(-9, 9))),
        'l': (math.pow, lambda: (uni(0.1, 9), uni(-20, 20))),
        'r': (math.fmod, lambda: (uni(-1e6, 1e6), uni(-50, 50))),
        't': (math.hypot, lambda: (uni(-1e3, 1e3), uni(-1e3, 1e3))),
    }
    for name, (func, arg) in functions.items():
        for _ in range(30):
            x = unf32(f32(arg()))
            lines.append(f'm\t{name}\t{f32(x):08x}\t0\t{f32(func(x)):08x}')
    for name, (func, args) in functions2.items():
        for _ in range(30):
            x, y = (unf32(f32(a)) for a in args())
            lines.append(f'm\t{name}\t{f32(x):08x}\t{f32(y):08x}\t{f32(func(x, y)):08x}')
    rnd.shuffle(lines)
    return lines


# Tests: argv, files, exit status, regex which the output has to match, options
def vectors(part, parts=4):
    return '\n'.join(float_vectors()[part::parts]).encode() + b'\n'


TESTS = {
    'printf': {},
    'printf-nofloat': dict(source='printf', zcc=['--nofloat']),
    'stdio': dict(output=r'(?s)out 5\r?\nline\nc\nerr\ntail$'),
    'stdio-seek': dict(source='stdio', zcc=['-DSEEK'], proposed=True, output=r'(?s).*tail$'),
    'lib': dict(output=r'bye2\nbye1\n$'),
    'posix': dict(argv=['posix', 'first', 'second arg'], programs={'CHILD': 'child'}, files=DIR),
    'posix-proposed': dict(source='posix2', proposed=True, programs={'ZESH': 'zesh'}, files=DIR),
    'regex': {},
    'misc': dict(status=0x100 + 6, output=r'(?s).*assert next\n.*v == 99.*misc\.c'),
    'example': dict(source='../../sdk/example/main', zcc=['--nofloat'], argv=['wc', '/F', '/NO'],
                    files={'/F': b'one two\nthree\n'}, status=1,
                    output=r' +2 +3 +14 /F\n/NO: No such file or directory\n$'),
}
for i in range(4):
    TESTS[f'float-{i}'] = dict(source='float', files={'/VEC': vectors(i)}, output=r'.*ulps.*\n$')


def command(*args):
    res = subprocess.run(args, capture_output=True, text=True)
    if res.returncode:
        raise zsim.Failure(f'{" ".join(args)}\n{res.stdout}{res.stderr}')
    return res.stdout + res.stderr


def build_common():
    os.makedirs(OUT, exist_ok=True)
    command(AS, '-o', f'{OUT}/kernel.rel', f'{HERE}/kernel.s')
    command(CC, '-mz180', '--no-std-crt0', '--nostdlib', f'{OUT}/kernel.rel', '-o', f'{OUT}/kernel.ihx')
    rels = []
    for name in zsim.read_table('proposed.tbl').values():
        base = f'{OUT}/sys_{name}'
        with open(base + '.s', 'w') as f:
            f.write(command('sh', f'{LIBC}/src/sys/mksyscall.sh', f'{HERE}/proposed.tbl', 'sys_' + name))
        command(AS, '-o', base + '.rel', base + '.s')
        rels.append(base + '.rel')
    return rels


def build(source, name, options):
    out = f'{OUT}/{name}.ZEX'
    log = command(ZCC, *options, f'-DSTACK_ARGS={int(STACK_ARGS)}', '-I', f'{HERE}/prog', '-o', out, f'{HERE}/prog/{source}.c')
    if '?ASlink' in log:
        raise zsim.Failure(log)
    with open(out, 'rb') as f:
        return f.read()


def run_test(name, rels, source=None, argv=None, files=None, status=0, output='$', zcc=(),
             proposed=False, programs=None):
    start = time.time()
    text = ''
    try:
        options = [*zcc, *(rels if proposed else [])]
        files = dict(files or {})
        files['/BIN/TEST.ZEX'] = build(source or name, name, options)
        for prog, prog_source in (programs or {}).items():
            files[f'/BIN/{prog}.ZEX'] = build(prog_source, prog_source, [])
        files.setdefault('/TMP/KEEP', b'')
        kernel = zsim.Kernel(f'{OUT}/kernel.ihx', files, stack_args=STACK_ARGS)
        try:
            got = kernel.run('/BIN/TEST.ZEX', argv or [name])
        finally:
            text = kernel.tty.output.decode('latin-1')
        if got != status:
            raise zsim.Failure(f'exit status {got}, not {status}')
        if not re.match(output, text):
            raise zsim.Failure('wrong output')
    except zsim.Failure as e:
        return False, f'FAIL {name}: {e}\n{text}'
    note = text.strip() if name.startswith('float') else ''
    return True, f'ok   {name} ({time.time() - start:.1f} s) {note}'


def check_abi():
    """Constants shared with the kernel, which has them in zlibc"""
    def defines(path):
        text = open(path).read()
        return dict(re.findall(r'#define\s+(\w+)\s+(0x[0-9A-Fa-f]+|\d+)\b', text))

    zlibc = f'{LIBC}/../zlibc/include/bits/fcntl.h'
    if not os.path.exists(zlibc):
        return True, 'skip abi: no zlibc'
    theirs, ours = defines(zlibc), defines(f'{LIBC}/include/fcntl.h')
    raw = defines(f'{LIBC}/src/sys/syscall.h')
    bad = [n for n, v in theirs.items()
           if n.startswith('O_') and n != 'O_ACCMODE' and int(v, 0) != int(ours.get(n, '-1'), 0)]
    bad += [n for n, v in theirs.items() if re.match(r'S_I(F(?!MT)|[RWX]$)', n)
            and int(v, 0) != int(raw.get('K' + n, '-1'), 0)]
    kernel_errno = defines(f'{LIBC}/../../kernel/lib/errno.h')
    bad += [n for n, v in kernel_errno.items() if zsim.E.get(n) != int(v, 0)]
    return not bad, 'FAIL abi: ' + ' '.join(bad) if bad else 'ok   abi'


def main():
    names = sys.argv[1:] or list(TESTS)
    try:
        rels = build_common()
    except zsim.Failure as e:
        print(e)
        return 1
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        jobs = [pool.submit(check_abi)] + [pool.submit(run_test, n, rels, **TESTS[n]) for n in names]
        for job in concurrent.futures.as_completed(jobs):
            good, text = job.result()
            failed += not good
            print(text, flush=True)
    print(f'{len(jobs) - failed} of {len(jobs)} tests passed, STACK_ARGS={int(STACK_ARGS)}')
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
