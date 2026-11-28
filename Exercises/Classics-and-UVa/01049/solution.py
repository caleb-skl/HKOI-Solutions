import sys

def can_pack(pieces, L, total):
    pieces = sorted(pieces, reverse=True)
    max_bins = total // L
    failed = set()

    def dfs(idx, bins):
        if idx == len(pieces):
            return all(r == 0 for r in bins)
        key = (idx, bins)
        if key in failed:
            return False
        p = pieces[idx]
        bl = list(bins)
        seen = set()
        for b in range(len(bl)):
            if bl[b] >= p and bl[b] not in seen:
                seen.add(bl[b])
                bl[b] -= p
                if dfs(idx + 1, tuple(sorted(bl))):
                    return True
                bl[b] += p
        if len(bl) < max_bins:
            bl.append(L - p)
            if dfs(idx + 1, tuple(sorted(bl))):
                return True
            bl.pop()
        failed.add(key)
        return False

    return dfs(0, tuple())

def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    pieces = data[1:]
    total = sum(pieces)
    maxp = max(pieces)
    cands = sorted(d for d in range(maxp, total + 1) if total % d == 0)
    for L in cands:
        if can_pack(pieces, L, total):
            print(L)
            return
    print(total)

main()
