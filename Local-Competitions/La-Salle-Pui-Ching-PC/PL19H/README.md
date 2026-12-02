# PL19H — Hacking

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19H). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Three websites have difficulties d1 < d2 < d3 and three hackers have skills s_A < s_B < s_C (all between 1 and 100). A hacker can hack a website iff their skill is strictly greater than its difficulty, and each hacker can hack at most one website. Maximise the number of hacked websites.

Samples: → 3, 0, 2, 1, 1 over the five printed cases.

## Answer

`solution.cpp` (C++17). Greedy bipartite matching: process websites from easiest to hardest and assign the weakest remaining hacker whose skill strictly exceeds the difficulty — a hacker too weak for the current website is too weak for all harder ones, and using the weakest sufficient hacker never harms future assignments (standard exchange argument).

## Verification

All five samples reproduce. 200 random instances against brute force over all 6 assignments: 0 mismatches.
