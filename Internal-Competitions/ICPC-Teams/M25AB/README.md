# M25AB Ping Pong Pinball

Source: [HKOI Online Judge — M25AB](https://judge.hkoi.org/task/M25AB) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A pinball machine has 5 vertical slots; balls fall in and stack from the bottom. Four balls in a single row — horizontally (same height across consecutive slots) or vertically (one slot) — win the basic prize; five in a row win the grand prize. Alice has already pinged 3 balls, with C_i balls in slot i (ΣC_i = 3, 0 ≤ C_i ≤ 3). With the 2 remaining balls placed as luckily as possible, output `op` if the grand prize is reachable, else `add oil` if the basic prize is, else `gg`.

Samples: `1 2 0 0 0` → `add oil` (both balls into slot 2 make a vertical 4, or slots 3+4 complete a bottom row of 4; a 5-row is impossible). `1 0 1 0 1` → `op` (slots 2 and 4 complete a bottom row of 5).

## Answer

[solution.cpp](solution.cpp). Brute force: try all 15 placements of the two remaining balls; a line of k exists iff some slot holds ≥ k balls or some height h has k consecutive slots each holding ≥ h balls. Checked against an independent grid-based brute force on all 56 legal inputs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
