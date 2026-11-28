import sys

def solve_case(S, B, X, Y):
    P = [X[i] + X[(i + 1) % S] for i in range(S)]
    best = None
    for start in range(S):
        # dp over positions start..start+S-1 (linearised), ball k placed at position p
        prev = {start: Y[0] * P[start]}
        for k in range(1, B):
            cur = {}
            bestprev = {}
            # prefix minima of prev by position
            positions = sorted(prev.keys())
            run_min = None
            run_at = None
            pi = 0
            for p in range(start + 2 * k, start + S - 1):
                while pi < len(positions) and positions[pi] <= p - 2:
                    if run_min is None or prev[positions[pi]] < run_min:
                        run_min = prev[positions[pi]]
                    pi += 1
                if run_min is not None:
                    cur[p] = run_min + Y[k] * P[p % S]
            prev = cur
            if not prev:
                break
        if prev:
            cand = min(prev.values())
            if best is None or cand < best:
                best = cand
    return -best

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    i = 0
    while i + 1 < len(data) + 1 and i < len(data):
        if i + 1 >= len(data):
            break
        S = data[i]
        B = data[i + 1]
        if S == 0 and B == 0:
            break
        X = data[i + 2:i + 2 + S]
        Y = data[i + 2 + S:i + 2 + S + B]
        if len(X) < S or len(Y) < B:
            break
        out.append(str(solve_case(S, B, X, Y)))
        i += 2 + S + B
    sys.stdout.write("\n".join(out))

main()
