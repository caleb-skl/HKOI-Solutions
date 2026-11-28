import sys
sys.setrecursionlimit(10000)

def find_chain(words):
    start, target = words[0], words[1]
    wordset = set(words)
    L = len(start)
    # Along any valid chain, the letter at each position is always the
    # start letter or the target letter (each position changes exactly
    # once, directly to its final letter). So a chain is an ordering of
    # the positions: word after k steps = start with the first k changed
    # positions replaced by the target letters, and every such word must
    # be in the given set.
    from functools import lru_cache
    diffs = [i for i in range(L) if start[i] != target[i]]
    if len(diffs) != L:
        # Rule 3 says every letter must change; a position whose start
        # and target letters agree could never change exactly once and
        # still end at the target, so no morphing exists.
        return None
    def build(changed):
        w = list(start)
        for i in changed:
            w[i] = target[i]
        return "".join(w)
    @lru_cache(maxsize=None)
    def dfs(changed_frozen):
        changed = set(changed_frozen)
        if len(changed) == len(diffs):
            return []
        for i in diffs:
            if i in changed:
                continue
            w = build(changed | {i})
            if w in wordset:
                rest = dfs(frozenset(changed | {i}))
                if rest is not None:
                    return [w] + rest
        return None
    res = dfs(frozenset())
    if res is None:
        return None
    return [start] + res

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n")]
    lines = [ln for ln in lines if ln != ""]
    out = []
    i = 0
    while i < len(lines):
        parts = lines[i].split()
        i += 1
        if len(parts) < 2:
            continue
        n = int(parts[0])
        words = lines[i:i + n]
        i += n
        chain = find_chain(words)
        if chain:
            out.extend(chain)
    sys.stdout.write("\n".join(out))

main()
