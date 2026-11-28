n = int(input())
a = list(map(int, input().split()))
T = int(input())
rest = [v for v in a if v != T]
print(len(rest))
if rest:
    print(*rest)
