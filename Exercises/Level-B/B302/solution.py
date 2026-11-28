import sys
from array import array

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    s = lines[0].strip()
    t = lines[1].strip() if len(lines) > 1 else ""
    n, m = len(s), len(t)
    # Full DP table of LCS lengths, stored compactly (needed for backtracking).
    dp = [array("i", [0]) * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        si = s[i - 1]
        row = dp[i]
        prev = dp[i - 1]
        for j in range(1, m + 1):
            if si == t[j - 1]:
                row[j] = prev[j - 1] + 1
            else:
                row[j] = prev[j] if prev[j] >= row[j - 1] else row[j - 1]
    if dp[n][m] == 0:
        print("Empty")
        return
    out = []
    i, j = n, m
    while i > 0 and j > 0:
        if s[i - 1] == t[j - 1]:
            out.append(s[i - 1])
            i -= 1
            j -= 1
        elif dp[i - 1][j] >= dp[i][j - 1]:
            i -= 1
        else:
            j -= 1
    print("".join(reversed(out)))

main()
