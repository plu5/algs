import re

# mul(X,Y), where X and Y are each 1-3 digit numbers
mul_regex = r'mul\(([0-9]{1,3}),([0-9]{1,3})\)'


def part1(raw):
    tuples = re.findall(mul_regex, raw)
    res = 0
    for t in tuples:
        res += int(t[0]) * int(t[1])
        # print(t[0], '*', t[1])
    return res


def part2(raw):
    i = 0
    res = 0
    while -1 < i < len(raw):
        j = raw.find("don't()", i)
        sub = raw[i:j]
        res += part1(sub)
        i = raw.find("do()", j)
    return res


sample = """\
xmul(2,4)%&mul[3,7]!@^do_not_mul(5,5)+mul(32,64]then(mul(11,8)mul(8,5))
"""

sample2 = """\
xmul(2,4)&mul[3,7]!^don't()_mul(5,5)+mul(32,64](mul(11,8)undo()?mul(8,5))
"""

actual = """\
"""

if __name__ == '__main__':
    print("Part 1 sample:", part1(sample))
    print("Part 1 actual:", part1(actual))
    print("Part 2 sample:", part2(sample))
    print("Part 2 sample2:", part2(sample2))
    print("Part 2 actual:", part2(actual))
