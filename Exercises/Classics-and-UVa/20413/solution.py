import sys

def analyse(series):
    up = []
    down = []
    cur_dir = 0
    cur_len = 0
    pending = 0
    for a, b in zip(series, series[1:]):
        t = (b > a) - (b < a)
        if t == 0:
            if cur_dir != 0:
                cur_len += 1
            else:
                pending += 1
        elif cur_dir == 0:
            cur_dir = t
            cur_len = pending + 1
            pending = 0
        elif t == cur_dir:
            cur_len += 1
        else:
            (up if cur_dir > 0 else down).append(cur_len)
            cur_dir = t
            cur_len = 1
    if cur_dir != 0:
        (up if cur_dir > 0 else down).append(cur_len)
    ua = sum(up) / len(up) if up else 0.0
    da = sum(down) / len(down) if down else 0.0
    return ua, da

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    series = []
    for x in data:
        if x == 0:
            if not series:
                break
            ua, da = analyse(series)
            out.append(f"Nr values = {len(series)}:  {ua:.6f} {da:.6f}")
            series = []
        else:
            series.append(x)
    sys.stdout.write("\n".join(out))

main()
