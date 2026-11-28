N = int(input())
quantities = list(map(int, input().split()))
prices = list(map(int, input().split()))
total = 0
for i in range(N):
    total += quantities[i] * prices[i]
print(total)
