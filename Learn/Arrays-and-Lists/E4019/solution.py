n = int(input())
a = list(map(int, input().split()))
ok = all(a[i] >= a[i - 1] for i in range(1, n))
print("YES" if ok else "NO")
