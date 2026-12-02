# M1943 Food Poisoning

Source: [HKOI Online Judge — M1943](https://judge.hkoi.org/task/M1943) · Function task (C, C++ or Pascal only; the grader supplies `food.h` with `guess()` / `getResponse()`), 1.000 s, 256 MB.

## Problem

There are N dishes; exactly K of them are bad, but K is not told to the program. A customer who eats at least one bad dish gets food poisoning; a customer who eats none does not. The grader calls `initialize(N)` once, then `customerLeaves(hadEaten[])` for each of 1000 customers. In each call the program must first call `guess(bool)` exactly once — its prediction of whether this customer will be poisoned — and then `getResponse()` exactly once, which reveals the truth. The score depends on W, the number of wrong guesses:

- Subtask 1 (30 points; N ≤ 100, K = 1): full score if W ≤ 6; 0 if W > 99.
- Subtask 2 (70 points; N ≤ 500, 1 ≤ K ≤ min(N, 5)): full score if W ≤ 90; partial credit up to W = 500; 0 beyond.

## Sample

Sample-grader input (N K Q, the bad dishes, then one meal string per customer):

```
5 2 6
0 2
10101
01101
00000
11111
10000
00010
```

The strategy sketched on the task page makes 4 correct guesses out of 6. This solution makes 5 out of 6: the only miss is the fifth customer (meal `{0}`), after which dish 0 is proved bad and every later answer is forced.

## Answer

[solution.cpp](solution.cpp) — An online learner that tracks exactly what the responses imply, and votes over the bad-sets still consistent with them.

State: a dish is **good** once it appears in a meal whose customer was not poisoned; a poisoned meal that is not already explained by a known bad dish leaves a **clause** — at least one of its not-yet-good dishes is bad. Clauses only shrink (dishes proved good drop out) and vanish (a dish in them is proved bad). A clause shrunk to one dish proves that dish **bad**, which may satisfy further clauses. Two kinds of meals are then decided with certainty: a meal containing a known bad dish is poisoned, and a meal whose dishes are all good is not.

Every other meal is decided by majority vote over a **pool of candidate bad-sets**, all of one size k — the smallest size for which any consistent set can be found (k climbs a ladder 1…5 as evidence rules smaller sizes out; it never needs to decrease, because the consistent family only shrinks over time). Each candidate contains every known bad dish, no good dish, and hits every clause. After each response the pool is filtered exactly: a candidate that uses a newly proved-good dish, misses a new clause, or lacks a newly proved-bad dish is dropped. The pool is rebuilt from scratch only when it runs empty. Rebuilding samples hitting sets of the clauses with three randomised methods, cheapest first — greedy (add a random dish of a random unhit clause), overshoot-and-prune (greedy with extra dishes, then drop redundant ones), and a WalkSAT-style local search (swap dishes in and out to fix unhit clauses).

Why wrong guesses stay rare: a wrong guess can only happen on an undecided meal, and there the truth is the outcome the *minority* of the pool predicted — so the response eliminates at least half of the current candidates (every majority candidate becomes inconsistent). Between eliminations, clean meals certify whole meals' worth of dishes good at once and poisoned meals keep adding clauses, so the candidate family collapses towards the true bad-set long before the 1000 customers run out; late in a test case almost every meal is decided with certainty.

Testing note: the task page does not state how the customers' meals are generated. The figures below come from a mock grader in the sample-grader format, assuming each dish is eaten independently with probability 1/2. Official sample: 5/6 correct. Subtask 1 shape (N = 100, K = 1, 1000 customers, 20 random seeds): W averaged 2.9, worst 4 — inside the full-marks bound W ≤ 6 on every seed, ~13 ms per case. Subtask 2 shapes (N = 500, 1000 customers, 10 seeds each): K = 1 → W mean 4.5, worst 6; K = 3 → mean 13.1, worst 19; K = 5 → mean 18.6, worst 25 — all far inside the full-marks bound W ≤ 90. Runtime for K = 5 averaged ~0.23 s per case (worst observed 0.68 s) on the build machine; all other shapes took under 0.1 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
