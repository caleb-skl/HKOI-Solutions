# T161 Apple Race

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T161). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are N trees in a row; tree i carries an apple of type T_i and is short (S, climbing cost 1) or tall (T, climbing cost 2). Choose a subset of trees to climb (each at most once) minimising the total cost, subject to K checkpoints: for each i = 1..K, the chosen trees with index ≤ P_i must contain at least i distinct apple types (P_i increasing, repeats allowed). If no subset satisfies all checkpoints, output "Lose".

Two format discrepancies between the page's prose and its samples are resolved in favour of the samples (the archive's standing rule): the samples print the input as one "height type" pair per line rather than a line of heights followed by a line of types, and the first output line contains both the minimum total time and the number of trees climbed (e.g. "3 2"), followed by the chosen tree indices in increasing order. The filed solution's parser accepts both input layouts.

## Answer

Climbing a second tree of an already-collected type never helps, so each type is used at most once, at one of its occurrences. Assign each used type to the first checkpoint where it is counted: a type assigned to checkpoint i needs an occurrence at a position ≤ P_i, and costs 1 if it has a short occurrence there, else 2. Demands are cumulative and each type's availability over checkpoints is a suffix of the checkpoint order, which makes the following greedy optimal: sweep positions in increasing order, keeping the seen-but-unassigned types in two pools — cost-1 types (a short occurrence seen) and cost-2 types (only tall occurrences seen so far, each tagged with the position of its next short occurrence). At each checkpoint, while the collected count is short of the demand, assign a type: prefer a cost-1 type (it cannot get cheaper, while a cost-2 type may still become cost-1); among cost-2 types take the one whose next short occurrence is latest (the least flexible choice first). If both pools are empty, the answer is "Lose". The exchange argument is the standard one for nested (laminar) demands; correctness is also verified empirically below. Complexity O((N + K) log N).

Validation: all four samples reproduce exactly, including the chosen sets (3 2 / "2 4"; 6 3 / "1 2 3"; 5 4 / "3 4 5 6"; "Lose"), and the greedy matches subset brute force on 1,500 randomised small cases, with every returned set re-checked for cost and checkpoint feasibility. Nothing was submitted to the judge; solutions are written and tested locally only.
