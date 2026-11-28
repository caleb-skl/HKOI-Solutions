import sys
from decimal import Decimal
from collections import Counter

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    scores = [Decimal(tok) for tok in data[1:1 + n]]
    counts = Counter(scores)
    top = max(counts.values())
    modes = sorted(v for v, c in counts.items() if c == top)
    sys.stdout.write("\n".join(f"{v:6.2f}" for v in modes))

main()
