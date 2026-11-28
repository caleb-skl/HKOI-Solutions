N = int(input())
item_numbers = list(map(int, input().split()))
prices = list(map(int, input().split()))
target = int(input())
found = False
for i in range(N):
    if item_numbers[i] == target:
        found = True
        print(prices[i])
        break
if not found:
    print(-1)
