# J244 Passing Rate

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J244). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Each of N students has a score A_i that may be changed to any integer in [A_i − D, A_i + D], independently. A student passes if their final score is at least the class average of the final scores. Maximise the number of passers.

## Answer

The passers can be taken to be the k highest scores: if a higher-A student fails while a lower-A student passes, shifting both values by the difference of their A's swaps their roles while preserving the total. For a fixed k, the top k all pass iff the average can be kept at or below the weakest passer's value — with a floor m for the passers, the total is minimised by setting passers to max(A_i − D, m) and everyone else to A_i − D, and the condition N·m ≥ that minimum is monotone in m, so it suffices to test m* = min over passers of (A_i + D). Feasibility is monotone in k, giving a binary search; prefix sums over the sorted scores make each check O(log N).

Validation: both samples reproduce, and 200 random small instances match brute force over all score combinations. (An earlier draft also forced the non-passers to stay strictly below the average — they are in fact free to pass as well — which the brute force caught and the final version drops.) Nothing was submitted to the judge; solutions are written and tested locally only.
