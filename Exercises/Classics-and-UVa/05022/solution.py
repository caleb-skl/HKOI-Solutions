import sys
from array import array
from collections import deque

INF = 30000

def bounded_add(source, v, maxk, add):
    # target[s] = min over 0<=k<=maxk of source[s - k*v] + k + add  (source, target are array('h'))
    n = len(source) - 1
    target = array("h", [INF]) * (n + 1)
    for r in range(v):
        dq = deque()
        j = 0
        s = r
        while s <= n:
            val = source[s] - j
            while dq and dq[-1][1] >= val:
                dq.pop()
            dq.append((j, val))
            while dq and dq[0][0] < j - maxk:
                dq.popleft()
            best = dq[0][1] + j + add
            target[s] = best if best < INF else INF
            j += 1
            s += v
    return target

def main():
    tokens = sys.stdin.read().split()
    if not tokens:
        return
    fare = int(round(float(tokens[0]) * 10))
    rest = tokens[1:]
    coins = []
    if rest and "." not in rest[0] and rest[0].lstrip("-").isdigit() and int(rest[0]) == len(rest) - 1:
        coin_tokens = rest[1:]
    else:
        coin_tokens = rest
    for tok in coin_tokens:
        coins.append(int(round(float(tok) * 10)))
    from collections import Counter
    counts = sorted(Counter(coins).items())  # (value_in_tenths, count)
    MAXCH = 20  # $2 in tenths
    # layers[i][t][s] = min coins using first i denominations, kept sum s, change sum t
    layer0 = [array("h", [INF]) * (fare + 1) for _ in range(MAXCH + 1)]
    layer0[0][0] = 0
    layers = [layer0]
    for v, c in counts:
        prev = layers[-1]
        cur = [array("h", [INF]) * (fare + 1) for _ in range(MAXCH + 1)]
        for g in range(0, min(c, MAXCH // v) + 1):
            maxk = c - g
            for t in range(0, MAXCH - g * v + 1):
                src = prev[t]
                if min(src) >= INF:
                    continue
                tgt = bounded_add(src, v, maxk, g)
                dst = cur[t + g * v]
                for s in range(fare + 1):
                    if tgt[s] < dst[s]:
                        dst[s] = tgt[s]
        layers.append(cur)
    final = layers[-1]
    best_t = -1
    best_val = INF
    for t in range(MAXCH + 1):
        if final[t][fare] < best_val:
            best_val = final[t][fare]
            best_t = t
    # reconstruct
    given = []
    s = fare
    t = best_t
    val = best_val
    for i in range(len(counts), 0, -1):
        v, c = counts[i - 1]
        prev = layers[i - 1]
        found = False
        for g in range(0, min(c, t // v) + 1):
            for k in range(0, min(c - g, s // v) + 1):
                if prev[t - g * v][s - k * v] + k + g == val:
                    given.extend([v] * (k + g))
                    s -= k * v
                    t -= g * v
                    val -= k + g
                    found = True
                    break
            if found:
                break
        assert found, "reconstruction failed"
    given.sort()
    out = [str(len(given))]
    for v in given:
        out.append(str(v // 10) if v % 10 == 0 else f"{v // 10}.{v % 10}")
    sys.stdout.write("\n".join(out))

main()
