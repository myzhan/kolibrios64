#!/usr/bin/env python3
"""Recount the v1 acceptance sample, optionally using one Actions run."""
import argparse
import csv
from collections import Counter
from pathlib import Path
import re
import runpy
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


def suite_outcome(names, checks):
    if not names or checks is None:
        return '无专项' if not names else '未复算'
    if any(checks.get(name) is False for name in names):
        return '失败'
    if any(name not in checks for name in names):
        return '缺检查'
    return '通过'


def compare_paths(previous, targets, covered):
    with previous.open(encoding='utf-8-sig', newline='') as source:
        reader = csv.DictReader(source)
        if not {'原版安装路径', '原路径操作记录'} <= set(reader.fieldnames or ()):
            raise ValueError('请使用 --export-paths 导出的 CSV')
        old = {}
        for row in reader:
            path = row['原版安装路径']
            state = row['原路径操作记录']
            if path in old or state not in ('通过', '未记录'):
                raise ValueError(f'重复路径或无效操作记录 {path}')
            old[path] = state == '通过'
    if old.keys() != targets.keys():
        raise ValueError(f'两轮原版安装路径不同，无法同口径比较 {sorted(old.keys() ^ targets.keys())}')
    before = {path for path, passed in old.items() if passed}
    delta = len(covered) - len(before)
    print(f'原路径操作记录 {len(before)}/{len(targets)} → {len(covered)}/{len(targets)}  '
          f'净变化 {delta:+d} 项  {100*delta/len(targets):+.1f} 个百分点')
    for label, paths in [('新增记录', covered.keys() - before), ('移除记录', before - covered.keys())]:
        print(f'  {label} {len(paths)}')
        for path in sorted(paths):
            print('   ', path)


