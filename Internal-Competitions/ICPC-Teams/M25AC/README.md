# M25AC Lantern Riddle

Source: [HKOI Online Judge — M25AC](https://judge.hkoi.org/task/M25AC) · Standard I/O · Time limit 4.000 s · Memory limit 1024 MB · ICPC Mode (Teams).

## Problem

Given N distinct lowercase strings S_1…S_N (3 ≤ N ≤ 2×10⁵, Σ|S_i| ≤ 10⁶), count the triples (i, j, k), i < j < k, whose strings satisfy the "string triangle inequality": for every permutation (X′, Y′, Z′) of (X, Y, Z), X′ + Y′ > Z′, where + is concatenation and > is lexicographic comparison (all six inequalities must hold).

Samples: strings `aa, aaa, aaaa, aaaaa, aaaaaa` → 7 (for single-character strings the condition is exactly the integer triangle inequality on lengths 2–6); `a, b, c` → 0 ("ab" < "c").

## Answer

[solution.cpp](solution.cpp). Characterisation (proved by case analysis; verified exhaustively for all strings over {a,b} of length ≤ 6 and {a,b,c} of length ≤ 4, and on random sets against the six-condition brute force):

- For X < Y < Z lexicographically, the six conditions reduce to X+Y>Z, Y+X>Z, X+Z>Y — the other three are automatic since a concatenation starting with a larger string beats a smaller right-hand side.
- A triple is valid **iff it is a proper prefix chain** X ⊊ Y ⊊ Z. (X+Z>Y forces X to be a prefix of Y; X+Y>Z then forces X to be a prefix of Z; a symmetric argument on the stripped strings forces Y to be a prefix of Z.)
- Write a = X, b = Y[|X|:], c = Z[|Y|:], and let p = Y[:|b|]. Then: p < b → invalid; p > b → valid iff c < a; p = b → valid iff c < min(a, e) where e = Y[|b|:|Y|] is the length-|a| suffix of Y. (The pair condition p ≥ b is exactly X+Z>Y for the pair (X, Y) and does not involve c; the two cases for c come from X+Y>Z and Y+X>Z.)

Counting: build a trie of all strings (≤ 10⁶ nodes). For each string Y as the middle of the chain and each string X that is a proper prefix of Y, the test p ≷ b is O(1) via the Z-array of Y (both comparisons are against Y's prefix), and the number of extensions Z with c below the threshold is counted by walking the trie from Y along the threshold string, adding whole marked-subtree counts for branches to smaller characters (per-node prefix sums). Total work is bounded by Σ_Y (#marked ancestors of Y) × O(|X|) plus Σ|Y| for the Z-arrays.

Validated: both samples, 300 random small string sets against the six-condition brute force, the all-'a' chain of lengths 1–60 (answer = number of integer length-triangles), and hand-built prefix-chain sets.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
