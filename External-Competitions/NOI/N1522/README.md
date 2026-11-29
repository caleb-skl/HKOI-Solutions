# N1522 - 品酒大會 (Wine Tasting)

Source: HKOI Judge — NOI 2015 (External Competitions / NOI). Time limit 1.000 s; memory limit 512 MB.

## Problem

Cups 1…n in a row carry labels forming a string S and deliciousness values a_i (possibly negative). Cups p, q are r-similar iff the length-r substrings starting at p and at q are equal, i.e. their suffixes have longest common prefix at least r; every pair is 0-similar. For each r = 0…n−1 output the number of r-similar pairs and the maximum product a_p · a_q over them (`0 0` if there are none). n up to 300,000.

## Samples

`ponoiiipoi` with values 2 1 4 7 4 8 3 6 4 7 → `45 56`, `10 56`, `3 32`, then `0 0`. A second sample (`abaabaabaaba`, alternating-sign values) gives twelve lines beginning `66 120`, `34 120`, `15 55` and ending with negative maxima −4 for r = 7, 8, 9.

## Answer

See `solution.py`: suffix array (doubling) plus Kasai LCP; sweep the LCP threshold downward with a DSU over suffix-array neighbours, maintaining per component the pair count and the best product of two values (from the two largest and two smallest). Correctness verified on both samples and against brute force on random small strings; note the global best product is refreshed by a component scan per distinct LCP band, so this is a correct reference implementation rather than the fastest form.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
