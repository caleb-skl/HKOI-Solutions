import sys

def josephus(n, k):
    if k == 1:
        return n - 1
    res = 0
    m = 1
    while m < n:
        if res < m:
            t = (m - res - 1) // (k - 1)
            t = min(t, n - m)
            if t > 0:
                res += t * k
                m += t
                continue
        m += 1
        res = (res + k) % m
    return res

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    n, k = int(data[0]), int(data[1])
    print(josephus(n, k))

main()
