import sys
from itertools import combinations_with_replacement

# Denominations in tenths of a dollar, descending.
DENOMS = [500, 200, 100, 50, 20, 10, 5, 2, 1]

def fmt(tenths):
    if tenths % 10 == 0:
        return str(tenths // 10)
    return f"{tenths // 10}.{tenths % 10}"

def solve_one(v_tenths):
    # Primary objective: the smallest total that is at least v, using at
    # most 4 stamps. Secondary objective: the fewest stamps.
    best = None
    for k in range(1, 5):
        for combo in combinations_with_replacement(DENOMS, k):
            total = sum(combo)
            if total >= v_tenths:
                if best is None or (total, k) < (best[0], len(best[1])):
                    best = (total, combo)
    return best

def main():
    blocks = []
    for line in sys.stdin.read().split("\n"):
        line = line.strip()
        if not line:
            continue
        v_tenths = int(round(float(line) * 10))
        total, combo = solve_one(v_tenths)
        counts = {}
        for dnm in combo:
            counts[dnm] = counts.get(dnm, 0) + 1
        block = [f"${fmt(total)}"]
        for dnm in DENOMS:
            if dnm in counts:
                block.append(f"{counts[dnm]} ${fmt(dnm)}")
        blocks.append("\n".join(block))
    sys.stdout.write("\n\n".join(blocks))

main()
