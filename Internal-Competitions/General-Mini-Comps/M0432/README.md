# M0432 Amida de Go IV

Source: [HKOI Online Judge — M0432](https://judge.hkoi.org/task/M0432) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N parallel tracks of length L run north–south (1 ≤ N ≤ 10,000, L ≤ 10⁹). One cow per track walks south at speed 1. Each of M bridges (0 ≤ M ≤ 100,000) joins tracks A and A+1 at distance B from the north end. When a cow reaches a bridge it waits until a cow is at the other side; then both cross (the gap is 1 unit wide, so crossing takes 1 second) and continue on the other track — the ghost-leg (amida) swap. Print the time when all cows reach the south end.

Sample: N=3, L=6, bridges (1, 2) and (2, 5) → `8`.

The statement never spells out the crossing time or the swap; both are inferred (crossing the 1-unit gap at speed 1 takes 1 s, and "cross the bridge" lands each cow on the other track). The sample is consistent with this reading.

## Answer

[solution.cpp](solution.cpp). A cow's arrival at height h equals h + d, where d is its accumulated delay (waiting + crossing), since it moves at speed 1 whenever not delayed. Process the bridges in increasing B: the cows currently on the two tracks have delays dₓ, d_y; they meet at B + max(dₓ, d_y), cross, and both continue with delay max(dₓ, d_y) + 1 on the swapped tracks. Every cow finishes at L + d; print the maximum. O(N + M). Verified against an independent event-driven physical simulation (explicit positions, waiting and crossing) on 60 random instances; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
