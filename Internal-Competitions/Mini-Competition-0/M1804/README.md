# M1804 Programmer's Dream

Source: [HKOI Online Judge — M1804](https://judge.hkoi.org/task/M1804) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Gambler's ruin: from position X (0 < X < N ≤ 10), each step moves left with probability p/q and right otherwise; output the probability of reaching 0 before N as a reduced fraction A B. Up to 200 queries, p ≤ q ≤ 50.

Samples include 1/2, 1/3, 0, 1, 4/5, and 336/341, 33232930569601/33925283289801, 1/1662338881200250.

## Answer

[solution.cpp](solution.cpp). The recurrence P_x = aP_{x−1} + bP_{x+1} has characteristic roots 1 and s = a/b = p/(q−p), giving P_X = (s^X − s^N)/(1 − s^N) (limit (N−X)/N when s = 1). With s = u/v in lowest terms this is |u^X v^{N−X} − u^N| / |v^N − u^N|, reduced — all powers ≤ 50¹⁰ fit in int64. Verified against an exact rational linear-system solve on random queries.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