def path_coverage(rows, show_remaining, export_paths=None, checks=None, revision='', previous_paths=None):
    """Keep the install map, guest checks and v1 score on separate denominators."""
    with TABLE.with_name('PROGRAM-PATHS.csv').open(newline='') as source:
        entries = list(csv.DictReader(source))
    targets = {row['install_path']: row['native_payload'] for row in entries}
    if not targets or '' in targets or len(targets) != len(entries):
        raise ValueError('原版安装路径为空或重复')
    paths = {row['install_path'] for row in entries
             if row['original_target'].startswith('programs/develop/')}
    if not paths:
        raise ValueError('缺少原版开发路径')
    for title, names in [('原版发行脚本的固定程序路径', targets), ('其中的开发工具路径', paths)]:
        missing = sorted(name for name in names if not targets[name])
        matched = len(names) - len(missing)
        fraction = f'{matched}/{len(names)}'
        percent = f'{matched/len(names):.1%}' if missing else '100%'
        prefix = f'| {title} | {fraction} | {percent} |'
        if not any(row.startswith(prefix) for row in rows):
            raise ValueError(f'安装路径汇总应为 {prefix}')
        print(f'{title}（CSV 映射） {fraction}  {percent}  未映射 {len(missing)}')
        if show_remaining:
            for name in missing:
                print('  ', name)
    covered = {}
    header = '| 路径 | 验证行为 | 结果 |'
    if header not in rows:
        raise ValueError('未找到原路径操作记录')
    for start, line in enumerate(rows):
        if line != header:
            continue
        for row in rows[start+2:]:
            if not row.startswith('| '):
                break
            name, behavior, result = (s.strip() for s in row.strip('|').split('|'))
            path = name.strip('`')
            if not targets.get(path) or path in covered or not behavior or result != '通过':
                raise ValueError(f'原路径实测记录不符 {row}')
            covered[path] = behavior

    # Require a runnable suite for each recorded path and vice versa. A
    # similarly named test in an older CI job may exercise a different binary.
    runner = runpy.run_path(str(TABLE.parents[1]/'tools/check-develop-workflows.py'))
    groups, suites = runner['GROUPS']['all']
    programs = runner['targets'](groups, suites)
    ci = (runner['ROOT']/'tools/check-ci.sh').read_text()
    jobs = {}
    recipes = {}
    for suite, names in suites.items():
        script = runner['TESTS']/f'check-{suite}.py'
        if not script.is_file():
            raise ValueError(f'缺少复验脚本 {script}')
        relative = str(script.relative_to(runner['ROOT']))
        label = 'thread-example' if suite == 'thread' else suite
        invocation = rf'^ +run_check {re.escape(label)} +[^\n]* {re.escape(relative)}(?: |$)'
        if not re.search(invocation, ci, re.M):
            raise ValueError(f'CI 未登记 {label} {relative}')
        for name in names:
            recipes.setdefault(programs[name], []).append(relative)
            jobs.setdefault(programs[name], []).append(label)
    if recipes.keys() != covered.keys():
        raise ValueError(f'复验脚本与操作记录不符 {sorted(recipes.keys() ^ covered.keys())}')

    # Keep the original source directory as the category. For example,
    # DGEN_OPEN is installed under EMUL, but is built by programs/fs.
    categories = {}
    for entry in entries:
        category = entry['original_target'].split('/')[1]
        categories.setdefault(category, set()).add(entry['install_path'])
    print('原路径启动并完成指定操作（本地记录，独立于计分表）')
    for group, names in [('合计', set(targets)), *sorted(categories.items())]:
        passed = len(covered.keys() & names)
        missing = len(names) - passed
        fraction = f'{passed}/{len(names)}'
        percent = f'{passed/len(names):.1%}'
        summary = f'| {group} | {fraction} | {percent} | {missing} |'
        if summary not in rows:
            raise ValueError(f'原路径实测汇总应为 {summary}')
        if show_remaining or passed:
            print(f'  {group}  {fraction}  {percent}  未记录 {missing}')

    unmapped = sum(not value for value in targets.values())
    print(f'已记录 {len(covered)}  已映射待核对 {len(targets)-unmapped-len(covered)}  '
          f'未映射 {unmapped}  对应复验专项 {len(suites)}')
    if previous_paths:
        compare_paths(previous_paths, targets, covered)

    # Older runs may use earlier versions of the same script. Report
    # matching job names separately, never backfill the local evidence.
    outcomes = {path: suite_outcome(jobs.get(path), checks) for path in targets}
    if checks is not None:
        totals = Counter(outcomes.values())
        print(f"同名 CI 专项对应路径 通过 {totals['通过']}/{len(targets)}  "
              f"失败 {totals['失败']}  缺检查 {totals['缺检查']}  无专项 {totals['无专项']}")
        if show_remaining:
            for path, result in sorted(outcomes.items()):
                if result in ('缺检查', '失败'):
                    print('  ', path, result, ' '.join(k for k in jobs[path] if not checks.get(k)))

    if export_paths:
        with export_paths.open('w', encoding='utf-8-sig', newline='') as stream:
            out = csv.writer(stream)
            out.writerow(['原版源码目录', '原版构建目标', '原版安装路径', '64 位产物',
                          '安装映射', '原路径操作记录', '验证行为', '复验脚本',
                          '对应 CI 检查', '同名专项结果', '复算的 CI 版本'])
            for entry in entries:
                path = entry['install_path']
                source = entry['original_target']
                payload = targets[path]
                out.writerow([source.split('/')[1], source, path, payload,
                              '已映射' if payload else '缺失',
                              '通过' if path in covered else '未记录', covered.get(path, ''),
                              ' '.join(recipes.get(path, [])), ' '.join(jobs.get(path, [])),
                              outcomes[path], revision])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--logs', type=Path, help='Actions log ZIP or extracted directory')
    parser.add_argument('--compare-logs', type=Path, help='previous complete run to compare with --logs')
    parser.add_argument('--remaining', action='store_true', help='list failed and unverified acceptance items')
    parser.add_argument('--compare-paths', type=Path, metavar='CSV',
                        help='compare recorded operations with an earlier --export-paths CSV')
    parser.add_argument('--export-paths', type=Path, metavar='CSV',
                        help='export installed paths and recorded local QEMU workflows')
    parser.add_argument('--export-checks', type=Path, metavar='CSV',
                        help='export the 50 acceptance items with evidence and outstanding checks')
    args = parser.parse_args()
    if args.compare_logs and not args.logs:
        parser.error('--compare-logs requires --logs')
    counts = {group: Counter() for group in GROUPS}
    revision = ''
    checks = None
    sampled = set()
    remaining = []
    items = []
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
        details = []
        if checks is not None and not manual:
            for name in evidence.split():
                if name not in checks:
                    details.append(f'{name} 缺失')
                elif not checks[name]:
                    details.append(f'{name} 失败')
        items.append([group, title, state, '手工' if manual else '自动', evidence,
                      revision if checks is not None and not manual else '', '，'.join(details)])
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
    path_coverage(rows, args.remaining, args.export_paths, checks, revision, args.compare_paths)
    if args.export_checks:
        with args.export_checks.open('w', encoding='utf-8-sig', newline='') as stream:
            out = csv.writer(stream)
            out.writerow(['验收组', '验收项', '状态', '方式', 'CI 检查名或手工证据', '复算的 CI 版本', '未通过的检查'])
            out.writerows(items)


if __name__ == '__main__':
    main()
