import math

# IOI 2015 "Horses" (HKOI version) -- grader task.
# init(N, X, Y) / updateX(pos, val) / updateY(pos, val), each
# returning the maximum total money modulo 1_000_000_007.
#
# One horse at the end of year i, sold optimally later, is worth
# M[i] = max_{j >= i} Y[j] * X[i+1] * ... * X[j]; the whole herd
# (starting from a single horse) is therefore worth
# max_j (X[0] * ... * X[j]) * Y[j]. A segment tree maintains for
# every segment the pair (prod, best) = (product of X over the
# segment, max over j in the segment of (product of X from the
# segment start to j) * Y[j]); two neighbours combine as
# prod = A.prod * B.prod, best = max(A.best, A.prod * B.best).
# The maximum is selected with logarithms (products are far too
# large to compare directly in general) while the returned value is
# tracked exactly modulo MOD.

MOD = 1_000_000_007

class _State:
    pass

_st = _State()

def _build(N, X, Y):
    size = 1
    while size < N:
        size *= 2
    _st.N = N
    _st.size = size
    _st.X = list(X) + [1] * (size - N)
    _st.Y = list(Y) + [1] * (size - N)
    _st.prod_mod = [1] * (2 * size)
    _st.best_mod = [0] * (2 * size)
    _st.prod_log = [0.0] * (2 * size)
    _st.best_log = [float("-inf")] * (2 * size)
    for i in range(size):
        _set_leaf(size + i, _st.X[i], _st.Y[i])
    for i in range(size - 1, 0, -1):
        _pull(i)

def _set_leaf(node, x, y):
    _st.prod_mod[node] = x % MOD
    _st.best_mod[node] = (x % MOD) * (y % MOD) % MOD
    lx = math.log(x) if x > 0 else float("-inf")
    ly = math.log(y) if y > 0 else float("-inf")
    _st.prod_log[node] = lx
    _st.best_log[node] = lx + ly

def _pull(i):
    a, b = 2 * i, 2 * i + 1
    _st.prod_mod[i] = _st.prod_mod[a] * _st.prod_mod[b] % MOD
    _st.prod_log[i] = _st.prod_log[a] + _st.prod_log[b]
    cand_log = _st.prod_log[a] + _st.best_log[b]
    if _st.best_log[a] >= cand_log:
        _st.best_log[i] = _st.best_log[a]
        _st.best_mod[i] = _st.best_mod[a]
    else:
        _st.best_log[i] = cand_log
        _st.best_mod[i] = _st.prod_mod[a] * _st.best_mod[b] % MOD

def _answer():
    return _st.best_mod[1] % MOD

def init(N, X, Y):
    _build(N, list(X), list(Y))
    return _answer()

def _update(pos, val, is_x):
    if is_x:
        _st.X[pos] = val
    else:
        _st.Y[pos] = val
    node = _st.size + pos
    _set_leaf(node, _st.X[pos], _st.Y[pos])
    node //= 2
    while node:
        _pull(node)
        node //= 2
    return _answer()

def updateX(pos, val):
    return _update(pos, val, True)

def updateY(pos, val):
    return _update(pos, val, False)
