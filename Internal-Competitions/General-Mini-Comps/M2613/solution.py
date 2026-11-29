import sys


def recover(N, M, B):
    S = 0
    for row in B:
        S += sum(row)
    T = S // ((N - 1) * (M - 1))
    rows = [sum(B[i]) for i in range(N)]
    cols = [sum(B[i][j] for i in range(N)) for j in range(M)]
    R = [T - rows[i] // (M - 1) for i in range(N)]
    C = [T - cols[j] // (N - 1) for j in range(M)]
    return [[B[i][j] - T + R[i] + C[j] for j in range(M)] for i in range(N)]


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    N, M = data[0], data[1]
    vals = data[2:2 + N * M]
    B = [vals[i * M:(i + 1) * M] for i in range(N)]
    A = recover(N, M, B)
    sys.stdout.write("\n".join(" ".join(map(str, row)) for row in A))


if __name__ == "__main__":
    solve()
