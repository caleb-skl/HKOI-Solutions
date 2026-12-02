# T191 Distributing Cards

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T191). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N cards stand in a ring, each a Follower (F) or a Spell (S), card i with cost c_i. Bob repeatedly takes one Follower card; after he takes card x, Alice takes the next c_x still-present cards clockwise. Bob may not take x if fewer than c_x cards would remain after his take. Count, modulo 1,000,000,007, the orders in which Bob can take all Follower cards without Alice ever receiving one. N ≤ 2×10^5, 0 ≤ c_i ≤ N. (Spell cards' costs never matter: Bob only ever takes Followers, and taking a Spell could only shrink the gaps Alice needs — it never helps.)

## Answer

Compress the ring to the Follower cards f_0, …, f_{k−1} with gaps g_i = number of Spell cards between f_i and f_{i+1}, and h_i = g_i − c_{f_i}. In this compressed process Bob takes f_i only when the current gap after it is at least c_{f_i}; the take then merges (gap − c) into the previous gap, so gaps only grow. Writing P for the prefix sums of h around the ring (the "walk"), f_i is removable exactly when the walk, starting just after f_i, climbs back to at least P_{i−1} within the block of already-removed cards that follows it. This gives each card a recovery distance ρ: the first position where the walk regains the level P_{i−1}.

Fixing the last-taken card z turns the ring into a line, whose number of valid orders is (k−1)! / Π (ρ(x) + 1) over the line's cards — provided every card recovers before the line ends (x + ρ(x) ≤ z + k − 1 for all cards x in the line); otherwise that z contributes 0. If Σh < 0 the answer is 0 outright. The solution computes the walk over three periods, all ρ by binary search with a sparse-table range maximum, the feasibility windows with a sliding deque maximum, and the products with prefix products and modular inverses. O(k log k) time.

Validation: all four official samples reproduce (1, 2, 0, 0). The compressed model was checked against a direct simulation of the original card process, the counting formula against subset DP on small rings, and the final program against the direct simulation on 800 randomised small cases (N ≤ 8) — zero mismatches throughout. Nothing was submitted to the judge; solutions are written and tested locally only.
