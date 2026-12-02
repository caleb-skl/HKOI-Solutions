# J093 Necklace

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J093). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A necklace (sequence of N bead colours) is symmetric if some rotation by k, 1 ≤ k ≤ N − 1, leaves it unchanged. Find the minimum number of beads to repaint so the necklace becomes symmetric. N ≤ 2000.

## Answer

Invariance under rotation by k forces beads to be equal exactly along the orbits of the shift, and those orbits are the residue classes modulo d = gcd(N, k). So for every proper divisor d of N, repainting each mod-d class to its majority colour costs Σ (class size − max frequency), and the answer is the minimum over all proper divisors d.

Validation: the sample reproduces (1), and 60 random small necklaces agree with a brute force that enumerates every possible target sequence and tests symmetry directly. Nothing was submitted to the judge; solutions are written and tested locally only.
