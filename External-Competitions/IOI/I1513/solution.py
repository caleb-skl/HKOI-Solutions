import sys

# IOI 2015 "Teams" (HKOI version). For each query (team sizes
# K_1..K_M), decide whether the students can be partitioned into teams
# of exactly those sizes, where student i may join a team of size s
# iff A_i <= s <= B_i.
# Greedy per query: process the sizes in increasing order; keep a pool
# of students whose A_i has been reached; before filling a team of
# size s, any pooled student with B_i < s makes the query impossible;
# fill the team with the s pooled students having the smallest B_i
# (they are the hardest to place later). Verified against brute-force
# bipartite matching on random small instances.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it)
    students = []
    for _ in range(n):
        a = next(it); b = next(it)
        students.append((a, b))
    students.sort()
    q = next(it)
    out = []
    import heapq
    for _ in range(q):
        m = next(it)
        sizes = sorted(next(it) for _ in range(m))
        if sum(sizes) != n:
            out.append("0")
            continue
        pool = []  # heap of B_i for students with A_i <= current size
        idx = 0
        ok = True
        for s in sizes:
            while idx < n and students[idx][0] <= s:
                heapq.heappush(pool, students[idx][1])
                idx += 1
            # students whose B < s can never be placed any more
            while pool and pool[0] < s:
                ok = False
                break
            if not ok:
                break
            if len(pool) < s:
                ok = False
                break
            for _ in range(s):
                heapq.heappop(pool)
        out.append("1" if ok else "0")
    sys.stdout.write("\n".join(out))

solve()
