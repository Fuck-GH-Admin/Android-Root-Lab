#!/usr/bin/env python3
"""比对源码压缩包和已解压文件的内容与链接目标，忽略权限与时间戳。"""
from pathlib import Path
import os
import tarfile

base = Path(__file__).resolve().parents[1]/'Android-Root-Lab-firmware/SH-51A/03.00.02'
source = base/'source'
files = links = 0
with tarfile.open(base/'SH-51A_030002.tar.gz','r|gz') as archive:
    for entry in archive:
        rel = Path(entry.name).relative_to('SH-51A_030002')
        if '..' in rel.parts:
            raise SystemExit('Invalid path')
        target = source/rel
        if entry.isdir():
            ok = target.is_dir() and not target.is_symlink()
        elif entry.issym():
            ok = target.is_symlink() and Path(os.readlink(target)) == Path(entry.linkname)
            links += 1
        elif entry.isfile():
            ok = target.is_file() and not target.is_symlink() and target.stat().st_size == entry.size
            if ok:
                with archive.extractfile(entry) as stream, target.open('rb') as disk:
                    while block := stream.read(1048576):
                        if block != disk.read(len(block)):
                            ok = False
                            break
            files += 1
        else:
            ok = False
        if not ok:
            raise SystemExit(f'不匹配 {entry.name}')
print(f'源码内容校验通过，共 {files} 个普通文件和 {links} 个符号链接。')
