#!/usr/bin/env python3
"""Recount the v1 acceptance sample, optionally using one Actions run."""
import argparse
from collections import Counter
from pathlib import Path
import re
import zipfile

TABLE = Path(__file__).resolve().parents[1] / 'docs/PORTING-SCORE.md'
GROUPS = ('系统', '驱动', '工具链', '应用', 'NEC8')
SHARDS = {'host': 3, 'qemu-desktop': 6, 'qemu-storage': 2, 'qemu-platform': 1, 'qemu-network': 3}
JOB = re.compile(r'\d+_Regression \(([\w-]+) (\d+)_(\d+)\)\.txt')
RESULT = re.compile(rb'^\S+Z (PASS|FAIL) ([\w.-]+)\r?$', re.M)


def read_checks(names, read):
    checks = {}
    expected = {(suite, part, count) for suite, count in SHARDS.items()
                for part in range(1, count + 1)}
    for name in names:
        match = JOB.fullmatch(name)
        if not match:
            continue
        suite, part, count = match.groups()
        key = suite, int(part), int(count)
        results = RESULT.findall(read(name))
        if key not in expected or not results:
            raise ValueError(f'重复、未知或空分组 {name}')
        expected.remove(key)
        for status, raw in results:
            label = raw.decode()
            if label in checks:
                raise ValueError(f'重复检查 {label}')
            checks[label] = status == b'PASS'
    if expected:
        raise ValueError(f'缺少分组 {sorted(expected)}')
    return checks


def load(path):
    if path.is_dir():
        return read_checks((p.name for p in path.iterdir()), lambda n: (path/n).read_bytes())
    with zipfile.ZipFile(path) as archive:
        return read_checks(archive.namelist(), archive.read)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--logs', type=Path, help='Actions log ZIP or extracted directory')
    args = parser.parse_args()
    checks = load(args.logs) if args.logs else None
    counts = {group: Counter() for group in GROUPS}
    if checks is not None:
        print(f'CI {sum(checks.values())}/{len(checks)}')
    for row in TABLE.read_text().splitlines():
        if not row.startswith('| ') or row.startswith(('| 组别 ', '| ---')):
            continue
        group, title, recorded, evidence = (s.strip() for s in row.strip('|').split('|'))
        if recorded not in ('通过', '失败', '待验'):
            raise ValueError(row)
        state = recorded
        if checks is not None and not evidence.startswith('手工'):
            results = [checks.get(name) for name in evidence.split()]
            state = '失败' if False in results else '待验' if None in results else '通过'
            if state != recorded:
                print(f'{group} {title} {recorded} → {state}')
        counts[group][state] += 1
    total = Counter()
    for group, values in counts.items():
        if sum(values.values()) != 10:
            raise ValueError(f'{group} v1 必须有 10 项')
        total.update(values)
        print(f"{group} {values['通过']}/10  失败 {values['失败']}  待验 {values['待验']}")
    print(f"合计 {total['通过']}/50  失败 {total['失败']}  待验 {total['待验']}  {total['通过']*2}/100")


if __name__ == '__main__':
    main()
