#!/usr/bin/env python3
"""只用本地样本模拟中断、重试和校验失败，不连接手机。"""
import contextlib
import io
import os
from pathlib import Path
import runpy
import tempfile

root = Path(__file__).resolve().parents[1]
os.umask(0o077)
lab = runpy.run_path(str(root/'scripts/lab'))['snapshot'].__globals__
sample = root/'runs/20261212-231609-cq1m6x2t'
info = dict(line.split('=',1) for line in (sample/'status.txt').read_text().splitlines())

def fake_adb(*args):
    index = int(args[-1][-1])
    if index == 1 and interrupted:
        raise RuntimeError('simulated stop')
    return (sample/f'lpdump-{index}.txt').read_text()

with tempfile.TemporaryDirectory(dir=root, prefix='.test-progress-') as folder:
    base = Path(folder)
    (base/'PROGRESS.md').write_text('offline test')
    lab.update(ROOT=base, RUNS=base/'runs', LOGS=base/'logs', adb=fake_adb, status=lambda:info)
    with contextlib.redirect_stdout(io.StringIO()):
        interrupted = True
        try:
            lab['snapshot'](info)
        except RuntimeError as exc:
            assert str(exc) == 'simulated stop'
        else:
            raise AssertionError('missing simulated stop')
        partial, = lab['RUNS'].glob('*.partial')
        assert sorted(x.name for x in partial.iterdir()) == ['lpdump-0.txt','status.txt']
        interrupted = False
        lab['snapshot'](info)
        good, = lab['RUNS'].glob('*/SHA256SUMS')
        with contextlib.redirect_stdout(io.StringIO()) as buf:
            lab['resume']()
        assert partial.name in buf.getvalue() and good.parent.name in buf.getvalue()
        (good.parent/'status.txt').write_text('damaged')
        with contextlib.redirect_stdout(io.StringIO()) as buf:
            lab['resume']()
        assert '校验失败' in buf.getvalue() and '最近一次校验通过的快照' not in buf.getvalue()
print('PASS: partial data retained, retry completed, corrupt snapshot excluded')
