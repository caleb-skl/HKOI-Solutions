import sys

# Minimum total wire length so that every point has at least one wire
# to a point of the opposite colour (IOI 2017 "Wiring").
# Points are merged in coordinate order and grouped into monochromatic
# blocks. In an optimal scheme every wire joins neighbouring blocks,
# and across each block boundary the covered points are a suffix of the
# left block and a prefix of the right block, wired in boundary order
# (the points nearest the boundary pair off; any extra points on one
# side all wire to the nearest point on the other side). A dynamic
# program over the blocks chooses, for each boundary, how many points
# on each side are covered across it; a block's points must be covered
# across its two boundaries together.

def cross_cost(left_pts, right_pts, x, y):
    # left_pts: positions of the left block (increasing); the x points
    # nearest the boundary are left_pts[-x:]. right_pts likewise, the
    # y points nearest the boundary are right_pts[:y].
    L = left_pts[len(left_pts) - x:] if x else []
    R = right_pts[:y] if y else []
    cost = 0
    i = j = 0
    # pair off in boundary order: L from the right, R from the left
    Lr = L[::-1]
    while i < len(Lr) and j < len(R):
        cost += R[j] - Lr[i]
        i += 1
        j += 1
    while i < len(Lr):
        cost += R[0] - Lr[i]
        i += 1
    while j < len(R):
        cost += R[j] - Lr[0]
        j += 1
    return cost

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    m, n = data[0], data[1]
    red = data[2:2 + m]
    blue = data[2 + m:2 + m + n]
    pts = [(x, 0) for x in red] + [(x, 1) for x in blue]
    pts.sort()
    blocks = []  # (colour, [positions])
    for x, c in pts:
        if blocks and blocks[-1][0] == c:
            blocks[-1][1].append(x)
        else:
            blocks.append((c, [x]))
    B = len(blocks)
    INF = float("inf")
    # dp over blocks: dp[a] = min cost after processing blocks up to the
    # current one, where a = number of points of the current block that
    # are covered across its LEFT boundary.
    sizes = [len(b[1]) for b in blocks]
    # first block: nothing covers it from the left (a = 0)
    dp = {0: 0}
    for t in range(B - 1):
        ndp = {}
        left = blocks[t][1]
        right = blocks[t + 1][1]
        for a, base in dp.items():
            # choose x = points of block t covered across the right
            # boundary; need a + x >= sizes[t]
            lo = max(0, sizes[t] - a)
            for x in range(lo, sizes[t] + 1):
                # y = points of block t+1 covered across this boundary;
                # every wire has one end on each side, and the covered
                # sets must be wireable: y can range so that the pairing
                # covers both sides: 1 <= ... any y with x + y >= 1 and
                # (x == 0) == (y == 0); also y <= sizes[t+1], and if
                # x == 0 then y == 0.
                if x == 0:
                    ys = (0,)
                else:
                    ys = range(1, sizes[t + 1] + 1)
                for y in ys:
                    c = cross_cost(left, right, x, y)
                    if ndp.get(y, INF) > base + c:
                        ndp[y] = base + c
        dp = ndp
    # last block: its points must all be covered from the left
    ans = INF
    for a, base in dp.items():
        if a >= sizes[B - 1]:
            ans = min(ans, base)
    print(ans)

solve()
