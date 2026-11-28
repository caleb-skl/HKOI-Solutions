import bisect, sys
data = list(map(int, sys.stdin.read().split()))
N, Q = data[0], data[1]
A = data[2:2 + N]
queries = data[2 + N:2 + N + Q]
out = []
for q in queries:
    i = bisect.bisect_left(A, q)
    out.append("Yes" if i < N and A[i] == q else "No")
print("\n".join(out))
