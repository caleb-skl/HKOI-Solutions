# T2003 Pac Man

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2003). Standard stdin/stdout task with a special judge (100% for the minimum K with the lexicographically smallest operation sequence, 50% for minimum K with any valid sequence). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N ghosts with powers A_i stand in a row; Pac-man starts with power C and eats them in order. Eating succeeds iff his current power is strictly greater than the ghost's; afterwards his power increases by the ghost's power — except the FIRST eating, which decreases his power by the ghost's power instead. An operation names a ghost by its initial index and moves it to the front. Rearrange the ghosts to make Pac-man LOSE, using the minimum number of operations K; among those, give the lexicographically smallest operation sequence. If no rearrangement makes him lose, output "Pac-man is strong!" (If the original order already loses, K = 0.)

Note: the goal is to make Pac-man lose, not to help him eat — an early research pass inverted this and the samples only make sense with the correct goal (confirmed on a careful re-read of the page; the page itself does not rotate).

## Answer

A minimal sequence moves each ghost at most once, so the final order is the moved ghosts in reverse operation order followed by the unmoved ghosts in their original order.

- **K = 0**: simulate the original order.
- **Strong**: for N ≥ 2, some rearrangement loses iff two distinct ghosts have A_x + A_y ≥ C — put one first (power drops to C − A_x) and the other second (it is not strictly less than the remaining power). Hence he is strong iff the two largest powers sum to less than C. (For N = 1 he is strong iff A_1 < C.)
- **K = 1**: moving ghost x to the front loses iff A_x ≥ C, or some later ghost's margin C + (prefix sums) − A_x or − 2A_x (depending on whether it stood before or after x) drops to ≤ 0 — an O(1) test per x with prefix/suffix minima of base_i = C + S_{i−1} − A_i; scan x in increasing index order.
- **K = 2**: if K = 1 fails, a pair with A_x + A_y ≥ C always loses at the second ghost, so K ≤ 2. Other 2-sequences can also lose later in the unmoved tail; their margins split into three index regions with constants in A_x, A_y over range minima of base_i (sparse table), giving an O(1) exact test per pair. Scanning pairs in lexicographic order yields the minimum sequence.

Validation: all four official samples reproduce exactly (including sample 2's lexicographic (2, 3) over sample 3's (3, 2)); 3,000 randomised small cases (N ≤ 7) match a brute-force oracle that enumerates all permutations and all operation sequences — verdict, K, and the exact sequence all agree, and no case ever needs more than 2 operations. Nothing was submitted to the judge; solutions are written and tested locally only.
