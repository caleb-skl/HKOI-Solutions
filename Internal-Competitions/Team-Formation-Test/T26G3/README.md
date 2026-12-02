# T26G3 Annoying Advertisements II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T26G3). Standard stdin/stdout task, 2 s / 256 MB.

## Problem

A game lasts N rounds (2 ≤ N ≤ 10⁵), alternating colouring rounds (odd i) and reward rounds (even i). There are K colours (1 ≤ K ≤ 10⁶); you start with a single uncoloured runner. In a colouring round you must pass through exactly one of C_i gates: a gate of colour 0 leaves your runners' colour unchanged, a gate of colour a ≥ 1 changes it to a (gate colours within a round are distinct). In a reward round you must pass through exactly one of C_i gates (colour B_{i,j}, value X_{i,j}, colours distinct within a round); if your current colour equals the gate's colour you gain X_{i,j} additional runners, otherwise nothing. Σ C_i ≤ 5×10⁵, 1 ≤ X_{i,j} ≤ 10⁴. Maximise the number of runners at the end.

Samples: → 16 (gains 2 + 3 + 10 on top of the starting runner); → 12.

## Answer

Gains are additive and independent of the current runner count, so maximise the total gain. Let dp[c] be the best total gain achievable ending with colour c (colour 0 = uncoloured), −∞ if unreachable. Transitions:

- Reward round: dp[c] += X if a gate of colour c is offered (choosing a non-matching gate gives +0, so staying is never worse), else unchanged.
- Colouring round with a 0 gate: every offered colour a rises to G = max_c dp[c] (arrive from the best colour), other colours keep their values.
- Colouring round without a 0 gate: you must change to an offered colour, so the reachable set resets to exactly the offered colours, each with value G.

Values never decrease, so G is maintained incrementally: it only moves when a reward raises some dp[c] above it. Reachable colours are kept in a hash map; unreachable colours are simply absent. Each gate costs O(1), so the total work is O(Σ C_i) and the answer is 1 + G.

Verified: both samples (16, 12) and 500 randomised tests against a naive O(N·K) DP over all colours.
