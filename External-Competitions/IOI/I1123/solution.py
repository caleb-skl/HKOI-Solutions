import sys
from math import comb

# IOI 2011 "Parrots" (HKOI version, two-mode stdin/stdout).
# The decoder receives only the multiset of parrot values, so the
# message is encoded as a single integer J = M * 64 + N (M = the
# message read as a big-endian number, N = its length in bytes)
# and J is written in the combinatorial number system: choose the
# smallest R with C(R + 255, R) > J, then the multiset is the
# combination of R values whose combinadic rank is J. This is
# information-theoretically optimal for this channel (it uses
# the smallest possible R for every message). Note that the
# page's cap of 64 parrots cannot cover arbitrary messages of
# length 28 or more: there are only C(319, 64) ~ 2^226.5
# multisets of 64 values, fewer than the 2^256 messages of
# length 32, so the archived encoder meets the cap exactly up
# to N = 27 (R = 63) and uses the information-theoretic minimum
# beyond it (R = 81 at N = 32). Subtask 5's full-marks target
# of R <= 12 is unattainable for arbitrary messages for the
# same reason (C(287, 32) ~ 2^141), so the large-N test data,
# if any, cannot be worst-case arbitrary.

def encode_message(msg):
    n = len(msg)
    J = int.from_bytes(bytes(msg), "big") * 64 + n
    R = 0
    while comb(R + 255, R) <= J:
        R += 1
    # unrank J as a combination c_1 < ... < c_R from [0, 255 + R)
    c = [0] * (R + 1)  # 1-based
    rem = J
    hi = 255 + R - 1
    for i in range(R, 0, -1):
        v = hi
        while comb(v, i) > rem:
            v -= 1
        c[i] = v
        rem -= comb(v, i)
        hi = v - 1
    return [c[i] - (i - 1) for i in range(1, R + 1)]

def decode_message(vals):
    e = sorted(vals)
    R = len(e)
    J = 0
    for i, ev in enumerate(e, start=1):
        J += comb(ev + (i - 1), i)
    n = J % 64
    M = J // 64
    return list(M.to_bytes(n, "big"))

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    mode = data[0]
    if mode == 0:
        n = data[1]
        msg = data[2:2 + n]
        enc = encode_message(msg)
        print(len(enc), *enc)
    else:
        r = data[1]
        vals = data[2:2 + r]
        msg = decode_message(vals)
        print(len(msg), *msg)

solve()
