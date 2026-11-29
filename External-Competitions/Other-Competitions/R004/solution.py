# The Next Number: the list holds every number
# whose counts of digits 1..9 equal those of N
# (zeros are free), in ascending order. Find the
# next one after N. Try, from the rightmost
# position leftwards, to raise one digit and fill
# the suffix minimally (zeros first, then the
# remaining required digits ascending). If no
# position works, take one more digit: smallest
# leading digit, then all zeros, then the rest
# ascending. N is handled as a string (up to 10^20).

import sys

def next_number(s):
    D = [0] * 10
    for ch in s:
        D[int(ch)] += 1
    L = len(s)
    digits = [int(ch) for ch in s]
    used = [0] * 10
    # try positions from rightmost; maintain prefix counts incrementally
    pref = []
    u = [0] * 10
    for ch in s:
        pref.append(u[:])
        u[int(ch)] += 1
    for p in range(L - 1, -1, -1):
        used = pref[p]
        for d in range(digits[p] + 1, 10):
            if used[d] + 1 > D[d]:
                continue
            rem = [D[i] - used[i] for i in range(10)]
            rem[d] -= 1
            R = sum(rem[1:])
            suffix_len = L - p - 1
            if R > suffix_len:
                continue
            suffix = "0" * (suffix_len - R) + "".join(str(i) * rem[i] for i in range(1, 10))
            return s[:p] + str(d) + suffix
    Z = sum(D[1:])
    lead = next(i for i in range(1, 10) if D[i] > 0)
    rem = D[:]
    rem[lead] -= 1
    zeros = (L + 1) - Z
    return str(lead) + "0" * zeros + "".join(str(i) * rem[i] for i in range(1, 10))

def solve():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    t = int(data[0])
    out = []
    for case in range(1, t + 1):
        s = data[case].decode()
        out.append(f"Case #{case}: {next_number(s)}")
    sys.stdout.write("\n".join(out) + "\n")

solve()
