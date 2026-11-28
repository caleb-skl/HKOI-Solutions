import sys

# IOI 2011 "Ricehub" (HKOI version). The served fields form a
# contiguous window of the sorted positions; for a window the
# cheapest hub position is a median field, and its cost follows
# from prefix sums. Two pointers: the right end of a cheapest
# feasible window never moves back as the left end advances.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, L, B = data[0], data[1], data[2]
    X = data[3:3 + n]
    pref = [0] * (n + 1)
    for i, x in enumerate(X):
        pref[i + 1] = pref[i] + x

    def cost(i, j):
        # serve X[i..j], hub at the median X[m]
        m = (i + j) // 2
        left = X[m] * (m - i) - (pref[m] - pref[i])
        right = (pref[j + 1] - pref[m + 1]) - X[m] * (j - m)
        return left + right

    ans = 0
    j = 0
    for i in range(n):
        if j < i:
            j = i
        while j + 1 < n and cost(i, j + 1) <= B:
            j += 1
        if cost(i, j) <= B and j - i + 1 > ans:
            ans = j - i + 1
    print(ans)

solve()
