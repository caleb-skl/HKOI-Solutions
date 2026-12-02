# T26G1 Digit Puzzle II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T26G1). Standard stdin/stdout task, 1 s / 256 MB.

## Problem

Given N even integers A₁..A_N (2 ≤ N ≤ 2×10⁵, −100 ≤ A_i ≤ 100), insert +, − or * into each of the N−1 gaps so that the resulting expression (standard precedence: multiplications before additions/subtractions) has the maximum possible value; output that maximum. It is guaranteed that every choice of operators evaluates to a value in [−10⁹, 10⁹].

Samples: [2, −4, 0, 6, −2] → 18 (2 − (−4) − 0 − 6 × (−2)); [−4, 10, 0, 6, −8] → 54.

## Answer

With precedence, the expression is a sum of signed products of consecutive blocks: the first block is positive, each later block's sign is the + or − that opens it, and * extends a block. Scan left to right with DP state = the signed product q of the currently open block, storing the best completed sum S for each q. For the next number a:

- `*`: q → q·a, S unchanged;
- `+`: close the block (S + q) and open a new block q = +a;
- `−`: close the block (S + q) and open a new block q = −a.

The two closing transitions share the same new completed sum, max over states of (S + q), so each step produces at most (#states + 2) candidates. The answer is max over final states of (S + q).

The state set stays tiny: q is always a product of a suffix of the scanned prefix. Any block product B satisfies |B| ≤ 10⁹ + Σ|A_i| ≤ 1.02×10⁹ — apply the guarantee to the expression that forms exactly that block and puts + between all other (singleton) blocks. Every factor is 0 or ≥ 2 in absolute value, so a nonzero block has at most 30 factors, and the suffix products form a chain of at most ~31 nonzero values (plus 0). Hence the DP is O(N · 31) with a small hash map.

Verified: both samples (18, 54) and 400 randomised tests against brute-force enumeration of all 3^(N−1) operator choices (small values).
