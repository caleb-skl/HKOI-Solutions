n = int(input())
values = list(map(int, input().split()))
P, V = map(int, input().split())
values[P - 1] = V
print(*values)
