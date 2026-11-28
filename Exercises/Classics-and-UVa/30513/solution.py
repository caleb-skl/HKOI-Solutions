import sys
sys.setrecursionlimit(10000)

FULL = [chr(ord("A") + k) for k in range(4)]        # "?" per the samples: A-D
ALL15 = [chr(ord("A") + k) for k in range(15)]

def count_good(sets):
    # total sequences minus "bad" ones. A sequence is bad when it has all
    # distinct letters (no rule a), no pair with |pos diff| = |value diff|
    # (no rule b), and no two different pairs, one positional and one by
    # value, sharing a difference (no rule c). As soon as two assigned
    # letters differ by d with 1 <= d <= N-2, rule c is unavoidable
    # (there are at least two positional pairs with difference d), so the
    # backtracking only continues while all pairwise differences are
    # N-1 or more.
    N = len(sets)
    total = 1
    for s in sets:
        total *= len(s)
    values = [[ord(ch) - 65 for ch in s] for s in sets]
    bad = 0
    assigned = [-1] * N
    used = [False] * 15
    def dfs(pos):
        nonlocal bad
        if pos == N:
            # rule c check for d = N-1: bad iff no pair other than the
            # (first, last) position pair has value difference N-1.
            for i in range(N):
                for j in range(i + 1, N):
                    if abs(assigned[i] - assigned[j]) == N - 1 and (i, j) != (0, N - 1):
                        return
            bad += 1
            return
        for v in values[pos]:
            if used[v]:
                continue
            ok = True
            for j in range(pos):
                d = abs(v - assigned[j])
                if d == pos - j:      # rule b would hold
                    ok = False
                    break
                if 1 <= d <= N - 2:   # rule c would unavoidably hold
                    ok = False
                    break
            if not ok:
                continue
            assigned[pos] = v
            used[v] = True
            dfs(pos + 1)
            used[v] = False
            assigned[pos] = -1
    dfs(0)
    return total - bad

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n")]
    out = []
    i = 0
    while i < len(lines):
        if lines[i] == "":
            i += 1
            continue
        try:
            n = int(lines[i])
        except ValueError:
            break
        i += 1
        sets = []
        while len(sets) < n and i < len(lines):
            ln = lines[i]
            i += 1
            if ln == "?":
                sets.append(FULL)
            elif ln:
                sets.append(sorted(set(ln)))
        out.append(str(count_good(sets)))
    sys.stdout.write("\n".join(out))

main()
