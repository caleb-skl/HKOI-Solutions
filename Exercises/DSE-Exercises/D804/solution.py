import sys
data = list(map(int, sys.stdin.read().split()))
N = data[0]
A = data[1:1 + N]
out = []
for i in range(N - 1):
    m = min(range(i, N), key=lambda k: A[k])
    A[i], A[m] = A[m], A[i]
    out.append(" ".join(map(str, A)))
print("\n".join(out))
