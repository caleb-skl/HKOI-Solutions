# NP1702 圖書管理員 (Librarian)

Source: CSP-JS-and-NOIP group, NP1702. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1702 — file I/O: `librarian.in` / `librarian.out`. Limits: 1 s, 256 MB.

## Problem

The library has $n$ books, each with a positive-integer code. Each of $q$ readers has a positive-integer demand code; a book is needed by a reader iff the book's code ends (in decimal) with the demand code. For each reader — given as (length, demand code) — output the smallest needed book code, or $-1$ if there is none. Bounds in the subtask table: $n, q \le 1000$, codes $\le 10^7$.

Sample: books 2123, 1123, 23, 24, 24; readers (2, 23), (3, 123), (3, 124), (2, 12), (2, 12) → 23, 1123, −1, −1, −1.

## Answer

For every book $b$ and every length $\ell$, record the minimum $b$ with $b \bmod 10^\ell$ equal to each suffix value; each query is then one map lookup on $(\ell, \text{demand})$. A book shorter than $\ell$ digits can never false-match, because its key $(\ell, b)$ would require the demand — which has exactly $\ell$ digits — to equal $b < 10^{\ell-1}$.

Verification: the sample reproduces exactly.
