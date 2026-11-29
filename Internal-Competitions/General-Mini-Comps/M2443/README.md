# M2443 Divisible Number

Source: [HKOI Online Judge — M2443](https://judge.hkoi.org/task/M2443) · Time limit: 1.500 s · Memory limit: 512 MB · File I/O: read `divisible.in`, write `divisible.out`

## Problem

An N-digit integer with digits d_1…d_N is a divisible number if: no digit is 9 (0 ≤ d_i ≤ 8); it has no leading zero (there is no 1 ≤ i < N with d_1 = … = d_i = 0, i.e. d_1 ≠ 0 for N ≥ 2); and for every i with d_i ≠ 0, the prefix integer d_1…d_i is divisible by d_i. For example 555204 is a divisible number; 58111 is not (58 is not divisible by 8); 024 is not (leading zero). Given Q cases with lengths N_i and a modulus M, output the count of N_i-digit divisible numbers modulo M for each case.

## Input

First line: Q and M. Then Q lines, each with one N_i.

## Output

Q lines, the counts modulo M.

## Samples

Input:
```
3 123456789
2
4
6
```
Output:
```
43
1499
52419
```
Sample 2 is a downloadable file.

## Constraints

1 ≤ Q ≤ 1000; 10^8 ≤ M ≤ 10^9; 1 ≤ N_i ≤ 10^9. 20 test cases with varying bounds (small N up to 8 in case 1; N up to 10^5 with Q ≤ 1000 in later cases; N up to 10^9 for single queries).

## Answer

[solution.cpp](solution.cpp) — Scanning left to right, only the prefix value matters: digit d may follow a prefix P iff d = 0 or (10P) mod d = 0, and the new prefix is 10P + d. Both the test and the new value depend only on P mod 84 (since 10·84 = 840 is a multiple of every d in 1..8), giving an 84-state automaton. Its transition matrix is exponentiated once per file (M is fixed per file) and applied to the initial vector per query. For N = 1 the count is 9 under the literal reading of the rules (the number 0 has no leading-zero violation and its single digit is 0, which imposes no divisibility condition). Verified on the sample and against direct enumeration for N ≤ 7 and an iterative DP up to N = 2000.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
