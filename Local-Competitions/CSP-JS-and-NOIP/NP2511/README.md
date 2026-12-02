# NP2511 — 社團招新 (club)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2511). CSP-S 2025. Time limit 1.000 s, memory 512 MB. File I/O: read from club.in, write to club.out. (The problem statement is © China Computer Federation.)

**Variant note.** The judge page rotated between two versions during research on 1 Dec 2026. Loads 1–3 showed a **Variant A** (m departments with per-department capacities c_j, n ≤ 1000, m ≤ 10) that is internally inconsistent — its constraints cap n at 1000 while its subtask table reaches 10^5, its sample input does not parse under its own format (40 tokens where 43 are needed), and its printed case-2 explanation assigns two members to a department with capacity c_1 = 1. From load 4 onward (many loads, stable) the page showed **Variant B** below, whose samples all check out; this archive implements Variant B.

## Problem (Variant B)

Exactly 3 departments; n new members (n even, 2 ≤ n ≤ 10^5); member i has satisfaction a_{i,j} ≤ 2×10^4 for department j. Assign every member to one department, each department taking at most n/2 members, maximising total satisfaction. Up to t = 5 test cases.

## Answer

`solution.cpp` (C++20). For a pivot department d and a count z, the best assignment with exactly z members in d is: the z members with the largest gain a_{i,d} − max(a_{i,other two}) go to d, and everyone else goes to their better of the other two departments. The candidate is feasible iff that induced split of the rest respects the n/2 caps; sweeping z in gain order updates the split counts incrementally, so each pivot costs O(n log n). Some (d, z) always attains the optimum: if an optimum has a department with exactly n/2 members, pivoting it with z = n/2 leaves only n/2 members for the rest and the caps are automatic; otherwise the unconstrained per-member argmax assignment is itself optimal, and it equals the candidate for any pivot with z equal to that department's argmax count (its top gains are exactly its argmax members, up to zero-gain ties, which can only shrink the rest's counts).

## Verification

The sample's three cases reproduce (18, 4, 13) through the file I/O. Random small cases (n ≤ 10) match brute-force assignment search, including cases whose unique optimum has all departments below n/2.
