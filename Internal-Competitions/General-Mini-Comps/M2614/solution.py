import sys


def _pc(x):
    return bin(x).count("1")


def _delta(t):
    return _pc(t) - _pc(t - 1)


def _greedy(C, M, order):
    q = [0] * 65  # q[l] = number of chosen t_i with t_i >= 2^l
    pcsum = 0
    maxd = None
    total = 0
    for i in order:
        Ci = C[i]
        if Ci == 0:
            continue
        cap = Ci
        if q[0] >= M:
            cap = 0
        if M <= 60:
            cap = min(cap, (1 << M) - 1)
        for l in range(1, 61):
            if q[l] >= M - l:
                cap = min(cap, (1 << l) - 1)
        if cap <= 0:
            continue
        cands = {cap, 0}
        if cap >= 1:
            cands.add(cap - 1)
        for k in range(61):
            if (cap >> k) & 1:
                cands.add((cap >> (k + 1) << (k + 1)) | ((1 << k) - 1))
            if (1 << k) - 1 <= cap:
                cands.add((1 << k) - 1)
            if (1 << k) <= cap:
                cands.add(1 << k)
        best_t = 0
        for t in cands:
            if t <= 0 or t > cap:
                continue
            nd = _delta(t) if maxd is None else max(maxd, _delta(t))
            if pcsum + _pc(t) - nd <= M - 1 and t > best_t:
                best_t = t
        t = best_t
        if t == 0:
            continue
        total += t
        pcsum += _pc(t)
        maxd = _delta(t) if maxd is None else max(maxd, _delta(t))
        l = 0
        while (1 << l) <= t:
            q[l] += 1
            l += 1
    return total


def best_total(C, M):
    idx = list(range(len(C)))
    orders = [
        idx,
        sorted(idx, key=lambda i: -C[i]),
        sorted(idx, key=lambda i: C[i]),
    ]
    return max(_greedy(C, M, o) for o in orders)


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    N, M = data[0], data[1]
    C = data[2:2 + N]
    print(best_total(C, M))


if __name__ == "__main__":
    solve()
