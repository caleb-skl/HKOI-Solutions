import sys

def main():
    n = int(sys.stdin.read().split()[0])
    out = []

    def solve(l, r):
        if l >= r:
            return
        mid = (l + r) // 2
        solve(l, mid)
        solve(mid + 1, r)
        out.append(f"{l} {mid} {mid + 1} {r}")

    solve(1, n)
    print("\n".join(out))

main()
