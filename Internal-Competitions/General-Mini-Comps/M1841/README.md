# M1841 Treasure

Source: [HKOI Online Judge — M1841](https://judge.hkoi.org/task/M1841) · Function task (C/C++/Pascal only), 1.000 s, 256 MB.

## Problem

An N×N grid (N ≤ 1000, T ≤ 5 test cases) contains treasures in some cells, at least one per test case. The grader procedure `oracle(r1, r2, c1, c2)` returns the number of treasures in a rectangle; a call with area S returning X costs **1 + S − X** energy. Determine every treasure cell and call `report(res)` once. The score for a test case is max(0, ((7/16)N⁴ + N² − K) / ((7/16)N⁴ + N²) × 100) where K is the total energy used.

Note: the sample explanation printed on the task page is internally inconsistent (the whole-grid call is said to return 1 although the grid holds 3 treasures, one call has r1 > r2, the 1×1 call's energy is printed as 4 instead of 2, and the claimed 10 points do not follow from the formula). The energy formula in the statement text is unambiguous and is what this solution relies on.

## Answer

[solution.cpp](solution.cpp) — Query every cell individually. A 1×1 call costs 2 − x, so the total energy is exactly 2N² − (#treasures) ≤ 2N², far below the (7/16)N⁴ + N² threshold for every N ≥ 1: the naive strategy earns essentially full marks. The file follows the page's template (the grader supplies `oracle` / `report`; `main` reads T and N per case and calls `solve()`). Verified with a mock grader on 300 random grids: every report is correct and the energy equals 2N² − (#treasures), always under the threshold.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
