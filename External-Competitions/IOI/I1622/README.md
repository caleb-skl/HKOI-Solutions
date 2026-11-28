# I1622 — Unscrambling a Messy Bug

Source: https://judge.hkoi.org/task/I1622 · Time limit: 2.000 s · Memory limit: 512 MB

## Problem

A data structure stores a set of non-negative n-bit integers, where n is a power of two. You add elements one at a time with `add_element(x)` (adding an element that is already present does nothing). After adding the last element you call `compile_set()` exactly once. Finally you may call `check_element(x)` to test whether x is present in the set. A bug in compile_set() reorders the binary digits of every element in the same way: there is a fixed permutation p of 0 … n−1 such that an element with digits a_0 … a_{n−1} (a_0 most significant) is replaced by a_{p_0}, a_{p_1}, …, a_{p_{n−1}}. Find p. You may call add_element at most w times and check_element at most r times.

## Implementation

Implement `void restore_permutation(int n, int w, int r, int result[])`: store p_i into result[i] for each i. (The page notes that this signature differs from the official one.) The grader functions are `void add_element(char x[])` (x is an array of '0'/'1' characters, most significant bit first; x[n] and beyond are ignored), `void compile_set()` (exactly once; no add_element after it, no check_element before it), and `bool check_element(char x[])`. Violating any restriction is graded Wrong Answer.

## Samples

Suppose the grader calls `restore_permutation(4, 16, 16)`. One possible interaction: add_element("0001"), add_element("0011"), add_element("0100"), compile_set(), then check_element returns true exactly for "0010", "0100" and "1010" among the queried strings. The only consistent permutation is p = [2, 1, 3, 0], which should be stored into result.

## Constraints

Subtasks: (1) 20 pts, n = 8, w = 256, r = 256, and p_i ≠ i for at most 2 indices i; (2) 18 pts, n = 32, w = 320, r = 1024; (3) 11 pts, n = 32, w = 1024, r = 320; (4) 21 pts, n = 128, w = 1792, r = 1792; (5) 30 pts, n = 128, w = 896, r = 896.

## Notes

The archived program works with dyadic intervals of bit positions. For every dyadic interval P and every position i in the left half of P it adds the element char(P) − e_i (the characteristic vector of P with bit i cleared) — at most (n log2 n)/2 writes. After the single compile_set() it splits top-down: if S is the set of output positions j whose p_j lie in an interval P, then for each j in S the vector char(S) − e_j is the transform of char(P) − e_{p_j}, which was added exactly when p_j lies in the left half of P; one check_element call per position per level (n log2 n reads) recovers every p_j. For n = 128 this is 448 writes and 896 reads, inside every subtask's budget; the scheme was verified against a simulated grader on random permutations for all subtask shapes. The page's footer: "Copyright IOI 2016 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder. It defines `restore_permutation(n, w, r, add_element, compile_set, check_element)` with the grader functions passed in as callables and returns the list p.

---
Copyright IOI 2016 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
