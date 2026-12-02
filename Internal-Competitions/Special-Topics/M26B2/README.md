# M26B2 Packing

Source: [HKOI Online Judge — M26B2](https://judge.hkoi.org/task/M26B2) · Output-only task · Special Topics (statement credited to the IOI 2019 organiser, CC BY 3.0).

## Problem

Pack n t-shirts of sizes A_i ∈ [1, 10] into boxes of capacity 20, using as few boxes as possible (the judge scores an output file by how close the box count l comes to the given k; a packing with l = k always exists for the real tests). The real inputs ship as a downloadable zip of 10 cases; the archive therefore contains a solver program rather than output files.

Samples: sizes 6 7 10 7 10 pack into 2 boxes (6+7+7 and 10+10); seven 8s pack into 4 boxes. (The page's sample-2 explanation prints ≈ 1.788 for a score that recomputes to 16/9 ≈ 1.778 — a typo on the page; the scoring formula itself is consistent.)

## Answer

[solution.cpp](solution.cpp). A solver: enumerate all bin patterns (multisets of sizes summing to at most 20) and greedily apply the fullest patterns (Gilmore–Gomory style), then compare with first-fit decreasing and keep the better packing. Verified for validity and optimality on both sample inputs and on 40 random small instances against an exact branch-and-bound optimum.

---
*Statement summarised from the task page. Copyright IOI 2019 organiser / Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution 3.0 Unported licence.*
