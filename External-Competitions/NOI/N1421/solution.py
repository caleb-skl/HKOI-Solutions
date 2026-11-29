# NOI 2014 "動物園" (Zoo).
# For each prefix, num[i] counts its borders (proper
# prefix = suffix) whose length is at most half the
# prefix length. With the KMP prefix function pi, the
# borders of prefix i are the pi-chain of i. Let
# cnt[x] = number of borders of x (cnt[0] = 0,
# cnt[x] = cnt[pi[x]] + 1) and half[i] = the longest
# border of i not longer than i/2, found by binary
# lifting on the pi tree (pi values strictly decrease
# along the chain). Then num[i] = cnt[half[i]] + 1
# when half[i] > 0, else 0. The answer is the product
# of (num[i] + 1) over all prefixes, mod 1e9+7.

import sys

MOD = 1000000007

def solve():
    lines = sys.stdin.read().split()
    if not lines:
        return
    t = int(lines[0])
    out = []
    for S in lines[1:1 + t]:
        L = len(S)
        pi = [0] * (L + 1)
        for i in range(2, L + 1):
            j = pi[i - 1]
            while j > 0 and S[j] != S[i - 1]:
                j = pi[j]
            if S[j] == S[i - 1]:
                j += 1
            pi[i] = j
        cnt = [0] * (L + 1)
        for i in range(1, L + 1):
            cnt[i] = cnt[pi[i]] + (1 if pi[i] > 0 else 0)
        LOG = max(1, L.bit_length())
        up = [[0] * (L + 1) for _ in range(LOG)]
        up[0] = pi[:]
        for k in range(1, LOG):
            prev, cur = up[k - 1], up[k]
            for i in range(L + 1):
                cur[i] = prev[prev[i]]
        ans = 1
        for i in range(1, L + 1):
            u = i
            for k in range(LOG - 1, -1, -1):
                anc = up[k][u]
                if anc > i // 2:
                    u = anc
            half = pi[u]
            num = cnt[half] + 1 if half > 0 else 0
            ans = ans * (num + 1) % MOD
        out.append(str(ans))
    sys.stdout.write("\n".join(out) + "\n")

solve()
