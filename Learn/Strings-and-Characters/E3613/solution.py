text = input()
pattern = input()
p = int(input())
print("YES" if text[p - 1:p - 1 + len(pattern)] == pattern else "NO")
