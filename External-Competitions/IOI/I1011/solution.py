# IOI 2003 "Cluedo" (HKOI version) -- grader task.
# Implement Solve(), which may call the grader's
# Theory(M, L, W): M in 1..6 (murderer), L in 1..10 (location),
# W in 1..6 (weapon). Theory returns 0 for the correct theory,
# else 1, 2 or 3 naming one component that is wrong (if several
# are wrong, Jack picks one arbitrarily -- possibly
# adversarially).
#
# Strategy: keep a current guess. A non-zero answer certifies
# that the named component's current value is wrong, so advance
# that component to its next untried value. Each call but the
# last eliminates exactly one of the 5 + 9 + 5 wrong values, so
# the correct theory is reached in at most 20 calls -- the
# subtask 2 limit (subtask 1 allows 21). Here Solve takes the
# Theory function as a parameter so it can be tested against a
# simulated grader.

def Solve(Theory):
    ms = list(range(1, 7))
    ls = list(range(1, 11))
    ws = list(range(1, 7))
    mi = li = wi = 0
    while True:
        r = Theory(ms[mi], ls[li], ws[wi])
        if r == 0:
            return
        if r == 1:
            mi += 1
        elif r == 2:
            li += 1
        else:
            wi += 1
