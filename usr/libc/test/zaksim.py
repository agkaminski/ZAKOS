#!/usr/bin/env python3
"""The same tests on ZAKOS itself, in the ZAKSIM simulator of the computer
(https://github.com/agkaminski/ZAKSIM).

usage: zaksim.py zaksim zakos [test...]

zaksim is the program, zakos the directory with compiled ZAKOS. Everything
which works with the present system calls is run, after "make test" built it.
"""

import concurrent.futures
import os
import re
import struct
import subprocess
import sys
import time

import run
import zsim

SECONDS = int(os.environ.get('SECONDS_LIMIT', '400'))     # of the simulated time
SECTOR, SECTORS, CLUSTERS = 512, 2880, 2847


def fat12(files):
    """Image of a 1.44 MB floppy disk"""
    fat = [0xFF0, 0xFFF]
    data = bytearray()

    def store(content):
        if not content:
            return 0
        first = len(fat)
        n = (len(content) + SECTOR - 1) // SECTOR
        fat.extend(range(first + 1, first + n))
        fat.append(0xFFF)
        data.extend(content.ljust(n * SECTOR, b'\0'))
        return first

    def entry(name, attr, cluster, size):
        base, _, ext = name.partition('.')
        name = b'..'.ljust(11) if name == '..' else b'.'.ljust(11) if name == '.' else \
            base.ljust(8).encode() + ext.ljust(3).encode()
        assert len(name) == 11
        return struct.pack('<11sB10xHHHI', name, attr, 0, 0x5A21, cluster, size)

    tree = {}
    for path, content in files.items():
        node = tree
        *dirs, name = path.strip('/').split('/')
        for d in dirs:
            node = node.setdefault(d, {})
        node[name] = content

    def directory(node, parent):
        """Every directory below the root is one cluster, 16 entries"""
        own = len(fat)
        if parent is not None:
            fat.append(0xFFF)
            data.extend(bytes(SECTOR))
        entries = b''
        if parent is not None:
            entries = entry('.', 0x10, own, 0) + entry('..', 0x10, parent, 0)
        me = own if parent is not None else 0
        for name, content in node.items():
            if isinstance(content, dict):
                entries += entry(name, 0x10, directory(content, me), 0)
            else:
                entries += entry(name, 0x20, store(content), len(content))
        if parent is None:
            return entries
        assert len(entries) <= SECTOR
        data[(own - 2) * SECTOR:(own - 1) * SECTOR] = entries.ljust(SECTOR, b'\0')
        return own

    root = directory(tree, None).ljust(224 * 32, b'\0')
    assert len(fat) - 2 <= CLUSTERS
    fat += [0] * (CLUSTERS + 2 - len(fat) + 1)
    table = bytearray()
    for a, b in zip(fat[::2], fat[1::2]):
        table += bytes((a & 0xFF, a >> 8 | (b & 0xF) << 4, b >> 4))
    table = bytes(table).ljust(9 * SECTOR, b'\0')[:9 * SECTOR]
    boot = b'\xEB\x3C\x90' + b'ZAKOS   ' + struct.pack(
        '<HBHBHHBHHHII', SECTOR, 1, 1, 2, 224, SECTORS, 0xF0, 9, 18, 2, 0, 0)
    boot += struct.pack('<BBBI11s8s', 0, 0, 0x29, 1, b'ZAKOS      ', b'FAT12   ')
    boot = boot.ljust(510, b'\0') + b'\x55\xAA'
    return (boot + 2 * table + root + data).ljust(SECTORS * SECTOR, b'\0')


def read(path):
    with open(path, 'rb') as f:
        return f.read()


def run_test(zaksim, zakos, name, runner, source=None, argv=None, files=None, status=0,
             output='$', zcc=(), proposed=False, programs=None):
    start = time.time()
    text = ''
    try:
        files = dict(files or {})
        files['/BOOT/KERNEL.IMG'] = read(f'{zakos}/kernel/kernel.bin')
        files['/BOOT/INIT.ZEX'] = read(f'{zakos}/usr/init/init.bin')
        files['/BOOT/INIT.INI'] = b'T/DEV/UART1\nX/BIN/RUNNER.ZEX\n'
        files['/DEV/KEEP'] = b''
        files['/BIN/RUNNER.ZEX'] = runner
        files['/BIN/TEST.ZEX'] = run.build(source or name, name, zcc)
        files['/RUN.TXT'] = ''.join(a + '\n' for a in argv or [name]).encode()
        for prog, prog_source in (programs or {}).items():
            files[f'/BIN/{prog}.ZEX'] = run.build(prog_source, prog_source, [])
        files.setdefault('/TMP/KEEP', b'')
        image = f'{run.OUT}/{name}.img'
        with open(image, 'wb') as f:
            f.write(fat12(files))
        sim = subprocess.Popen(
            [zaksim, '--headless', '--speed', '0', '--seconds', str(SECONDS), '--usb', 'stdio',
             '--floppy', image, f'{zakos}/bootloader/bootloader.bin'],
            stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        done = None
        while done is None:
            chunk = os.read(sim.stdout.fileno(), 4096)
            if not chunk:
                break
            text += chunk.decode('latin-1')
            done = re.search(r'\[(exit|signal|exec: |fork: |wait: |no .*: ) ?(\d+)\]', text)
        sim.kill()
        sim.wait()
        # From the terminal: what is before [start] comes from the kernel
        text = re.sub(r'alive \d+\r\n', '', text).replace('\r', '')
        if done is None:
            raise zsim.Failure('did not end')
        text = text[text.index('[start]\n') + 8:] if '[start]\n' in text else text
        want = f'signal {status - 0x100}' if status >= 0x100 else f'exit {status}'
        got, _, _ = text.rpartition('[')
        if done[0].replace('  ', ' ') != f'[{want}]':
            raise zsim.Failure(f'{done[0]}, not [{want}]')
        if not re.match(output, got):
            raise zsim.Failure('wrong output')
    except zsim.Failure as e:
        return False, f'FAIL {name}: {e}\n{text}'
    note = got.strip() if name.startswith('float') else ''
    return True, f'ok   {name} ({time.time() - start:.1f} s) {note}'


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    zaksim, zakos = map(os.path.abspath, sys.argv[1:3])
    names = sys.argv[3:] or [n for n, t in run.TESTS.items() if not t.get('proposed')]
    os.makedirs(run.OUT, exist_ok=True)
    runner = run.build('runner', 'runner', ['--nofloat'])
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        jobs = [pool.submit(run_test, zaksim, zakos, n, runner, **run.TESTS[n]) for n in names]
        for job in concurrent.futures.as_completed(jobs):
            good, text = job.result()
            failed += not good
            print(text, flush=True)
    print(f'{len(jobs) - failed} of {len(jobs)} tests passed on ZAKOS')
    return failed != 0


if __name__ == '__main__':
    sys.exit(main())
