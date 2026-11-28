a, b = map(int, input().split())
K = int(input())
for _ in range(K):
    a, b = b, a + b
print(a, b)
