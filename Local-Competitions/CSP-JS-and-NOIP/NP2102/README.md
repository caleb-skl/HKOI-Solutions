# NP2102 — 插入排序 (sort)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2102). Time limit 1.000 s, memory 512 MB. File I/O: read from sort.in, write to sort.out. (The problem statement is © China Computer Federation.)

## Problem

An array a[1..n] (n ≤ 8000) supports Q ≤ 2·10⁵ operations, at most 5000 of them updates. Operation "1 x v" sets a[x] = v permanently. Operation "2 x" asks for the 1-based position that the element originally at index x would occupy after sorting a with the insertion sort given in the statement.

## Answer

`solution.cpp` (C++17). The pseudocode swaps only on strict <, so the sort is stable and the answer is 1 + #{i : a_i < a_x} + #{i < x : a_i = a_x}. All values (initial and from updates) are read offline and compressed. A Fenwick tree over value frequencies gives the "less than" count in O(log); for each distinct value, a sorted vector of the positions holding it gives the "equal and before" count by binary search. An update moves one position between two value classes and adjusts the Fenwick tree.

Statement quirks (noted during research, both harmless here): the Pascal pseudocode swaps a[i] instead of a[j−1] — the C/C++ version and the sample confirm the stable-sort semantics used above; and the text calls the values non-negative while the constraints say ≥ 1 — value compression makes the distinction moot.

## Verification

The sample reproduces (1, 1, 2). 60 random operation sequences (n ≤ 12, values with many duplicates) against a per-query simulation of the actual stable sort: 0 mismatches.
