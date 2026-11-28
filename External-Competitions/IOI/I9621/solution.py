# IOI 1996 "Sorting a Three-Valued Sequence".
# Count how many 1s, 2s and 3s belong in each of the three
# zones of the sorted array. Misplaced pairs that are
# mirror images of each other (a 2 in the 1-zone and a 1
# in the 2-zone, etc.) are fixed by one direct swap each;
# what remains forms 3-cycles, each fixed by two swaps.
# This gives the minimum possible number of swaps, and
# the swaps performed are printed as required.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    N = data[0]
    a = data[1:1 + N]
    cnt = [0, 0, 0]
    for v in a:
        cnt[v - 1] += 1
    zone = []
    for zi in range(3):
        zone.extend([zi + 1] * cnt[zi])
    # mis[(want, have)] = positions in zone `want` holding value `have`
    mis = {}
    for i, (have, want) in enumerate(zip(a, zone)):
        if have != want:
            mis.setdefault((want, have), []).append(i)
    swaps = []
    def do_swap(i, j):
        a[i], a[j] = a[j], a[i]
        swaps.append((i + 1, j + 1))
    for (z, w) in [(1, 2), (1, 3), (2, 3)]:
        l1 = mis.get((z, w), [])
        l2 = mis.get((w, z), [])
        while l1 and l2:
            do_swap(l1.pop(), l2.pop())
    for cyc in [((1, 2), (2, 3), (3, 1)), ((1, 3), (3, 2), (2, 1))]:
        l1 = mis.get(cyc[0], [])
        l2 = mis.get(cyc[1], [])
        l3 = mis.get(cyc[2], [])
        while l1 and l2 and l3:
            i = l1.pop()
            j = l2.pop()
            k = l3.pop()
            do_swap(i, j)
            do_swap(i, k)
    out = [str(len(swaps))] + [f"{p} {q}" for p, q in swaps]
    sys.stdout.write("\n".join(out) + "\n")

solve()
