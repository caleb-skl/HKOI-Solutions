# PL19K — Kth number in Byteland

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19K). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given k (1 ≤ k ≤ 10⁹), output the k-th smallest non-negative integer that has an odd number of digits and is a palindrome (the 1st is 0, the 24th is 232).

## Answer

`solution.cpp` (C++17). Odd lengths contribute 10 (length 1), then 9·10^j palindromes of length 2j + 1 for j ≥ 1. Subtract whole length blocks until k falls inside one; a palindrome of length 2j + 1 is determined by its first j + 1 digits P = 10^j + (index within the block), and equals P followed by the reverse of P's first j digits. For k = 10⁹ this gives the 17-digit palindrome 99999999999999999.

## Verification

Both samples reproduce (1 → 0, 24 → 232). Brute-force enumeration of odd-length palindromes by scanning integers confirms the answers for k up to 1200, including the block boundaries at k = 100, 1000, 1100.
