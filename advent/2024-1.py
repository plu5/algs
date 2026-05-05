def parse_raw_into_lists(raw):
    list1 = []
    list2 = []
    for line in raw.splitlines():
        str_nums = line.split('   ')
        if len(str_nums) == 2:
            list1.append(int(str_nums[0]))
            list2.append(int(str_nums[1]))
    return (list1, list2)


def calc_total_distance(lists):
    total = 0
    for one, two in zip(*lists):
        total += abs(one - two)
    return total


def part1(raw):
    lists = parse_raw_into_lists(raw)
    for lst in lists:
        lst.sort()
    return calc_total_distance(lists)


def part2(raw):
    lists = parse_raw_into_lists(raw)
    similarity_score = 0
    for item in lists[0]:
        similarity_score += item * lists[1].count(item)
    return similarity_score


sample = """\
3   4
4   3
2   5
1   3
3   9
3   3
"""

actual = """\
"""

if __name__ == '__main__':
    print("Part 1 sample:", part1(sample))
    print("Part 1 actual:", part1(actual))
    print("Part 2 sample:", part2(sample))
    print("Part 2 actual:", part2(actual))
