import sys

# IOI 2014 "Gondola" (HKOI version, stdin/stdout with the subtask
# number on the first line). The gondolas occupy N fixed slots in a
# circle; slot i originally holds gondola i. A broken gondola is
# replaced in its slot by the lowest unused spare (N+1, N+2, ...).
# A sequence (read circularly) is a gondola sequence iff its values
# are distinct, every value <= N sits in its own slot (slots are
# counted from any such anchor), and the number of spares present
# equals the number of original gondolas absent.
#
# Counting: let the present spares be v_1 < ... < v_k and L the
# largest spare minus N (the total number of breakdowns). The
# absent spares u (N < u <= N+L, u not present) can be assigned, in
# increasing order, to any slot whose final spare exceeds u (they
# form the chains of replacements inside those slots); each such
# assignment gives a different replacement sequence and vice versa.
# If no original gondola survives, the slots are only determined up
# to rotation, contributing a factor N.

MOD = 1_000_000_009

def analyse(n, seq):
    """Return (valid, slots) where slots[i] is the slot number
    (0-based) of position i, or None if undetermined (no anchor)."""
    if len(set(seq)) != n:
        return False, None
    anchor = None
    for i, v in enumerate(seq):
        if v <= n:
            anchor = i
            break
    slots = None
    if anchor is not None:
        v0 = seq[anchor]
        slots = [((v0 - 1 + (i - anchor)) % n) for i in range(n)]
        for i, v in enumerate(seq):
            if v <= n and slots[i] != v - 1:
                return False, None
    present_orig = sum(1 for v in seq if v <= n)
    spares = [v for v in seq if v > n]
    if len(spares) != n - present_orig:
        return False, None
    return True, slots

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    sub = data[0]
    n = data[1]
    seq = data[2:2 + n]
    valid, slots = analyse(n, seq)
    if sub <= 3:
        print(1 if valid else 0)
        return
    if sub <= 6:
        if not valid:
            print(0)
            return
        spares_present = sorted(v for v in seq if v > n)
        if not spares_present:
            print(0)
            return
        L = spares_present[-1] - n
        # final spare per slot (slot index 0-based); slots are pinned
        # by anchors if present, else use positions as slots
        final = {}
        for i, v in enumerate(seq):
            if v > n:
                s = slots[i] if slots is not None else i
                final[s] = v
        occupant = {s: s + 1 for s in final}  # original gondola number
        present = set(spares_present)
        repl = []
        for u in range(n + 1, n + L + 1):
            if u in present:
                s = next(s for s, fv in final.items() if fv == u)
            else:
                # any slot whose final spare exceeds u
                s = min((s for s, fv in final.items() if fv > u),
                        key=lambda s: final[s])
            repl.append(occupant[s])
            occupant[s] = u
        out = [str(L)] + [str(x) for x in repl]
        sys.stdout.write("\n".join(out))
        return
    # counting subtasks
    if not valid:
        print(0)
        return
    spares_present = sorted(v for v in seq if v > n)
    if not spares_present:
        print(1)
        return
    L = spares_present[-1] - n
    present = set(spares_present)
    ans = 1
    for u in range(n + 1, n + L + 1):
        if u in present:
            continue
        cnt = sum(1 for v in spares_present if v > u)
        ans = ans * cnt % MOD
    if not any(v <= n for v in seq):
        ans = ans * n % MOD
    print(ans)

solve()
