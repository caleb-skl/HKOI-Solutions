import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    n = int(lines[0].strip())
    records = []
    idx = 1
    for _ in range(n):
        name = lines[idx].strip()
        score = int(lines[idx + 1].strip())
        idx += 2
        records.append((name, score))
    records.sort(key=lambda r: (-r[1], r[0]))
    sys.stdout.write("\n".join(f"{name} {score}" for name, score in records))

main()
