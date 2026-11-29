import sys
from bisect import bisect_left

def solve() -> None:
    data = sys.stdin.buffer.read().split()
    pos = 0
    n = int(data[pos]); pos += 1
    init_strings = []
    for _ in range(n):
        init_strings.append(data[pos].decode()); pos += 1
    q = int(data[pos]); pos += 1
    events = []
    join_strings = []
    for _ in range(q):
        t = int(data[pos]); pos += 1
        if t == 1:
            s = data[pos].decode(); pos += 1
            events.append((1, s))
            join_strings.append(s)
        elif t == 2:
            x = data[pos].decode(); v = int(data[pos + 1]); pos += 2
            events.append((2, x, v))
        else:
            p = int(data[pos]); pos += 1
            events.append((3, p))
    # Sort all player strings; the players whose string has prefix X are
    # exactly those whose string lies in [X, X + '{') in sorted order.
    all_strings = init_strings + join_strings
    order = sorted(range(len(all_strings)), key=lambda i: all_strings[i])
    sorted_strings = [all_strings[i] for i in order]
    rank = [0] * len(all_strings)
    for r, i in enumerate(order):
        rank[i] = r
    m = len(all_strings)
    bit = [0] * (m + 2)
    def bit_add(i, delta):
        i += 1
        while i <= m + 1:
            bit[i] += delta
            i += i & (-i)
    def bit_sum(i):  # prefix sum [0..i]
        i += 1
        s = 0
        while i > 0:
            s += bit[i]
            i -= i & (-i)
        return s
    def range_add(l, r, delta):  # [l, r)
        if l < r:
            bit_add(l, delta)
            bit_add(r, -delta)
    # player number -> (rank of their string, base). A raffle is a range add
    # over the sorted order; a player who joins late has, as their base, the
    # total of all raffle adds covering their string so far, so only raffles
    # after they join count towards their balance.
    base = {}
    for j in range(n):
        base[j + 1] = (rank[j], 0)
    join_counter = 0
    answers = []
    for ei, ev in enumerate(events, start=1):
        if ev[0] == 1:
            r = rank[n + join_counter]
            join_counter += 1
            base[n + ei] = (r, bit_sum(r))
        elif ev[0] == 2:
            _, x, v = ev
            lo = bisect_left(sorted_strings, x)
            hi = bisect_left(sorted_strings, x + "{")
            range_add(lo, hi, v)
        else:
            r, b = base[ev[1]]
            answers.append(str(bit_sum(r) - b))
    sys.stdout.write("\n".join(answers) + ("\n" if answers else ""))

if __name__ == "__main__":
    solve()
