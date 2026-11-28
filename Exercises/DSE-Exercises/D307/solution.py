a, b = input().split()
df = abs(ord(a[0]) - ord(b[0]))
dr = abs(int(a[1]) - int(b[1]))
print(max(df, dr))
