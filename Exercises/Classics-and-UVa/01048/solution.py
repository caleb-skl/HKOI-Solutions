import sys
from itertools import combinations

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    s = lines[0].strip()
    k = int(lines[1])
    out = ["".join(c) for c in combinations(sorted(s), k)]
    sys.stdout.write("\n".join(out))

main()
