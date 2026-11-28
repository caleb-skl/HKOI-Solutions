import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    a = data[2:2 + n]
    pref = [0] * (n + 1)
    for i, v in enumerate(a, 1):
        pref[i] = pref[i - 1] + v
    out = []
    idx = 2 + n
    for _ in range(q):
        l, r = data[idx], data[idx + 1]
        idx += 2
        out.append(str(pref[r] - pref[l - 1]))
    sys.stdout.write("\n".join(out))

main()
