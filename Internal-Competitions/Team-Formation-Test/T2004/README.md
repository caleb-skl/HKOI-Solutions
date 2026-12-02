# T2004 Divisibility

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2004). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Split the digit string S (N ≤ 10^5, leading zeros allowed in parts) into exactly K non-empty contiguous parts, each divisible by D (D ≤ 10^8). Output any such split (K lines), or "Impossible".

## Answer

Write D = M₂ · D′ with M₂ = 2^a·5^b and gcd(D′, 10) = 1, and let L = max(a, b). A part must be divisible by both factors.

For D′ the factor 10 is invertible, and with prefix remainders P[i] the part (j, i] is divisible by D′ iff V[j] = V[i], where V[i] = P[i]·10^(N−i) mod D′ — so every cut point of a valid split lies in the single V-class of position 0. For M₂ there is no inverse; instead the part (j, i] is divisible by M₂ iff its value mod M₂ is 0, which for parts of length ≥ L depends only on the last L digits (since 10^L ≡ 0 mod M₂), and for shorter parts is checked directly from prefix remainders mod M₂.

The DP runs over the class positions only, with bitsets over part counts: dp[t] = set of achievable counts for the prefix ending at the t-th class position. Predecessors split into "far" ones (distance ≥ L), whose M₂ condition depends only on the current position and whose dp bitsets are folded into a running prefix-OR, and "near" ones (at most L), checked individually. Checkpoints every 384 class positions (with the far-OR, prefix-OR and a window of recent bitsets) keep memory bounded, and the split is reconstructed by walking predecessors back — near ones directly, far ones by binary-searching the prefix-OR checkpoints for the segment where the needed count bit first appears.

Validation: all six official samples produce valid splits (two differ from the printed samples, which are also valid); 600 randomised small cases (N ≤ 12, D ranging over 1, small composites, 2^26, 7·125, 10^8−1, …) agree with a brute-force oracle on both feasibility and split validity; large solvable instances (N = 10^5, K = 20000) run in about a second. Nothing was submitted to the judge; solutions are written and tested locally only.
