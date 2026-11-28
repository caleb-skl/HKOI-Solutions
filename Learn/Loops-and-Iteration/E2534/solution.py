N = int(input())
for k in range(2 * N - 1):
    d = abs(N - 1 - k)
    print(" " * d + "#" * (2 * (N - d) - 1))
