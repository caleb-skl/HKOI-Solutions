# M1752 Money for Nothing

Source: [HKOI Online Judge — M1752](https://judge.hkoi.org/task/M1752) · Standard I/O, 1.0 s, 256 MB. (From ACM-ICPC World Finals 2017, used under fair use per the page footer.)

## Problem

A middleman signs one contract with a producer company and one with a consumer company. Producer i sells widgets at price p_i, first available on day d_i; consumer j buys at price q_j until day e_j (exclusive). The profit of a pair is (q_j − p_i) × (e_j − d_i) — one widget per day from day d_i to day e_j − 1. Maximise the profit, or output 0 if no pair is profitable. Constraints: m, n ≤ 5×10^5; all values ≤ 10^9.

## Samples

```
producers (1,3) (2,1); consumers (3,5) (7,2) -> 5     [(7−2)×(2−1)]
producer (10,10); consumers (9,11) (11,9) -> 0
```

## Answer

[solution.cpp](solution.cpp) — Only pairs with d_i < e_j and p_i < q_j can be profitable. Both sides are Pareto-pruned to monotone chains (producers: d increasing, p strictly decreasing; consumers: e increasing, q strictly increasing). Along the producer chain the profit is *not* bitonic — e.g. margins 1, 50, 51, 52, 200 against durations 200, 199, 100, 99, 1 give profits 200, 9950, 5100, 5148, 200, with two local maxima — so two-pointer and monotone-argmax divide-and-conquer methods are invalid. Instead each consumer's maximum is found by exact branch-and-bound over producer-chain segments: for a segment [l, r] every profit in it is at most (q − p_r)(e − d_l), using the segment's smallest p and smallest d; segments are refined best-first until the bound cannot beat the incumbent, with binary searches restricting to producers with d_i < e_j and p_i < q_j. Verified against both samples, 460 random and staircase cases against brute force, and full-size stress tests (5×10^5 × 5×10^5 worst-case staircases and random data, each under a second).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
