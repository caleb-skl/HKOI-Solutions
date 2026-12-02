# M26CH Harmonious String

Source: [HKOI Online Judge — M26CH](https://judge.hkoi.org/task/M26CH) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A binary string is harmonious if it can be reduced to the empty string by repeatedly deleting an adjacent equal pair. Given an even-length binary string S (t up to 10⁵ cases, total length ≤ 3×10⁵), you may flip one substring S[L..R] (0↔1) at most once. Output "0 0" if S is already harmonious, otherwise the lexicographically smallest (L, R) whose flip makes S harmonious; a valid choice always exists. (The statement writes the bound as N without defining it; it can only mean |S|.)

Sample (6 cases: 00, 10, 1001, 1011010111, 11111111111101, 11001100100100001000111101) → `0 0 / 1 1 / 0 0 / 1 7 / 1 13 / 0 0`.

## Answer

[solution.cpp](solution.cpp). Read each bit c as the reflection x ↦ −x + c of the infinite dihedral group; the left-to-right state t ← sᵢ − t then gives the product's translation part, and an even-length string is harmonious iff its final t is 0. For a segment W let C(W) be its final t from 0: complementing W gives C ↦ −C(W) for even |W| and C ↦ 1 − C(W) for odd |W|, while C of a segment [L, R] equals t_R − t_{L−1} (even length) or t_R + t_{L−1} (odd length) in terms of the original prefix states. Substituting into "flipped total = 0" separates the condition into a part depending only on R and a part depending only on L−1: with key_R = 2·t_R − T·(−1)^R (T = original final t), a flip [L, R] works iff key_R = 2·t_{L−1} when R ≡ L−1 (mod 2), and key_R = 1 − 2·t_{L−1} otherwise. Bucketing all R by (parity, key_R) and scanning L upward, taking the smallest feasible R, gives the lexicographically smallest pair in O(n log n). Verified against brute force (stack reduction + trying every flip) on **every** binary string up to length 10 and on 200 random strings up to length 20 — all match.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
