# S194 — Snakes and Snakes

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S194). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Cells 0..N (N up to 10^9); a move advances 1..K cells. M ≤ 10^5 snakes lead from entry a_i down to exit b_i < a_i; landing on an entry slides to its exit within the same move. Entries are distinct and no entry is another snake's exit, so slides never chain. Find the minimum number of moves to reach cell N, or output `Lonely`.

## Answer

`solution.cpp` (C++20). A slide only moves you backwards and costs nothing extra, so it never helps: the problem is the minimum number of jumps of length ≤ K that land on N without ever standing on an entry. The greedy strategy "always jump to the farthest standable cell" is optimal (by induction its t-th landing is at least as far as any t-jump route's). A run of ≥ K consecutive entries is an absolute barrier — every landing inside it slides back below it and it is too wide to jump over — and the greedy detects it when no standable cell lies ahead. Implementation: sorted entries plus binary search; stretches with no entry in the jump window are skipped arithmetically, giving O(M log M) overall. One judgement call: landing exactly on N is treated as reaching the goal even if a snake entry sat at N (such an entry is ignored); the samples do not cover this case.

## Verification

All 3 judge samples reproduced (3; `Lonely`; 4 via 0 → 1 → 3 → 5 → 6). 400 random small instances match a BFS that simulates the actual snake slides. A maximum-size random instance (N = 10^9, M = 10^5) answers in 0.08 s.
