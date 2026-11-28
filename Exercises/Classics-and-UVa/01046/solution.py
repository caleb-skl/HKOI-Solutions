import sys

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    moves = []

    def solve(k, src, dst):
        if k == 0:
            return
        mid = 3 - src - dst
        solve(k - 1, src, dst)
        moves.append((src, mid))
        solve(k - 1, dst, src)
        moves.append((mid, dst))
        solve(k - 1, src, dst)

    solve(n, 0, 2)
    sys.stdout.write("\n".join(f"{a} {b}" for a, b in moves))

main()
