# IOI 2001 "Mobile Phones" (grader/function task).
# Maintains an S x S grid of phone counts under point
# updates and rectangle-sum queries, with a 2-D Fenwick
# tree. sum(L, B, R, T) totals the squares (X, Y) with
# L <= X <= R and B <= Y <= T, as the page's sample run
# requires (its gloss "T <= Y <= B" contradicts its own
# sample: sum(0, 0, 2, 2) must include the square (1, 2)).
# Coordinates are 0-based as passed by the grader.

class MobilePhones:
    def __init__(self):
        self.S = 0
        self.bit = []
    def init(self, S):
        self.S = S
        self.bit = [[0] * (S + 2) for _ in range(S + 2)]
    def _add(self, x, y, delta):
        n = self.S + 1
        i = x + 1
        while i <= n:
            j = y + 1
            while j <= n:
                self.bit[i][j] += delta
                j += j & -j
            i += i & -i
    def _prefix(self, x, y):
        # sum over [0..x] x [0..y]; 0 if x < 0 or y < 0
        if x < 0 or y < 0:
            return 0
        s = 0
        i = x + 1
        while i > 0:
            j = y + 1
            while j > 0:
                s += self.bit[i][j]
                j -= j & -j
            i -= i & -i
        return s
    def update(self, X, Y, A):
        self._add(X, Y, A)
    def sum(self, L, B, R, T):
        return (self._prefix(R, T) - self._prefix(L - 1, T)
                - self._prefix(R, B - 1) + self._prefix(L - 1, B - 1))

_phones = MobilePhones()

def init(S):
    _phones.init(S)

def update(X, Y, A):
    _phones.update(X, Y, A)

def sum(L, B, R, T):
    return _phones.sum(L, B, R, T)
