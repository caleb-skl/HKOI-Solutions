# M1952 Rap in HKOI

Source: [HKOI Online Judge — M1952](https://judge.hkoi.org/task/M1952) · Standard I/O with file I/O (`rap.in` / `rap.out`). The judge serves **two versions** of this statement on different loads; both are documented here. They share the same sample and the same core problem.

## Problem

A dynamic set of participants, each with a style (r, b) (unique per participant) and a flow / famous index f. The difference between two styles is the Manhattan distance |r₁ − r₂| + |b₁ − b₂|. Process Q ≤ 10^5 events:

- `1 r b f` — a participant with style (r, b) and flow f joins (the style is guaranteed absent);
- `2 r b f` (version 1) / `2 r b` (version 2) — the participant with style (r, b) leaves;
- `3 r b d` — output the sum of flows of all participants within difference d of (r, b);
- `4 r b` — output the largest difference between (r, b) and any participant.

Version differences: version 1 (1.000 s, 256 MB) gives the leaving participant's f in type 2 and allows −10^9 ≤ r, b ≤ 10^9; version 2 (2.000 s, 512 MB, seen on the last load) omits f in type 2 (the program must remember it), bounds r, b to ±5×10^8 and states 0 ≤ d ≤ 10^9. This solution parses **both** type-2 formats and implements version 2's semantics, which coincide with version 1's wherever they overlap.

## Sample

Input:

```
8
1 1 1 1
1 2 2 2
1 3 3 3
3 0 0 1
3 0 0 2
3 0 0 4
4 0 0
4 10 10
```

Output:

```
0
1
3
6
18
```

## Answer

[solution.cpp](solution.cpp) — Rotate coordinates: with u = r + b and v = r − b, |Δr| + |Δb| = max(|Δu|, |Δv|). A type-3 query therefore asks for the weighted sum over an axis-aligned **square** in (u, v) space. All events are known offline (file input), so type 3 is answered by CDQ divide and conquer over time: insertions contribute +f, deletions −f, and each square sum splits into four prefix sums F(U, V) evaluated with a Fenwick tree over compressed v — O(log² Q) per event. Type 4 needs only the extremes of u and v in the live set, since the farthest point attains max(|Δu|, |Δv|) at one of them; two Fenwick count trees over the compressed coordinates of all inserted points give the live min/max in O(log Q). Verified on the sample, against a naive simulation on random event sequences (including re-entries and both type-2 formats), and at Q = 10^5 in about a second.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
