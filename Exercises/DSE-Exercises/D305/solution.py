s = input().strip().upper()
if len(s) == 7:
    chars = [36, ord(s[0]) - ord('A') + 10] + [int(ch) for ch in s[1:]]
else:
    chars = [ord(s[0]) - ord('A') + 10, ord(s[1]) - ord('A') + 10] + [int(ch) for ch in s[2:]]
weights = [9, 8, 7, 6, 5, 4, 3, 2]
total = sum(v * w for v, w in zip(chars, weights))
c = 11 - (total % 11)
print("A" if c == 10 else 0 if c == 11 else c)
