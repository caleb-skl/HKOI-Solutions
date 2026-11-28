import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m, q = data[0], data[1], data[2]
    idx = 3
    pref = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        rowsum = 0
        prow, crow = pref[i], pref[i - 1]
        for j in range(1, m + 1):
            rowsum += data[idx]
            idx += 1
            prow[j] = crow[j] + rowsum
    out = []
    for _ in range(q):
        r1, c1, r2, c2 = data[idx], data[idx + 1], data[idx + 2], data[idx + 3]
        idx += 4
        out.append(str(pref[r2][c2] - pref[r1 - 1][c2] - pref[r2][c1 - 1] + pref[r1 - 1][c1 - 1]))
    sys.stdout.write("\n".join(out))

main()
