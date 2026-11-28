import sys
from collections import Counter

def main():
    lines = sys.stdin.read().split("\n")
    if len(lines) < 2:
        return
    _, m, k = map(int, lines[0].split())
    counts = Counter(lines[1].strip())
    letters = sorted(counts)
    out = []
    current = []

    # Fill the combination from left to right, choosing the next letter in
    # alphabetical order (never smaller than the previous one); this yields
    # the combinations in lexicographical order, each exactly once.
    def dfs(start_idx, remaining_slots):
        if len(out) >= k:
            return
        if remaining_slots == 0:
            out.append("".join(current))
            return
        for li in range(start_idx, len(letters)):
            ch = letters[li]
            if counts[ch] == 0:
                continue
            counts[ch] -= 1
            current.append(ch)
            dfs(li, remaining_slots - 1)
            current.pop()
            counts[ch] += 1
            if len(out) >= k:
                return

    dfs(0, m)
    sys.stdout.write("\n".join(out))

main()
