# T094 Medical Laboratories

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T094). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A rooted tree of N ≤ 100,000 centres (the root is the headquarter); each internal centre i has a meeting cost w_i ≤ 10^6 (leaf lines in the input carry no w). Choose K ≤ 300 leaf centres minimising the sum, over all pairs of chosen centres, of the cost of their lowest common ancestor. Output the minimum cost and the chosen centres in increasing order, or −1 if there are fewer than K leaves. Time limit 1 s, memory 256 MB.

Sample: the 8-centre tree of the statement with K = 3 gives cost 7 with centres 4 5 7.

## Answer

The total cost decomposes per node: Σ_v w_v · C(cnt_v, 2), where cnt_v is the number of chosen leaves in v's subtree. A tree knapsack DP (iterative post-order, subtree sizes capped at K) merges children one at a time, adding w_v · t · s for the pairs split across two children of v. The split given to each child is stored per (node, child, total) as a short integer so an optimal set can be reconstructed top-down.

Validation: the sample reproduces, and 200 randomised small trees match brute-force enumeration of leaf subsets, both in cost and in the validity of the returned set. Nothing was submitted to the judge; solutions are written and tested locally only.
