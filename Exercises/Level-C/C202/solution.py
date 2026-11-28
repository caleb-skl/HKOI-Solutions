import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    diff = [0] * (n + 2)
    idx = 2
    for _ in range(q):
        d, l, r = data[idx], data[idx + 1], data[idx + 2]
        idx += 3
        diff[l] += d
        if r + 1 <= n:
            diff[r + 1] -= d
    out = []
    cur = 0
    for i in range(1, n + 1):
        cur += diff[i]
        out.append(str(cur))
    sys.stdout.write("\n".join(out))

main()
