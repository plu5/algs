#!/usr/bin/env python3
# 2026-05-07 13:10
"""Get the indices of two items in a list of ints NUMS that sum up to TARGET
"""


def twoSum(nums, target):
    """Time: O(n²), space: O(1)"""
    for i, a in enumerate(nums):
        for j, b in enumerate(nums):
            if i != j and a + b == target:
                return [i, j]


def twoSum2(nums, target):
    """Time: O(n), space: O(n)"""
    lookingfor = {}
    for i, a in enumerate(nums):
        r = lookingfor.get(a, None)
        if r is None:
            lookingfor[target-a] = i
        else:
            return [r, i]


def twoSumStandard(nums, target):
    """Time: O(n), space: O(n)"""
    seen = {}
    for i, a in enumerate(nums):
        b = target - a
        if b in seen:
            return [seen[b], i]
        seen[a] = i
    return []


if __name__ == '__main__':
    def v(funcs, args, expected):
        for f in funcs:
            res = f(*args)
            assert res == expected, f'{res} != {expected} ({f.__name__})'

    funcs = [y for x, y in globals().items() if x.startswith('twoSum')]
    v(funcs, ([2, 7, 11, 15], 9), [0, 1])
    v(funcs, ([3, 2, 4], 6),      [1, 2])
    v(funcs, ([3, 3], 6),         [0, 1])
    v(funcs, ([-3, 4, 3, 90], 0),         [0, 2])
    print("Tests passed")
