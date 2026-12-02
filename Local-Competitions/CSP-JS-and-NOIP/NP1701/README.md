# NP1701 成績 (Score)

Source: CSP-JS-and-NOIP group, NP1701. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1701 — file I/O: `score.in` / `score.out`. Limits: 1 s, 256 MB.

## Problem

The course total is homework × 20% + quiz × 30% + final exam × 50%, each component out of 100. Given the three integer scores A, B, C, output the total as an integer.

Samples: (100, 100, 80) → 90; (60, 90, 80) → 79.

## Answer

Integer arithmetic: $(2A + 3B + 5C) / 10$. Note the statement gives no rounding rule for totals ending in .5 (possible in subtasks 1–2, where C is unrestricted); the subtask worth 40 points restricts all inputs to multiples of 10, and truncation is the standard reading of the NOIP original.
