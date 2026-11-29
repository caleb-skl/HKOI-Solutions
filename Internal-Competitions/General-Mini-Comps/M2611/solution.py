import sys

# Frame options: (balls tuple, output string)
OPTS = []
OPTS.append(((10,), "X"))
for _a in range(10):
    OPTS.append(((_a, 10 - _a), "%d /" % _a))
for _a in range(10):
    for _b in range(10 - _a):
        OPTS.append(((_a, _b), "%d %d" % (_a, _b)))


def _roll(state, pins):
    """Roll one ball with pending-bonus state (x, y); return (gain, new_state)."""
    x, y = state
    return pins * (1 + x), (y, 0)


def _apply_frame(state, balls):
    """Score one frame; return (gain, new_state)."""
    total = 0
    st = state
    for p in balls:
        g, st = _roll(st, p)
        total += g
    if len(balls) == 1:  # strike: bonus on next two balls
        st = (st[0] + 1, st[1] + 1)
    elif balls[0] + balls[1] == 10:  # spare: bonus on next ball
        st = (st[0] + 1, st[1])
    return total, st


def construct_dp(N, K):
    """Exact DP constructor (used for N <= 3). Returns list of frame strings or None."""
    # layer: dict (state) -> dict total -> (prev_state, prev_total, frame_str)
    layer = {(0, 0): {0: None}}
    layers = [layer]
    for _ in range(N):
        cur = {}
        for st, totals in layers[-1].items():
            for balls, s in OPTS:
                gain, nst = _apply_frame(st, balls)
                slot = cur.setdefault(nst, {})
                for t in totals:
                    nt = t + gain
                    if nt <= K and nt not in slot:
                        slot[nt] = (st, t, s)
        layers.append(cur)
    final = None
    for st, totals in layers[N].items():
        if K in totals:
            final = (st, K)
            break
    if final is None:
        return None
    frames = []
    st, t = final
    for i in range(N, 0, -1):
        pst, pt, s = layers[i][st][t]
        frames.append(s)
        st, t = pst, pt
    frames.reverse()
    return frames


def construct_big(N, K):
    """Constructive scheme for N >= 4. Assumes 0 <= K <= 30N-30."""
    if K <= 9 * N:  # all open frames
        frames = []
        rem = K
        for _ in range(N):
            a = min(9, rem)
            rem -= a
            frames.append("%d 0" % a)
        return frames
    if K >= 30 * N - 60:  # top band
        rem = K - (30 * N - 60)
        if K == 30 * N - 30:
            return ["X"] * N
        if K >= 30 * N - 40:
            a = K - (30 * N - 40)
            return ["X"] * (N - 1) + ["%d /" % a]
        if rem == 1:
            # spare family: (N-2) strikes, a spare, an open frame;
            # total = 30N - 70 + a + 2c + d, here a + 2c + d = 11
            return ["X"] * (N - 2) + ["9 /", "1 0"]
        for c in range(10):
            rest = rem - 3 * c
            if rest >= 0 and rest % 2 == 0:
                d = rest // 2
                if c + d <= 9:
                    return ["X"] * (N - 1) + ["%d %d" % (c, d)]
        return None
    # mid band: s strike frames, then tuned open frames
    s = 1
    while s < N - 2 and (30 * (s + 1) - 30) <= K:
        s += 1
    frames = ["X"] * s
    if s == 1:
        rem = K - 10
        a2 = min(9, rem // 2)
        r = rem - 2 * a2
        frames.append("%d 0" % a2)
        for _ in range(N - 2):
            a = min(9, r)
            r -= a
            frames.append("%d 0" % a)
        return frames
    rem = K - (30 * s - 30)
    a = min(9, rem // 3)
    r = rem - 3 * a
    if r > 9 * (N - s - 1):  # push more into a (defensive; not expected)
        a = 9
        r = rem - 27
    frames.append("%d 0" % a)
    for _ in range(N - s - 1):
        x = min(9, r)
        r -= x
        frames.append("%d 0" % x)
    return frames


def construct(N, K):
    if K < 0:
        return None
    if N <= 3:
        return construct_dp(N, K)
    if K > 30 * N - 30:
        return None
    return construct_big(N, K)


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    N, K = data[0], data[1]
    frames = construct(N, K)
    if frames is None:
        print("No")
    else:
        print("Yes")
        print("\n".join(frames))


if __name__ == "__main__":
    solve()
