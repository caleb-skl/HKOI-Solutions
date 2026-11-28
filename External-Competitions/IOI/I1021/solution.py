# IOI 2008 "Memory" (HKOI version) -- grader task.
# Implement play(), which may call the grader's faceup(C) for
# C in 0..49, returning the card type ('A'..'Y') at position C.
# There are 25 pairs among the 50 cards; at most 125 calls are
# allowed (subtask 2).
#
# Strategy (perfect memory): remember every card ever turned.
# Always turn a card whose type is still unknown; if its mate is
# already known, turn the mate at once (the pair is taken); if
# not, turn a second unknown card, and if that one's mate is
# known, turn the mate at once. The known-but-untaken cards
# always have distinct types, so no known pair is ever left
# waiting. Every card is turned at most twice (once while
# exploring, once as a mate), so the total is at most
# 50 + 25 = 75 calls. Here play takes faceup as a parameter so
# it can be tested against a simulated grader.

def play(faceup):
    known = {}      # position -> type, for untaken cards
    by_type = {}    # type -> list of known untaken positions
    unknown = list(range(50))
    taken = 0
    def flip(c):
        t = faceup(c)
        known[c] = t
        by_type.setdefault(t, []).append(c)
        return t
    def take(a, b):
        nonlocal taken
        t = known.pop(a)
        known.pop(b)
        by_type[t].remove(a)
        by_type[t].remove(b)
        taken += 1
    while taken < 25:
        # a known pair waiting? (cannot happen by the invariant,
        # but keep the check for safety)
        pair = None
        for t, ps in by_type.items():
            if len(ps) >= 2:
                pair = (ps[0], ps[1])
                break
        if pair is not None:
            a, b = pair
            faceup(a)
            faceup(b)
            take(a, b)
            continue
        p1 = unknown.pop()
        t1 = flip(p1)
        if len(by_type[t1]) == 2:
            a, b = by_type[t1]
            faceup(a if b == p1 else b)
            take(a, b)
            continue
        p2 = unknown.pop()
        t2 = flip(p2)
        if len(by_type[t2]) == 2:
            a, b = by_type[t2]
            faceup(a if b == p2 else b)
            take(a, b)
            continue
