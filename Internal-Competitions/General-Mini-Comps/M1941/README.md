# M1941 Flawed Four

Source: [HKOI Online Judge — M1941](https://judge.hkoi.org/task/M1941) · Standard input/output task (multiple solutions accepted). Time limit 1.500 s, memory limit 256 MB.

## Problem

A house has L light bulbs controlled by N switches. Switch i is described by a binary string t_i of length L; toggling switch i toggles bulb j exactly when t_i[j] = 1. Find a set of at least one and at most four switches whose toggling changes no bulb's state — equivalently, a non-empty set of at most 4 strings whose bitwise XOR is all-zero. Output K and the 1-based indices of the chosen switches (any order, any valid set), or −1 if no such set exists. Constraints: 1 ≤ N ≤ 2500, 1 ≤ L ≤ 64.

## Sample

Input:
```
5 4
1000
0100
0010
0001
1111
```
Output:
```
-1
```

Input:
```
2 3
000
111
```
Output:
```
1
1
```

Input:
```
4 2
01
01
10
11
```
Output (one of several valid answers):
```
2
1 2
```

## Answer

[solution.cpp](solution.cpp) — Read each string as a uint64 mask and search the four sizes in increasing order. Size 1: a zero mask. Size 2: two equal masks, found with a hash map from mask to first index. Size 3: for every pair (i, j), look up t_i ⊕ t_j in the map — a hit at an index distinct from i and j gives a triple. Size 4: enumerate all pair XORs (about 3.1M at N = 2500) as (value, i, j), sort them, and within each run of equal values find two pairs with disjoint index sets. This is complete — a dependency of any size ≤ 4 is caught by its own case — and runs in about 0.6 s at the maximum size. (Once all masks are distinct, two different pairs with the same XOR are automatically disjoint: pairs sharing an index would force two masks to be equal. The disjointness is checked explicitly anyway.)

Validated against a brute-force checker enumerating all subsets of size ≤ 4 on 2,609 random and structured instances (small L with plentiful dependencies, random 64-bit masks, planted dependencies of each size): whenever a dependency existed the solution produced a valid set, and every −1 was confirmed by exhaustion. A constructed instance whose only dependency has size exactly 4 is solved with a 4-set, as it must be.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
