import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n = data[0]
    p = data[1:1 + n]
    if all(p[i] == i + 1 for i in range(n)):
        print(0)
        return
    first = next(i for i in range(n) if p[i] != i + 1)
    last = next(i for i in range(n - 1, -1, -1) if p[i] != i + 1)
    if first > 0 or last < n - 1:
        print(1)
        return
    # Both ends are misplaced. Two operations suffice unless P_1 = N and P_N = 1:
    # sort [1, N-1] then [2, N] works iff P_N != 1;
    # sort [2, N] then [1, N-1] works iff P_1 != N.
    if p[0] != n or p[n - 1] != 1:
        print(2)
    else:
        print(3)

main()
