import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    a = data[2:2 + n]
    l, r = data[2 + n], data[3 + n]
    # Sparse table for RMQ max.
    LOG = (n).bit_length()
    st = [a[:]]
    j = 1
    while (1 << j) <= n:
        prev = st[-1]
        step = 1 << (j - 1)
        size = n - (1 << j) + 1
        st.append([prev[i] if prev[i] >= prev[i + step] else prev[i + step] for i in range(size)])
        j += 1
    logs = [0] * (n + 1)
    for i in range(2, n + 1):
        logs[i] = logs[i // 2] + 1

    def range_max(l, r):  # 1-indexed inclusive
        length = r - l + 1
        k = logs[length]
        row = st[k]
        x = row[l - 1]
        y = row[r - (1 << k)]
        return x if x >= y else y

    out = []
    for _ in range(q):
        ans = range_max(l, r)
        out.append(str(ans))
        nl = (l ^ ans) % n
        nr = (r ^ ans) % n
        if nl <= nr:
            l, r = nl + 1, nr + 1
        else:
            l, r = nr + 1, nl + 1
    sys.stdout.write("\n".join(out))

main()
