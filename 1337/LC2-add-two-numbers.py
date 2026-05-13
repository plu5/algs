#!/usr/bin/env python3
# 2026-05-09 17:37
from copy import deepcopy


class N:
    def __init__(self, *args):
        n = self
        for i in range(len(args)):
            n.val = args[i]
            n.next = N(args[i+1]) if i+1 < len(args) else None
            n = n.next

    def __repr__(self):
        nodes = []
        n = self
        cycle = None
        while n:
            if n in nodes:
                cycle = n
                break
            nodes.append(n)
            n = n.next
        vals = ', '.join(str(n.val) for n in nodes)
        vals += f", cycles to {cycle.val}" if cycle is not None else ""
        return f"N({vals})"

    def __eq__(self, other):
        if type(other) is not N:
            return False
        n1 = self
        n2 = other
        while n1 and n2:
            if n1.val != n2.val:
                return False
            n1 = n1.next
            n2 = n2.next
            if n1 and not n2 or n2 and not n1:
                return False
        return True


def addTwoNumbers(l1, l2):
    n1 = l1
    n2 = l2
    res = nres = N(0)
    carry = 0
    while n1 or n2 or carry:
        val1 = n1.val if n1 else 0
        val2 = n2.val if n2 else 0
        nres.val = (val1 + val2 + carry) % 10
        carry = (val1 + val2 + carry - nres.val) // 10
        n1 = n1.next if n1 else None
        n2 = n2.next if n2 else None
        nres.next = N(0) if n1 or n2 or carry else None
        nres = nres.next
    return res


def addTwoNumbersDummy(l1, l2):
    """Doesn't save us any lines nor improve complexity so it's pointless"""
    n1 = l1
    n2 = l2
    res = nres = N(0)  # "dummy head"
    carry = 0
    while n1 or n2 or carry:
        val1 = n1.val if n1 else 0
        val2 = n2.val if n2 else 0
        new = N((val1 + val2 + carry) % 10)
        carry = (val1 + val2 + carry - new.val) // 10
        n1 = n1.next if n1 else None
        n2 = n2.next if n2 else None
        nres.next = new
        nres = nres.next
    return res.next


def reverseLinkedList(n):
    nodes = []
    while n:
        nodes.append(n)
        n = n.next
    for i in reversed(range(len(nodes))):
        nodes[i].next = nodes[i-1] if i-1 >= 0 else None
    return nodes[-1]


def reverseLinkedListThreePointers(n):
    prev = n
    n = n.next
    next = n.next if n else None
    print(f'preif n {n} prev {prev} next {next}')
    if n is not None:
        n.next = prev
        prev.next = None
    print(f'preloop n {n} prev {prev} next {next}')
    while next:
        print(f'iteration n {n} prev {prev} next {next}')
        prev = n
        n = next
        next = next.next
        n.next = prev
        print(f'end iteration n {n} prev {prev} next {next}')
    print(f'postloop n {n} prev {prev} next {next}')
    return n if n is not None else prev


def rAddTwoNumbers(l1, l2):
    """addTwoNumbers with opposite order of digits"""
    return reverseLinkedList(
        addTwoNumbers(reverseLinkedList(l1), reverseLinkedList(l2)))


if __name__ == '__main__':
    def v(funcs, args, expected):
        for f in funcs:
            res = f(*deepcopy(args))
            assert res == expected, f'{res} != {expected} ({f.__name__})'

    funcs = [y for x, y in globals().items() if x.startswith('addTwoNumbers')]
    v(funcs, (N(2, 4, 3), N(5, 6, 4)), N(7, 0, 8))
    v(funcs, (N(0), N(0)), N(0))
    v(funcs, (N(*[9]*7), N(*[9]*4)), N(8, 9, 9, 9, 0, 0, 0, 1))

    funcs = [y for x, y in globals().items()
             if x.startswith('reverseLinkedList')]
    v(funcs, (N(2, 4, 3),), N(3, 4, 2))

    funcs = [y for x, y in globals().items()
             if x.startswith('rAddTwoNumbers')]
    v(funcs, (N(3, 4, 2), N(4, 6, 5)), N(8, 0, 7))

    print("Tests passed")
