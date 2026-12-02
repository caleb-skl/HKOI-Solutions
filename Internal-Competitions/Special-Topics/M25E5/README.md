# M25E5 MIPS Kowloon Walled City

Source: [HKOI Online Judge — M25E5](https://judge.hkoi.org/task/M25E5) · Standard I/O, MIPS assembly only · Time limit 1.000 s · Memory limit 256 MB · Special Topics.

## Problem

Given N nodes (1 ≤ N ≤ 8), M pathways (1 ≤ M ≤ 28) listed as U_i, V_i (the statement's wording is confusing; the samples show one integer per line, U_i then V_i), then a walk S₁ … S_K (K ≤ 1000, one per line). Output "Valid" iff every step follows a pathway, no pathway is used more than once, and at the final node no unused pathway is incident to it (you are stuck) — otherwise "Invalid". The four samples share the 4-cycle 1-2-3-4-1 and exercise exactly these three failure modes plus the valid full tour.

## Answer

[solution.asm](solution.asm) — store the pathways in three small word arrays (U, V, used); for each step, scan for an unused pathway joining the current and next nodes (in either direction, so parallel edges and self-loops behave correctly), mark it used, and finally scan for any unused pathway touching the last node. Verified on the SPIM emulator: all four samples, the K = 1 edge case, and 80 random instances (including self-loops and parallel edges, which the statement does not exclude) against a brute-force checker.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
