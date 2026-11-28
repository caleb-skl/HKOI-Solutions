import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    n = int(lines[0].strip())
    screen = [[" "] * 80 for _ in range(25)]
    for i in range(1, n + 1):
        if i >= len(lines) or not lines[i].strip():
            continue
        parts = lines[i].split()
        ch = parts[0]
        a, b, c, d = map(int, parts[1:5])
        c0, c1 = min(a, c), max(a, c)
        r0, r1 = min(b, d), max(b, d)
        for r in range(max(r0, 0), min(r1, 24) + 1):
            for col in range(max(c0, 0), min(c1, 79) + 1):
                if r == r0 or r == r1 or col == c0 or col == c1:
                    screen[r][col] = ch
                else:
                    screen[r][col] = " "
    sys.stdout.write("\n".join("".join(row) for row in screen))

main()
