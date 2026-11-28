import sys
lines = sys.stdin.read().splitlines()
while len(lines) < 2:
    lines.append("")
a, b = lines[0], lines[1]
print("Same" if a.lower() == b.lower() else "Not same")
