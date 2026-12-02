# M2121 Add to Cart

Source: [HKOI Online Judge — M2121](https://judge.hkoi.org/task/M2121) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

A ticket machine has two buttons. Button 1 adds 1 ticket to the shopping cart; Button 2 adds X tickets, where X is a positive integer chosen once in advance. Customers arrive one by one. Customer i presses the buttons (in any order, any number of times) until the cart contains exactly A_i tickets, then buys them and the cart resets to empty. Each customer minimises their own number of presses. (The statement notes customers may press the buttons even if the count would exceed A_i; since presses only add tickets, overshooting can never be part of an optimal exact hit.)

Choose X to minimise the total number of presses over all customers, and output the smallest such X.

Input: N, then A_1..A_N. Constraints: 1 ≤ N ≤ 10^5; 1 ≤ A_i ≤ 10^9.

## Sample

Input:
```
4
1 2 10 11
```
Output:
```
10
```
(With X = 10 the press counts are 1, 2, 1, 2 — total 6, the minimum.)

## Answer

[solution.cpp](solution.cpp) — For a fixed X, customer i optimally presses Button 2 exactly ⌊A_i/X⌋ times and Button 1 for the rest, giving presses_i = ⌊A_i/X⌋ + (A_i mod X) = A_i − ⌊A_i/X⌋·(X−1). With S(X) = Σ⌊A_i/X⌋,

total(X) = ΣA_i − (X−1)·S(X),

so the task is to maximise G(X) = (X−1)·S(X), breaking ties towards the smallest X. The program picks between two exact methods:

- **Grouping walk** (used when the distinct A values are few or small): S is a step function, G increases on each constant-S interval, so only interval right ends R = min_i ⌊A_i / ⌊A_i/X⌋⌋ can be optimal. Costs O(#distinct S values × #distinct A).
- **Drop sweep** (the general case): D(X) = S(X) − S(X+1) is nonzero only at the right ends of the O(√v) intervals on which ⌊v/X⌋ is constant, for each distinct value v. All drops over [1, max A] are generated value by value into X-blocks of 2^22 (bounded memory) while a sweep maintains S(X) and evaluates G at every X. Total work Θ(Σ√A_i) over distinct values, independent of how the breakpoints are distributed.

The second method exists because the walk degenerates on spread-out data: measured on random A_i, its step size is exactly 1 for all X up to 10^6 (at almost every X some customer's remainder satisfies A_i mod X < ⌊A_i/X⌋, forcing a unit step), i.e. ~10^7 steps of O(N) each — hours. The sweep is slower per unit of work but has no such blow-up.

Testing: the sample matches; 3,000 random small cases agree with exhaustive enumeration of X; the two methods agree on 17 medium cases (random at several scales, plus directed cases with values straddling the 2^22 block boundary, duplicates, and single-element inputs). Measured performance at N = 10^5 on the (throttled) build machine: random A_i ≤ 10^9 → answer 31390 in ~88 s (drop sweep); A_i = i·10^4 → 30000 in ~106 s; all A_i equal → 0.01 s (walk); A_i ≤ 1000 → 0.06 s. Honest caveat: on adversarial full-size data the drop sweep's Θ(Σ√A_i) event generation is the bottleneck and exceeds the judge's 1 s limit; clustered or small-range data is fast. No sub-Θ(Σ√A_i) exact method was found — the breakpoint structure of S genuinely has that many events in the worst case.

## Note on versions

This page served three different problems across sessions. Two earlier versions shared a wrap-around cart story that does not appear on the live page: one gave X and asked for the minimum total presses (A_i, X ≤ 10^18); another asked to choose X and output both the minimum total presses and an achieving X (N ≤ 10^6, A_i ≤ 10^6). The version above was re-read word-for-word in a fresh session (three identical loads) and is the one implemented.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
