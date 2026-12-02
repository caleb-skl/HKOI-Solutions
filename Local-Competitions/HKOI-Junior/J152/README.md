# J152 Royal Bodyguard

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J152). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

All 2^N Boolean profiles (N ≤ 15) are given with accept/reject labels. Design a decision list of N levels: at level i, a profile with x_{p_i} = d_i is decided immediately with outcome a_i and otherwise continues; at the last level a profile is accepted iff x_{p_N} = d_N. Output such a list, or "Impossible".

## Answer

At each level, the profiles decided by the rule (survivors matching the literal) must all share the label a_i; the survivors of the rule form a subcube (the tested coordinate fixed to the opposite value). The solver searches over subcubes by DFS — bitsets over the 2^N profiles for the surviving set, candidate rules restricted to label-homogeneous matches, memoised failures keyed by the partial assignment — with two early exits: an empty surviving set, or a label-constant one, can always be completed by padding with vacuous rules and a final literal that is constant on the remaining subcube (the one genuine exception, a constant function at N = 1, is correctly impossible). At depth N − 1 the search instead checks whether a single literal separates the survivors exactly.

Validation: the sample reproduces one of the two printed acceptable outputs; 60 planted random trees (N ≤ 8) were all recovered with trees verified by simulation, and for N ≤ 3 the existence verdict matched brute-force enumeration of all decision lists on 120 random label functions. Nothing was submitted to the judge; solutions are written and tested locally only.
