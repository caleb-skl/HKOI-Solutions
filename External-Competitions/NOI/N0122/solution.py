# NOI 2001 "Equation". Count tuples (x_1..x_n) with
# 1 <= x_i <= M and sum k_i * x_i^{p_i} = 0.
# Meet in the middle: enumerate every partial sum of
# the first half of the terms (at most M^3 = 150^3),
# count them in a hash map, then for every partial
# sum of the second half add the count of its
# negation.

import sys
from collections import Counter

def enum_sums(terms, M):
    sums = [0]
    for k, p in terms:
        vals = [k * (x ** p) for x in range(1, M + 1)]
        sums = [s + v for s in sums for v in vals]
    return sums

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, M = data[0], data[1]
    terms = [(data[2 + 2 * i], data[3 + 2 * i]) for i in range(n)]
    h = n // 2
    cnt = Counter(enum_sums(terms[:h], M))
    ans = 0
    for s in enum_sums(terms[h:], M):
        ans += cnt.get(-s, 0)
    print(ans)

solve()
