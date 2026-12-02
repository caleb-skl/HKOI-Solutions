# G276 — I Am Going Down!

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G276). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given N, A, B, decide whether there are strings S_A, S_B of length N over {+, −} such that, with morale after day i defined as max(0, (#plus − #minus) among the first i characters), Alice's morale is at least Bob's on every day, and the final morales are exactly A and B. Output "Possible" with such a pair of strings, or "Impossible".

## Answer

`solution.cpp` (C++20). The morale definition is the literal one — the value max(0, plus − minus) per prefix — and Sample 2 pins it: (7, 6, 3) is Impossible because a positive final morale v in N steps must equal 2p − N for some p, so v ≡ N (mod 2); the reflected-walk (recursive clamp) reading would let "−++++++" end at 6 and make the sample Possible, so it is refuted. Hence a target v is reachable iff v = 0 or v ≡ N (mod 2). Dominance on day N forces A ≥ B, and that is also sufficient: Alice takes all her pluses first then her minuses (her morale is never clamped and ends at A); Bob takes all minuses first then pluses (morale 0 until late, then climbing to B); a zero target is all minuses. The pointwise inequality holds piece by piece: where Bob is 0 there is nothing to show, and on the overlap of Alice's descent and Bob's ascent the gap a_i − b_i is minimised at i = N, where it equals A − B ≥ 0.

## Verification

Both samples reproduced (the emitted pair for sample 1 differs from the printed one, as the special judge allows). 150 random (N, A, B) with N ≤ 7 match an exhaustive search over all string pairs, and every emitted pair is re-checked for length, final morales and dominance.
