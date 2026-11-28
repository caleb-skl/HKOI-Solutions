N, K = map(int, input().split())
total = 0
for x in range(K, N + 1, K):
    total += x
print(total)
