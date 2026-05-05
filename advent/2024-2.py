def parse_raw_into_lists(raw):
    lists = []
    for line in raw.splitlines():
        lists.append([int(n) for n in line.split(' ')])
    return lists


def both_neg_or_both_pos(n1, n2):
    if (n1 < 0 and n2 < 0) or (n1 > 0 and n2 > 0):
        return True
    return False


def report_is_safe(report):
    prev = None
    delta = None
    for i, level in enumerate(report):
        if prev is None:
            prev = level
            continue
        else:
            prev_delta = delta
            delta = prev - level
            delta_valid = (True if prev_delta is None else
                           both_neg_or_both_pos(delta, prev_delta))
            # 1. adjacent levels differ by at least one and at most three
            # 2. levels are either all increasing or all decreasing
            if 1 <= abs(delta) <= 3 and delta_valid:
                if i == len(report) - 1:  # last level in report
                    return True
                prev = level
                # print('safe', n)
                continue
            else:
                # print('unsafe', n, prev, delta, prev_delta)
                return False


def part1(raw):
    reports = parse_raw_into_lists(raw)
    count_safe = 0
    for report in reports:
        count_safe += 1 if report_is_safe(report) else 0
    return count_safe


def part2(raw):
    reports = parse_raw_into_lists(raw)
    count_safe = 0
    for report in reports:
        if report_is_safe(report):
            count_safe += 1
            continue
        else:  # allow one bad level
            for i in range(len(report)):
                copy = report.copy()
                del copy[i]
                if report_is_safe(copy):
                    count_safe += 1
                    break
    return count_safe


sample = """\
7 6 4 2 1
1 2 7 8 9
9 7 6 2 1
1 3 2 4 5
8 6 4 4 1
1 3 6 7 9
"""

actual = """\
"""


if __name__ == '__main__':
    print("Part 1 sample:", part1(sample))
    print("Part 1 actual:", part1(actual))
    print("Part 2 sample:", part2(sample))
    print("Part 2 actual:", part2(actual))
