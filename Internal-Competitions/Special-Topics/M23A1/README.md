# M23A1 The Great Wilderness Calculation

Source: Internal Competitions / Special Topics — M23A1 The Great Wilderness Calculation (China Computer Federation). Construction task with a special checker, 1.000 s / 256 MB.

## Problem

The submitted program reads one task number (1–10) and prints a *computational-node program* (at most 10⁴ nodes). Each line defines one node, whose value may use earlier nodes only:

| Node | Meaning |
|---|---|
| `I` | read a real number |
| `O i` | output x_i |
| `+ i j` | x_i + x_j |
| `C i c` | x_i + c (c a decimal constant, ≤ 90 decimal places) |
| `- i` | −x_i |
| `< i k` | x_i · 2^k (0 ≤ k ≤ 10000) |
| `> i k` | x_i · 2^(−k) |
| `S i` | sigmoid s(x_i) = 1 / (1 + e^(−x_i)) |
| `P i j` | compare: −1, 0 or 1 |
| `M i j` | max(x_i, x_j) |
| `* i j` | x_i · x_j |

Arithmetic is decimal fixed-point with 90 fractional digits. The checker runs the node program on generated inputs: an output off by more than 10^(−9), or any output-node value above 10^1000, scores 0 for that task. Otherwise each of the 10 tasks scores by node count against printed thresholds w_1…w_10 (10 points if n ≤ w_10, down to 1 point if n ≤ w_1), **minus 4 points for each of the node TYPES P, M, \* used at all** (per type, not per use). The 10 tasks: (1) −2a − 2b; (2) 1/(1 + e^{17a}); (3) sign(a); (4) |a|; (5) value of 32 input bits; (6) 32 output bits of a < 2³²; (7) bitwise XOR of two numbers < 2³²; (8) a^10; (9) sort 16 reals; (10) (a·b) mod m.

The page's Output-format paragraph is truncated as printed; the format above is confirmed by the downloadable sample checker (`checker.cpp`), which was used to validate everything below.

## Answer

`solution.cpp` is a generator: it reads the task number and emits the node program. The shared trick is that **the S node is a comparator**: feed it a value whose sign decides the answer and whose magnitude is bounded away from 0 (the constructions arrange a gap of at least 0.5, then scale by 2^8), and s() returns 0 or 1 with error around 10^{−47} in the checker's own arithmetic — far inside the 10^{−9} tolerance — so tasks 3 and 6 need no P node at all.

| Task | Nodes | Construction | Score |
|---|---|---|---|
| 1 | 6 | (a + b), ×2, negate | 10 |
| 2 | 6 | 17a = 16a + a, negate, S: s(−17a) is exactly the target | 10 |
| 3 | 6 | s(2³⁵·a) saturates to 0/½/1; 2s − 1 = sign(a) (a = 0 gives s = ½ exactly) | 10 |
| 4 | 4 | \|a\| = max(a, −a) | 6 (M type −4) |
| 5 | 95 | Horner: v = 2v + bit, 31 steps | 10 (n = w_10 = 95 exactly) |
| 6 | 222 | top-down bit extraction with the sigmoid comparator: bit_i = s(2⁸·(rem − 2^i + 0.5)), rem −= bit_i·2^i | 8 |
| 7 | 603 | extract both numbers' bits as in task 6; xor = ba + bb − 2·ba·bb; Horner back | 6 (* type −4) |
| 8 | 6 | a², a⁴, a⁸, a^10 by squaring (exact: a^10 has ≤ 90 decimals) | 6 (* type −4) |
| 9 | 284 | Batcher odd-even mergesort network, 63 compare-exchanges; min = x + y − max | 6 (M type −4) |
| 10 | 581 | a·b, then 64 steps of long division: bit_i = s(2⁸·(rem − m·2^i + 0.5)), rem −= bit_i·m·2^i | 6 (* type −4) |

Estimated total **78 / 100**. All ten constructions were run through the official sample checker (downloaded from the task page) on edge cases and random inputs — zero failures: task 5 and 6/7 are exact to the checker's fixed-point precision, the sigmoid-comparator tasks are within ~10^{−47}, and task 10's remainder drift over 64 steps stays under ~10^{−26}, far inside both the 10^{−9} tolerance and the 0.5 comparator gap.

File: `solution.cpp` (C++20 generator; the emitted node programs are its output).
