# IOI 2013 "Cave" (HKOI version). The page also serves an
# incompatible variant in which tryCombination returns the NUMBER
# of open doors; that variant's own sample contradicts it, and the
# version archived here is the consistent one (the original IOI
# 2013 task): each switch has an unknown correct position, a door
# is open iff its switch is in the correct position, and
# tryCombination(S) returns the first closed door, or -1 if all
# doors are open.
#
# exploreCave(N, tryCombination, answer): determine, for doors
# d = 0, 1, ..., N-1 in order, which switch controls door d and its
# correct position. Switches of earlier doors are already fixed at
# their correct positions, so those doors stay open. One probe with
# all unknown switches at 0 reveals door d's correct position;
# binary search over the unknown switches (flipping one half)
# identifies the switch, watching whether door d closes. This uses
# at most about N log N calls (under the 70,000 limit for N = 5000).

def exploreCave(N, tryCombination, answer):
    S = [0] * N
    D = [0] * N
    fixed = [False] * N
    for d in range(N):
        unknown = [i for i in range(N) if not fixed[i]]
        if len(unknown) == 1:
            s = unknown[0]
            S[s] = 0
            r = tryCombination(S)
            correct = 1 if r == d else 0
            S[s] = correct
            D[s] = d
            fixed[s] = True
            continue
        # probe: all unknown switches at 0
        for i in unknown:
            S[i] = 0
        r = tryCombination(S)
        correct_d = 1 if r == d else 0
        cand = unknown[:]
        while len(cand) > 1:
            half = cand[:len(cand) // 2]
            inset = set(half)
            for i in unknown:
                S[i] = 1 if i in inset else 0
            r = tryCombination(S)
            closed = (r == d)
            # door d is closed iff its switch is set wrong:
            # correct 0 -> the switch is in the flipped half;
            # correct 1 -> the switch is in the unflipped half
            if correct_d == 0:
                cand = half if closed else cand[len(cand) // 2:]
            else:
                cand = cand[len(cand) // 2:] if closed else half
        s = cand[0]
        S[s] = correct_d
        D[s] = d
        fixed[s] = True
        # reset remaining unknown switches to 0 for the next probe
        for i in range(N):
            if not fixed[i]:
                S[i] = 0
    answer(S, D)
