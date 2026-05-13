#!/usr/bin/env python3
# 2026-05-08 04:37
def sumOddSquares(numSquares):
    sum = 0
    for n in range(1, numSquares + 1):
        s = n ** 2
        if s % 2 != 0:
            sum += s
    return sum


if __name__ == '__main__':
    def v(funcs, args, expected=None):
        for f in funcs:
            res = f(*args)
            if expected is not None:
                assert res == expected, f'{res} != {expected} ({f.__name__})'
            print(f'{f.__name__}{args} -> {res}')

    funcs = [y for x, y in globals().items() if x.startswith('sumOddSquares')]
    v(funcs, (5,), 35)
    v(funcs, (128000,))
    v(funcs, (433000,))
