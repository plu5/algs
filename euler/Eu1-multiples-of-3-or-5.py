#!/usr/bin/env python3
# 2026-05-08 05:10
def multiplesOf3Or5(upTo):
    sum = 0
    for n in range(1, upTo):
        if n % 3 == 0 or n % 5 == 0:
            sum += n
    return sum


def multiplesOf3Or5OneLiner(upTo):
    return sum(n for n in range(1, upTo) if n % 3 == 0 or n % 5 == 0)


def multiplesOf3Or5ArithmeticSeries(upTo):
    def sumSeries(d, maximum):
        n = maximum // d
        return int((n / 2) * (d + n * d))

    max = upTo - 1
    return sumSeries(3, max) + sumSeries(5, max) - sumSeries(15, max)


if __name__ == '__main__':
    def v(funcs, args, expected=None):
        for f in funcs:
            res = f(*args)
            if expected is not None:
                assert res == expected, f'{res} != {expected} ({f.__name__})'
            print(f'{f.__name__}{args} -> {res}')

    funcs = [y for x, y in globals().items() if x.startswith('multiplesOf3Or5')]
    v(funcs, (10,), 23)
    v(funcs, (1000,))
