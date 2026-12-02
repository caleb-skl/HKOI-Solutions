# J253 Tournament II

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J253). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

In an N-contestant elimination tournament (each round eliminates the slowest contestant, ties broken by smallest index), the database kept every contestant's speeds but lost the round labels. Reconstruct a consistent speed matrix, or output "oh no". N ≤ 1200.

## Answer

A contestant's record count equals the round of their elimination (the champion has N − 1 records), so the counts must be exactly {1, 2, …, N − 1, N − 1}; anything else is impossible. Exactly two contestants have N − 1 records, so try each as champion. Simulate the rounds forward: every non-champion reserves its smallest record for its own elimination round (this leaves its largest records for surviving earlier rounds and makes its elimination speed the easiest to beat), and in each round every survivor plays its smallest acceptable record — faster than the eliminee's speed, or equal with a larger index. An exchange argument shows the greedy never gets stuck when a reconstruction exists for that champion; if some survivor has no acceptable record, try the other champion.

Validation: all four samples behave as required (sample 2's reconstruction differs from the printed one but satisfies the same records and elimination rules); 150 random simulated tournaments are reconstructed validly, and 60 random tiny record sets agree with a brute-force feasibility search. Nothing was submitted to the judge; solutions are written and tested locally only.
