#!/usr/bin/env python3
"""Recount the v1 acceptance sample, optionally using one Actions run."""
import argparse
import csv
from collections import Counter
from pathlib import Path
import re
import zipfile

TABLE = Path(__file__).resolve().parents[1] / 'docs/PORTING-SCORE.md'
GROUPS = ('系统', '驱动', '工具链', '应用', 'NEC8')
SHARDS = {'host': 3, 'qemu-desktop': 6, 'qemu-storage': 2, 'qemu-platform': 1, 'qemu-network': 3}
JOB = re.compile(r'\d+_Regression \(([\w-]+) (\d+)_(\d+)\)\.txt')
# Each job checks out this repository first, followed by fasm2 and
# (in desktop jobs) the upstream 32-bit tree. Use only the first SHA.
HEAD = re.compile(rb'^\S+Z ([a-f0-9]{40})\r?$', re.M)
RESULT = re.compile(rb'^\S+Z (PASS|FAIL) ([\w.-]+)\r?$', re.M)


def read_checks(names, read):
    checks = {}
    revision = None
    suites = {suite: Counter() for suite in SHARDS}
    expected = {(suite, part, count) for suite, count in SHARDS.items()
                for part in range(1, count + 1)}
    for name in names:
        match = JOB.fullmatch(name)
        if not match:
            continue
        suite, part, count = match.groups()
        key = suite, int(part), int(count)
        log = read(name)
        head = HEAD.search(log)
        if not head or b'Cleaning up orphan processes' not in log:
            raise ValueError(f'无法核实检出版本或日志结尾 {name}')
        if revision is None:
            revision = head[1].decode()
        elif revision != head[1].decode():
            raise ValueError(f'检出版本不一致 {name}')
        results = RESULT.findall(log)
        if key not in expected or not results:
            raise ValueError(f'重复、未知或空分组 {name}')
        expected.remove(key)
        for status, raw in results:
            label = raw.decode()
            if label in checks:
                raise ValueError(f'重复检查 {label}')
            checks[label] = status == b'PASS'
            suites[suite][status] += 1
    if expected:
        raise ValueError(f'缺少分组 {sorted(expected)}')
    return revision, suites, checks


def load(path):
    if path.is_dir():
        return read_checks((p.name for p in path.iterdir()), lambda n: (path/n).read_bytes())
    with zipfile.ZipFile(path) as archive:
        return read_checks(archive.namelist(), archive.read)


def compare(old, new):
    shared = old.keys() & new.keys()
    return {
        '新增通过': {k for k in new.keys() - old.keys() if new[k]},
        '新增失败': {k for k in new.keys() - old.keys() if not new[k]},
        '恢复通过': {k for k in shared if new[k] and not old[k]},
        '转为失败': {k for k in shared if old[k] and not new[k]},
        '本轮缺失': old.keys() - new.keys(),
    }


def development_coverage(rows, show_remaining):
    """Count recorded original-path guest runs separately from v1 and historical CI."""
    with TABLE.with_name('PROGRAM-PATHS.csv').open(newline='') as source:
        paths = {row['install_path'] for row in csv.DictReader(source)
                 if row['original_target'].startswith('programs/develop/')}
    covered = set()
    start = rows.index('| 路径 | 验证行为 | 结果 |') + 2
    for row in rows[start:]:
        if not row.startswith('| '):
            break
        name, behavior, result = (s.strip() for s in row.strip('|').split('|'))
        path = name.strip('`')
        if path not in paths or path in covered or not behavior or result != '通过':
            raise ValueError(f'开发路径实测记录不符 {row}')
        covered.add(path)
    summary = f'本地 QEMU 从 {len(paths)} 个原版开发路径中的 {len(covered)} 个启动'
    if not any(row.startswith(summary) for row in rows):
        raise ValueError(f'开发路径汇总应为 {summary}')
    print(f'原路径启动并完成指定操作（本地记录，独立于计分表） {len(covered)}/{len(paths)}'
          f'  {len(covered)/len(paths):.1%}  未记录 {len(paths - covered)}')
    if show_remaining:
        for path in sorted(paths - covered):
            print('  ', path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--logs', type=Path, help='Actions log ZIP or extracted directory')
    parser.add_argument('--compare-logs', type=Path, help='previous complete run to compare with --logs')
    parser.add_argument('--remaining', action='store_true', help='list failed and unverified acceptance items')
    args = parser.parse_args()
    if args.compare_logs and not args.logs:
        parser.error('--compare-logs requires --logs')
    counts = {group: Counter() for group in GROUPS}
    checks = None
    sampled = set()
    remaining = []
    sources = {"自动": Counter(), "手工": Counter()}
    if args.logs:
        revision, suites, checks = load(args.logs)
        print(f'CI {sum(checks.values())}/{len(checks)}  {revision}')
        for suite, results in suites.items():
            print(f"  {suite} {results[b'PASS']}/{sum(results.values())}")
        for label, passed in sorted(checks.items()):
            if not passed:
                print(f'  FAIL {label}')
        if args.compare_logs:
            previous, _, old = load(args.compare_logs)
            print(f'对比 {previous}  {sum(old.values())}/{len(old)}')
            for label, names in compare(old, checks).items():
                print(f'  {label} {len(names)}', *sorted(names))
    rows = TABLE.read_text().splitlines()
    start = rows.index('| 组别 | 验收项 | 状态 | CI 检查名或手工证据 |') + 2
    for row in rows[start:]:
        if not row.startswith('| '):
            break
        group, title, recorded, evidence = (s.strip() for s in row.strip('|').split('|'))
        if recorded not in ('通过', '失败', '待验'):
            raise ValueError(row)
        state = recorded
        manual = evidence.startswith('手工')
        if not manual:
            sampled.update(evidence.split())
        if checks is not None and not manual:
            results = [checks.get(name) for name in evidence.split()]
            state = '失败' if False in results else '待验' if None in results else '通过'
            if state != recorded:
                print(f'{group} {title} {recorded} → {state}')
        if state != '通过':
            remaining.append((state, group, title))
        sources["手工" if manual else "自动"][state] += 1
        counts[group][state] += 1
    total = Counter()
    def verify_summary(group, values):
        passed, failed, pending = (values[key] for key in ('通过', '失败', '待验'))
        expected = (f'| {group} | {passed}/{sum(values.values())} | {failed} | '
                    f'{pending} | {failed+pending} |')
        if checks is None and expected not in rows:
            raise ValueError(f'汇总与逐项记录不符，应为 {expected}')

    for group, values in counts.items():
        if sum(values.values()) != 10:
            raise ValueError(f'{group} v1 必须有 10 项')
        verify_summary(group, values)
        total.update(values)
        print(f"{group} {values['通过']}/10  失败 {values['失败']}  待验 {values['待验']}")
    verify_summary("合计", total)
    if checks is not None:
        print(f"计分表引用的独立检查 通过 {sum(bool(checks.get(k)) for k in sampled)}/{len(sampled)}"
              f"  缺失 {len(sampled - checks.keys())}")
    for source, values in sources.items():
        print(f"{source} 通过 {values['通过']}/{sum(values.values())}  失败 {values['失败']}  待验 {values['待验']}")
    print(f"合计 {total['通过']}/50  失败 {total['失败']}  待验 {total['待验']}  {total['通过']*2}/100")
    if args.remaining:
        for index, row in enumerate(sorted(remaining), 1):
            print(f'{index:2}.', *row)
    development_coverage(rows, args.remaining)


if __name__ == '__main__':
    main()
