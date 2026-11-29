import sys
import heapq

MAXTHR = 100000

def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    pos = 0
    n = data[pos]; pos += 1
    V = [0] * n; T = [0] * n; S = [0] * n
    for i in range(n):
        V[i] = data[pos]; T[i] = data[pos + 1]; S[i] = data[pos + 2]; pos += 3
    m = data[pos]; pos += 1
    intervals = [[] for _ in range(n)]
    productions = {}
    events = []  # (time, seq, kind, payload) kind: 0 production, 1 arrival, 2 finish
    seq = 0
    for _ in range(m):
        kind = data[pos]; pos += 1
        if kind == 1:
            d = data[pos]; x = data[pos + 1]; pos += 2
            productions[x] = productions.get(x, 0) + d
        else:
            e = data[pos] - 1; y = data[pos + 1]; z = data[pos + 2]; pos += 3
            intervals[e].append((y, z))
    for i in range(n):
        intervals[i].sort()
        for (y, z) in intervals[i]:
            heapq.heappush(events, (y, seq, 1, i)); seq += 1
    for t, d in productions.items():
        heapq.heappush(events, (t, seq, 0, d)); seq += 1

    # Fenwick tree over threshold values 0..MAXTHR (bucket non-empty flags)
    bit = [0] * (MAXTHR + 3)
    def bit_add(thr, delta):
        i = thr + 1
        while i < len(bit):
            bit[i] += delta
            i += i & (-i)
    def bit_sum(thr):  # sum over thresholds [0..thr]; thr may be -1
        if thr < 0:
            return 0
        i = thr + 1
        s = 0
        while i > 0:
            s += bit[i]
            i -= i & (-i)
        return s
    def bit_kth(k):  # smallest thr with prefix sum >= k (k >= 1)
        idx = 0
        step = 1 << 17
        while step:
            nxt = idx + step
            if nxt < len(bit) and bit[nxt] < k:
                k -= bit[nxt]
                idx = nxt
            step >>= 1
        return idx  # BIT position idx (0-based thr = idx) -> thr = idx
    buckets = {}
    bucket_nonempty = set()
    stamp = [0] * n
    busy_until = [-1] * n
    last_finish = [-1] * n
    ptr = [0] * n
    cnt = [0] * n
    sink = 0

    def home(i, t):
        iv = intervals[i]
        p = ptr[i]
        while p < len(iv) and iv[p][1] < t:
            p += 1
        ptr[i] = p
        return p < len(iv) and iv[p][0] <= t <= iv[p][1]

    def cur_thr(i, t):
        return S[i] if last_finish[i] == t else T[i]

    def push_candidate(i, t):
        th = cur_thr(i, t)
        stamp[i] += 1
        b = buckets.get(th)
        if b is None:
            b = buckets[th] = []
        heapq.heappush(b, (i, stamp[i]))
        if th not in bucket_nonempty:
            bucket_nonempty.add(th)
            bit_add(th, 1)

    def pickup_loop(t):
        nonlocal sink
        while sink > 0:
            total = bit_sum(min(sink - 1, MAXTHR))
            if total == 0:
                return
            th_star = bit_kth(total)
            b = buckets[th_star]
            assigned = False
            while b:
                i, st = heapq.heappop(b)
                if st != stamp[i]:
                    continue
                if not home(i, t) or busy_until[i] > t:
                    continue
                if cur_thr(i, t) != th_star:
                    push_candidate(i, t)
                    continue
                z = intervals[i][ptr[i]][1]
                if t + V[i] > z + 1:
                    continue  # cannot finish before leaving; never again this stay
                sink -= 1
                cnt[i] += 1
                busy_until[i] = t + V[i]
                last_finish[i] = t + V[i]
                heapq.heappush(events, (t + V[i], seq_next[0], 2, i))
                seq_next[0] += 1
                assigned = True
                break
            if not b and th_star in bucket_nonempty:
                bucket_nonempty.discard(th_star)
                bit_add(th_star, -1)
            if not assigned and not b:
                continue
            if not assigned:
                return

    seq_next = [seq]
    while events:
        t = events[0][0]
        group = []
        while events and events[0][0] == t:
            group.append(heapq.heappop(events))
        for (_, _, kind, payload) in group:
            if kind == 0:
                sink += payload
            else:
                push_candidate(payload, t)
        pickup_loop(t)
    sys.stdout.write("\n".join(map(str, cnt)) + "\n")

if __name__ == "__main__":
    solve()
