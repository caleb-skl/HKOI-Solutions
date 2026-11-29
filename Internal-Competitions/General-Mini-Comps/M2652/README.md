# M2652 Subgrid Message

Source: [HKOI Online Judge — M2652](https://judge.hkoi.org/task/M2652) · Time limit: 1.000 s · Memory limit: 1024 MB · C++20 only

## Problem

David picks two secret numbers X, Y with 0 ≤ X, Y < N. The solution designs the whole trick in advance through four procedures (all in one program; the grader declares them and calls construct once, then alice/bob per secret, then charlie):

- `vector<vector<bool>> construct(int N)` — return a square boolean grid G of side K ≤ 512 of your own design (K is yours to choose).
- `vector<bool> alice(int X)` — return a boolean array of length K selecting a subset of rows, based solely on X.
- `vector<bool> bob(int Y)` — return a boolean array of length K selecting a subset of columns, based solely on Y.
- `int charlie(int Z)` — Z is the number of black cells at the intersections of Alice's rows and Bob's columns, for some secret pair (X, Y). Return exactly X ⊕ Y. This must hold for every secret pair: in particular, any two pairs producing the same Z must have the same XOR.

Scoring: zero if charlie is ever wrong. Otherwise, with K the grid side: subtask 1 (N = 64, 20 pts) scores 20 for any K ≤ 512; subtask 2 (N = 256, 80 pts) scores 80 if K ≤ 51, else 80 × 51 / K for K ≤ 512.

## Sample grader

Input: one line `N X Y`. Output: `Accepted: K` (K = the constructed grid's side) or `Wrong Answer: Reason`. The task's template zip (subgrid.cpp + sample_grader.cpp) fixes the exact C++ signatures above.

## Samples

Input:
```
256 5 3
```
Output:
```
Accepted: 51
```

(The 51 is the task's own sample solution's grid size — the full-score threshold for subtask 2.)

## Answer

[solution.cpp](solution.cpp) — Make the count itself encode the XOR: with L the number of bits of N−1, the construction arranges Z = (2^L − 1) − (X ⊕ Y) = Σ_p 2^p · [bit p of X⊕Y is 0]. The bracket is the XNOR of the p-th bits of X and Y, (1−bx)(1−by) + bx·by, so bit p gets two row blocks and two column blocks (one per bit value): Alice picks a_p rows of block (p, τ) iff bit p of X is τ, Bob picks b_p columns of block (p, τ) iff bit p of Y is τ, and the grid is black exactly on the diagonal squares (p, τ)×(p, τ). Bit p then contributes a_p·b_p·[bit p of X⊕Y is 0], and the splits satisfy a_p·b_p = 2^p, chosen to balance the total row and column counts. charlie returns (2^L − 1) − Z. This gives K = 36 for N = 64 (full marks in subtask 1) and K = 76 for N = 256 (80 × 51/76 ≈ 53.7 of the 80 in subtask 2 — the sample's K = 51 shows a cleverer design exists). Verified exhaustively: for N = 64, 100 and 256 every pair (X, Y) yields charlie(Z) = X ⊕ Y, and the task's real sample grader, compiled with this solution, accepts the sample input with K = 76.

Note: an early automated reading of this page reported a single function `int charlie(int X, int Y)` and a fixed hidden grid — both wrong. The four-procedure interface above is from the page's implementation details and the task's own template files.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
