# IOI 2009 "POI" (HKOI version).
# Task j is worth (number of contestants) - (number who solved
# it). A contestant's score is the sum over the tasks they
# solved. Rank Philip (contestant P) by score descending,
# breaking ties by the smaller contestant number.
# Input format (as in the sample): the first line holds
# N (contestants), T (tasks) and P; then N rows of T values.
# If only two numbers are given, T = N.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    # decide whether the header has 2 or 3 numbers: with 3
    # numbers the token count is 3 + N*T; with 2 it is 2 + N*N.
    n = data[0]
    if len(data) >= 3 and len(data) == 3 + n * data[1]:
        t, p = data[1], data[2]
        vals = data[3:]
    else:
        t, p = n, data[1]
        vals = data[2:]
    solved = [0] * t
    rows = []
    for i in range(n):
        row = vals[i * t:(i + 1) * t]
        rows.append(row)
        for j, v in enumerate(row):
            solved[j] += v
    worth = [n - s for s in solved]
    scores = [sum(worth[j] for j, v in enumerate(row) if v) for row in rows]
    mine = scores[p - 1]
    rank = 1 + sum(1 for i, s in enumerate(scores)
                   if s > mine or (s == mine and i + 1 < p))
    print(rank)

solve()
