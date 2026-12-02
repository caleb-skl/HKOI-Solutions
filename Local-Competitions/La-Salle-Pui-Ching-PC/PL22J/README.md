# PL22J — Just Another FFT Problem

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22J). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given strings `S` and `T` of lowercase letters, indexed from 1, define the array `A` of length `|S| + |T| − 1` by

`A_i = Σ_k [S_k = T_{i−k+1}]`,

the number of matching characters in the `i`-th alignment of the two strings (`[·]` is the Iverson bracket). Given an integer `M`, output the compressed value

`ans = (Σ_i A_i · M^{i−1}) mod 998244353`.

Constraints: `1 ≤ |S|, |T| ≤ 5×10⁵`, `1 ≤ M ≤ 10⁶`.

### Samples

Input:

```
puila
tiu
3
```

Output: `54`. (The only matches are `S_2 = T_3` and `S_3 = T_2`, so `A_4 = 2` and `ans = 2 × 3³ = 54`.)

Input:

```
fft
justforfun
10
```

Output: `110210000`.

## Answer

`solution.cpp` (C++17). Despite the title, no FFT is needed: `A_i` counts the pairs `(k, j)` with `S_k = T_j` and `k + j − 1 = i`, so

`ans = Σ_{matching pairs (k, j)} M^{k+j−2} = Σ_c ( Σ_{k : S_k = c} M^{k−1} ) · ( Σ_{j : T_j = c} M^{j−1} )`,

a product of per-letter power sums, evaluated directly in `O(|S| + |T|)` modulo 998244353.

## Verification

Both samples reproduce (54; 110210000). Checked against a direct `O(|S| · |T|)` computation of the array `A` on 300 random string pairs — 0 mismatches.
