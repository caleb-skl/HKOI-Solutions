# M2114 Harmonious Music

Source: [HKOI Online Judge — M2114](https://judge.hkoi.org/task/M2114) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

Alex has N notes, the i-th with pitch A_i. A set of notes is *harmonious* if the pitches are all distinct and form a continuous interval (e.g. [5, 4, 6] is harmonious; [3, 1, 2, 5] is not). In one operation Alex chooses an index i and increases A_i by 1, at cost 1. Find the minimum total cost to make all the notes harmonious — i.e. to turn the multiset of values into exactly {L, L+1, …, L+N−1} for some integer L, using increments only.

Input: N on the first line; A_1..A_N on the second line. Output the minimum cost.

Constraints: 1 ≤ N ≤ 2×10^5; 1 ≤ A_i ≤ 10^9.

## Samples

Input:
```
3
4 3 6
```
Output:
```
2
```
(Increment A_1 and A_2: [5, 4, 6], the interval {4, 5, 6}.)

Input:
```
2
4 4
```
Output:
```
1
```
(Increment one of the 4s: {4, 5}.)

## Note on versions

The judge page rotates between two different problems under this task ID. This solution implements the **"Alex"** version above, which was the live version when the statement was last researched (2026-11-29) and is fully self-consistent. A **"Masha"** version was also observed (play notes where a note becomes playable once within distance D of an already-played note, at most k plays per day; maximise the number played), but as served it never specifies where D comes from in the input and its sample explanations are off by one from its sample outputs, so it is deliberately not implemented here.

## Answer

[solution.cpp](solution.cpp) — Sort A ascending. For a fixed target interval start L, the cheapest assignment matches the sorted A to the sorted targets L, L+1, …, L+N−1 in order: if two elements were matched to targets out of order, swapping their targets never increases the total increment and never breaks feasibility (a target only grows), so an order-preserving optimum exists. Feasibility of that matching is A_(i) ≤ L + i for every i (0-based), i.e. L ≥ L0 := max_i (A_(i) − i). For any feasible L the cost is forced:

Σ_i (L + i − A_(i)) = N·L + N(N−1)/2 − ΣA,

which is strictly increasing in L, so the optimum is the smallest feasible start, L = L0. O(N log N), int64 arithmetic.

Testing: both samples match exactly; 3000 randomised small cases (N ≤ 8, values ≤ 6, duplicates included) match a brute force that enumerates every candidate L and solves the assignment problem exactly by subset DP; edge cases N = 1 (cost 0), already harmonious (cost 0), all equal (cost N(N−1)/2) and wide gaps all pass; a random N = 2×10^5 instance solves in a few milliseconds.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
