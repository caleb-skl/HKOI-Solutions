import sys
lines = [ln.strip() for ln in sys.stdin.read().splitlines() if ln.strip() != ""]
if len(lines) >= 2 and lines[0].isdigit():
    s = lines[1]
else:
    s = lines[0] if lines else ""
counts = [0] * 26
for ch in s:
    counts[ord(ch) - ord("a")] += 1
print(" ".join(str(x) for x in counts))
