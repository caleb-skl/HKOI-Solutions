# M2314 Ambiguous K-Centesimal System

Source: [HKOI Online Judge — M2314](https://judge.hkoi.org/task/M2314) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In the base-K system (10 ≤ K ≤ 100), each digit (0..K−1) is written in decimal without leading zeros, so a digit occupies 1 or 2 characters and a written string can be segmented into digits in multiple ways: a 2-character chunk is a valid digit iff it has no leading zero and its value is < K, while a 1-character chunk is always valid. Given K and two strings X and Y (no leading zeros, not identical), output:

- `>` if X > Y under every valid segmentation of both,
- `<` if X < Y under every valid segmentation of both,
- `?` otherwise.

## Input

K on the first line, then the string X, then the string Y.

## Output

One of `>`, `<`, `?`.

## Samples

```
K = 11, X = 81056, Y = 80823  →  ?
K = 11, X = 108,   Y = 1106   →  <
K = 28, X = 222,   Y = 29     →  >
```

## Constraints

10 ≤ K ≤ 100; 1 ≤ |X|, |Y| ≤ 10⁶.

## Note on versions

The judge page rotates between two different problems under this task ID. This solution implements the **comparison** version above, which was the live version when the statement was researched (2026-11-29). A **counting** version (output a count modulo 1e9+7; samples K=11, X=1, Y=10 → 1; K=100, X=100, Y=0 → 0; K=11, X=0, Y=1 → 1) was also observed, but its exact output condition could not be re-verified, so it is deliberately not implemented here.

## Answer

[solution.cpp](solution.cpp) — A value with more digits is strictly larger (the leading digit is ≥ 1 and all digits are < K), and among equal digit counts the order is lexicographic on the digit sequence. So the maximum value of a string is its all-single-character segmentation (the only one with the most digits), and the minimum value uses the fewest digits — the maximum number of valid 2-chunks, found by a suffix DP — tie-broken by the lexicographically smallest digit sequence, built greedily by taking a single chunk whenever the suffix can still achieve the maximum chunk count (a 2-chunk digit is ≥ 10, a single digit ≤ 9). Then `>` iff min(X) > max(Y) and `<` iff max(X) < min(Y), comparing digit sequences by (length, lexicographic). Linear time and memory. Verified on all three samples and against a brute-force enumeration of all segmentations with big-integer values on 3002 random and edge cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
