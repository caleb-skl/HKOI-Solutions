# M1128 Lucky Bin Packing

Source: [HKOI Online Judge — M1128](https://judge.hkoi.org/task/M1128) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N coins must be put into boxes, each box holding at most K coins. A number is "unlucky" if it is a multiple of U: the number of coins in every box, and the total number of boxes used, must both be lucky. Given the single line `N K U`, print the minimum number of boxes needed, or −1 if it is impossible. (1 ≤ N, K, U ≤ 10^9.)

Samples: `11 6 3` → `4` (boxes of 4, 4, 2, 1; two boxes hold at most 5+5 = 10 < 11, and three boxes is itself a multiple of 3). `12 47 2` → `-1` (with U = 2 every box must hold an odd count and the box count must be odd, but an odd number of odd counts sums to an odd total, never 12).

## Answer

[solution.cpp](solution.cpp). A closed form (the bounds rule out DP). Let K′ be the largest allowed box count ≤ K.

- U = 1: every count is unlucky → −1.
- K′ = 1: every box holds exactly 1 coin, so the answer is N if N % U ≠ 0, else −1.
- U = 2: box counts and the box count must all be odd, so N must be odd; take the smallest odd B ≥ ⌈N / K′⌉ with B ≤ N.
- U ≥ 3, K′ ≥ 2: for B ≥ 2 boxes the achievable totals are exactly the interval [B, B·K′] with a single exception — the total B·K′ − 1 is impossible when K′ % U = 1, because reducing one maximal box by 1 would leave K′ − 1, a forbidden multiple of U, and a reduction of 1 cannot be split. So scan B upward from ⌈N / K′⌉, skipping multiples of U and that one exceptional case; B = 1 is checked directly (N itself must be an allowed count).

The characterisation was verified exhaustively against a DP over achievable sums for all 5,760 combinations of N ≤ 60, K ≤ 12, U ≤ 8 (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
