import sys
data = list(map(int, sys.stdin.read().split()))
N = data[0]
A = data[1:1 + N]
out = []
for i in range(N):
    j = i
    while j > 0 and A[j] < A[j - 1]:
        A[j], A[j - 1] = A[j - 1], A[j]
        j -= 1
    out.append(" ".join(map(str, A[:i + 1])))
print("\n".join(out))
