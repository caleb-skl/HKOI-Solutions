import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    vals = data[1:1 + n * n]
    INF = 10 ** 15
    d = []
    for i in range(n):
        row = []
        for j in range(n):
            w = vals[i * n + j]
            if i == j:
                row.append(0)
            elif w == 0:
                row.append(INF)
            else:
                row.append(w)
        d.append(row)
    for k in range(n):
        dk = d[k]
        for i in range(n):
            dik = d[i][k]
            if dik == INF:
                continue
            di = d[i]
            base = dik
            for j in range(n):
                nd = base + dk[j]
                if nd < di[j]:
                    di[j] = nd
    out = []
    for i in range(n):
        out.append(" ".join(str(x) if x != INF else "-1" for x in d[i]))
    sys.stdout.write("\n".join(out))

main()
