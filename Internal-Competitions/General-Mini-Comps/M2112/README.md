# M2112 Annoying Advertisements

Source: [HKOI Online Judge — M2112](https://judge.hkoi.org/task/M2112) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

There are N monsters, the i-th with power P_i. You start with power P_0. You may fight the monsters in any order, each at most once. When you fight a monster of power P: if your power is greater than or equal to P, you win and your power increases by P; otherwise you lose and your power decreases by P (but never below 0). Find the maximum power you can achieve.

Input: N P_0, then a line of P_1..P_N. Output the maximum achievable final power.

Constraints: 1 ≤ N ≤ 4×10^5; 1 ≤ P_i ≤ 2×10^9 (the statement gives no range for P_0).

## Sample

Input:
```
3 10
1 2 3
```
Output:
```
16
```
(Fight in the order 1, 2, 3: power goes 10 → 11 → 13 → 16.)

Input:
```
5 3
1 6 3 12 2
```
Output:
```
27
```
(Fight in the order 3, 6, 12, 2, 1: power goes 3 → 6 → 12 → 24 → 26 → 27.)

## Answer

[solution.cpp](solution.cpp) — Losing a fight is never useful: it strictly lowers your power and consumes the monster, and a lower power can never unlock a fight that a higher power could not also win. Winning only adds power. So an optimal play never loses, and the question becomes which monsters can be beaten in some all-win order.

Sort the powers ascending and take every monster that is beatable when reached (cur ≥ P_i, then cur += P_i), stopping at the first unbeatable one. This computes the closure of beatable monsters, which is order-independent: if some valid order beats a set S, induction on that order shows the greedy scan takes every member of S too — when the scan reaches a member of S, its current power is at least what the valid order had at that point, because the scan has already collected a superset of the monsters beaten before it. Hence every beatable set is contained in the closure, the closure itself is attainable, and the answer is P_0 plus the sum of the closure. O(N log N); int64 is needed since the total can reach about 8×10^14.

Testing: both samples match exactly. A brute force over every order of every subset (simulating wins and losses exactly as specified) on 2,500 randomised small cases (N ≤ 10) matches the greedy answer on every case, empirically confirming that deliberate losses never help. Edge cases pass: P_0 = 0, no monster beatable, all monsters beatable, and duplicate powers. A random N = 4×10^5 instance solves in well under a second.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding tests) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
