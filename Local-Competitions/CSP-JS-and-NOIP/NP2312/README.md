# NP2312 — 消消樂 (game)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2312). Time limit 1.000 s, memory 512 MB. File I/O: read from game.in, write to game.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Given a string of length n ≤ 2·10⁶ over lowercase letters, count its non-empty contiguous substrings that can be reduced to the empty string by repeatedly deleting two adjacent equal characters (the remainder joins up).

Sample: accabccb → 5 (the substrings cc, acca, cc, bccb, accabccb).

## Answer

`solution.cpp` (C++17). Pair deletion is confluent — it is word reduction in the free product of Z/2 groups, where every letter is its own inverse — so each string has a unique reduced form, computed by a stack. The substring s[l+1..r] reduces to empty iff the reduced forms of the prefixes of length l and r are equal: the substring's group value is g_l⁻¹ · g_r (where g_i is the reduced form of the first i characters), and g_l⁻¹ g_r = ε holds iff g_l = g_r. Each prefix's reduced form is a persistent stack (each position stores its parent pointer, depth, and a double polynomial hash); equal (hash, depth) prefix pairs are counted with sort + run lengths, giving Σ C(cnt, 2) in O(n log n).

## Verification

Sample reproduces (5). 200 random short strings over a 3-letter alphabet against brute-force reduction of every substring: 0 mismatches.
