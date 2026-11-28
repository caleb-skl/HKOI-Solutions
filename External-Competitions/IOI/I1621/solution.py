import sys

# IOI 2016 "Paint By Numbers" (HKOI version). Forward/backward DP over
# prefixes: f[i][j] = the first i cells can realise the first j blocks;
# g[i][j] = the cells from i on can realise blocks j..k-1. A cell can
# be black iff it lies inside some feasibly placed block; it can be
# white iff the split at that cell is feasible and the cell is not
# forced black by s.

def solve():
    lines = sys.stdin.read().split("\n")
    s = lines[0].strip() if lines else ""
    n = len(s)
    # the samples print k and the c values on one line; the statement
    # text puts them on two lines -- accept both
    nums = []
    for ln in lines[1:]:
        nums.extend(map(int, ln.split()))
    k = nums[0] if nums else 0
    c = nums[1:1 + k]
    # prefix counts of 'X' and '_'
    px = [0] * (n + 1)
    pu = [0] * (n + 1)
    for i, ch in enumerate(s):
        px[i + 1] = px[i] + (ch == "X")
        pu[i + 1] = pu[i] + (ch == "_")
    def no_u(a, b):  # no '_' in s[a:b]
        return pu[b] - pu[a] == 0
    def no_x(a, b):  # no 'X' in s[a:b]
        return px[b] - px[a] == 0
    # f[j][i]: first i cells realise first j blocks
    f = [[False] * (n + 1) for _ in range(k + 1)]
    f[0][0] = True
    for i in range(1, n + 1):
        f[0][i] = f[0][i - 1] and s[i - 1] != "X"
    for j in range(1, k + 1):
        L = c[j - 1]
        for i in range(1, n + 1):
            # cell i-1 white
            if s[i - 1] != "X" and f[j][i - 1]:
                f[j][i] = True
                continue
            # block j-1 ends at i
            if i >= L and no_u(i - L, i):
                if i - L == 0:
                    if f[j - 1][0]:
                        f[j][i] = True
                elif s[i - L - 1] != "X" and f[j - 1][i - L - 1]:
                    f[j][i] = True
    # g[j][i]: cells from i on realise blocks j..k-1
    g = [[False] * (n + 2) for _ in range(k + 1)]
    g[k][n] = True
    for i in range(n - 1, -1, -1):
        g[k][i] = g[k][i + 1] and s[i] != "X"
    for j in range(k - 1, -1, -1):
        L = c[j]
        for i in range(n - 1, -1, -1):
            # cell i white
            if s[i] != "X" and g[j][i + 1]:
                g[j][i] = True
                continue
            # block j starts at i
            if i + L <= n and no_u(i, i + L):
                if i + L == n:
                    if g[j + 1][n]:
                        g[j][i] = True
                elif s[i + L] != "X" and g[j + 1][i + L + 1]:
                    g[j][i] = True
    can_black = [False] * n
    for j in range(k):
        L = c[j]
        for start in range(0, n - L + 1):
            end = start + L
            if not no_u(start, end):
                continue
            # prefix before the block: first j blocks in [0, start)
            # with cell start-1 white (or start == 0)
            if start == 0:
                pre = f[j][0]
            else:
                pre = s[start - 1] != "X" and f[j][start - 1]
            if not pre:
                continue
            if end == n:
                post = g[j + 1][n]
            else:
                post = s[end] != "X" and g[j + 1][end + 1]
            if post:
                for x in range(start, end):
                    can_black[x] = True
    can_white = [False] * n
    for i in range(n):
        if s[i] == "X":
            continue
        for j in range(k + 1):
            if f[j][i] and g[j][i + 1]:
                can_white[i] = True
                break
    out = []
    for i in range(n):
        if can_black[i] and can_white[i]:
            out.append("?")
        elif can_black[i]:
            out.append("X")
        else:
            out.append("_")
    sys.stdout.write("".join(out))

solve()
