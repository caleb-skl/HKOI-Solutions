s = input()
c = input()
pos = [str(i + 1) for i, ch in enumerate(s) if ch == c]
print(' '.join(pos) if pos else "-1")
