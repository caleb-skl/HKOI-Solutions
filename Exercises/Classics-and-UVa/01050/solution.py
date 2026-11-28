import sys

def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n, C = data[0], data[1]
    items = sorted(data[2:2 + n], reverse=True)
    total = sum(items)
    # First-fit decreasing gives an initial upper bound.
    ffd = []
    for p in items:
        for b in range(len(ffd)):
            if ffd[b] >= p:
                ffd[b] -= p
                break
        else:
            ffd.append(C - p)
    best = [len(ffd)]
    suffix = [0] * (n + 1)
    for i in range(n - 1, -1, -1):
        suffix[i] = suffix[i + 1] + items[i]
    bins = []

    def dfs(idx):
        if idx == n:
            best[0] = min(best[0], len(bins))
            return
        free = sum(bins)
        need = suffix[idx] - free
        add = 0 if need <= 0 else (need + C - 1) // C
        if len(bins) + add >= best[0]:
            return
        p = items[idx]
        seen = set()
        for b in range(len(bins)):
            if bins[b] >= p and bins[b] not in seen:
                seen.add(bins[b])
                bins[b] -= p
                dfs(idx + 1)
                bins[b] += p
        if len(bins) + 1 < best[0]:
            bins.append(C - p)
            dfs(idx + 1)
            bins.pop()

    dfs(0)
    print(best[0])

main()
