# T153 Congressman Lee Sin

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T153). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A tree of N cities (N ≤ 10^5) has roads with lengths l_i ≤ 10^9. Destroy a set of roads of minimum total length so that every remaining connected component contains at most C cities (1 ≤ C ≤ N). Output the minimum destroyed total.

Note on sources: the first research pass transcribed two samples that turned out to be fabricated wholesale (they differ from the live page in essentially every digit, and were mutually inconsistent with the statement). A screenshot-verified re-read established the real samples: N=6, C=3 with edges 1-2 (1), 2-3 (1), 2-4 (5), 4-5 (1), 4-6 (1) → 3, and a 9-city path with C=4 and lengths 1, 9, 6, 2, 3, 4, 7, 8 → 4. The solution below reproduces both.

## Answer

Equivalently, keep a set of roads of maximum total length whose components all have size at most C. (This is not a matroid problem: a heaviest-first greedy fails, e.g. a path of 5 with C = 3 and lengths 5, 6, 6, 5, where greedy keeps 12 but the optimum keeps 16.) Root the tree and compute dp[v][s] = the maximum kept length inside v's subtree when the component containing v has size s. Merging a child u with edge length l offers two choices: cut the edge (u's component closes at its best size) or keep it (the component sizes add and the gain includes l). The answer is the total length of all roads minus the best dp[root][s]. The running time is O(N·C) in the worst case with O(C) memory per active subtree frontier.

Validation: both samples reproduce (3 and 4), the greedy counter-example gives the optimal destroyed total 6, and the DP matches brute-force subset enumeration on 400 randomised small trees. Nothing was submitted to the judge; solutions are written and tested locally only.
