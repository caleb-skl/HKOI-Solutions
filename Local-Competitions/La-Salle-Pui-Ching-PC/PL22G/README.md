# PL22G — Great Plummet

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22G). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given A_1..A_N (N ≤ 10⁵, |A_i| ≤ 10⁹) and M, for each i consider the window A[max(1, i−M+1)..i]. A *continuous decline* is a maximal run of consecutive negative numbers; the answer for the window is the most negative sum among the runs intersected with the window, or 0 if the window has no negative number.

## Answer

`solution.cpp` (C++17). Negative runs are precomputed once with prefix sums, so any run's intersected sum is an O(1) range sum. Sliding the window by one changes the intersected sum of at most two runs — the one containing the new right end (it grows) and the one containing the element that leaves on the left (it shrinks or expires) — so a multiset of the active runs' current sums gives each answer as its minimum (or 0 when empty), in O(N log N) overall.

## Verification

Both samples reproduce. Checked against a direct per-window scan on 300 random arrays — 0 mismatches.
