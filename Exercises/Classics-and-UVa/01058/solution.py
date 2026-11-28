import sys

def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n = data[0]
    vals = data[1:]
    tri = []
    idx = 0
    for r in range(n):
        tri.append(vals[idx:idx + r + 1])
        idx += r + 1
    NEG = -1
    dp = [[NEG] * n for _ in range(n)]
    dp[0][0] = tri[0][0]
    for r in range(n - 1):
        ndp = [[NEG] * n for _ in range(n)]
        row = tri[r + 1]
        for c1 in range(r + 1):
            for c2 in range(r + 1):
                cur = dp[c1][c2]
                if cur < 0:
                    continue
                for d1 in (0, 1):
                    for d2 in (0, 1):
                        n1 = c1 + d1
                        n2 = c2 + d2
                        add = row[n1] if n1 == n2 else row[n1] + row[n2]
                        if cur + add > ndp[n1][n2]:
                            ndp[n1][n2] = cur + add
        dp = ndp
    print(max(max(row) for row in dp))

main()
