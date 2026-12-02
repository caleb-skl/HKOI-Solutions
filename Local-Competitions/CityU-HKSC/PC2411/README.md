# PC2411 Counting Palindromes

Source: CityU-HKSC group, PC2411. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2411 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Count the palindromic integers in $[L, R]$ (inclusive), where $1 \le L \le R \le 10^9$.

Samples: $21\ 35 \to 2$ (22, 33); $1\ 314 \to 40$.

## Answer

Compute $F(x)$, the number of palindromes $\le x$, and answer $F(R) - F(L-1)$. A palindrome is determined by its first $\lceil d/2 \rceil$ digits (its prefix, which cannot start with 0), so each length $d$ contributes $9 \cdot 10^{\lceil d/2 \rceil - 1}$ palindromes. For $x$'s own length, every prefix smaller than $x$'s contributes one, and $x$'s own prefix contributes one more iff its mirrored palindrome does not exceed $x$.

Verification: both samples reproduce; 40 random small ranges match direct reversal checks.
