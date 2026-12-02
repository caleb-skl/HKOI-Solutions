# M25C1 Treasure

Source: [HKOI Online Judge — M25C1](https://judge.hkoi.org/task/M25C1) · Function task (C++20) · Time limit 3.000 s · Memory limit 512 MB · Special Topics (IOI 2024, CC BY 3.0).

## Problem

Implement `encode(P)` and `decode(S)`: encode N distinct points (coordinates in [0, 5·10⁸]) as a list of integers in [0, 2·10⁹]; decode receives the list shuffled and must return the same set of points. The score depends on the worst ratio K of list length to N across scenarios: K ≤ 3 scores full marks, then 60 / 30 / 24 / 0 for K ≤ 4 / 5 / 6 / above.

## Answer

[solution.cpp](solution.cpp). Four numbers per point (K = 4), in disjoint value ranges so decode can separate the channels: x itself; y offset by 500000001; (x + y) mod 499999999 offset by 1000000002; and (x + 1000003y) mod 499999999 offset by 1500000001. The large multiplier in the fourth channel spreads its values even for tiny coordinates — a plain (sum, difference) pair of forms admits exact alternative pairings on small-coordinate instances (found during validation). decode rebuilds the four multisets and recovers the pairing by an exact backtracking matching that consumes every channel token with its exact multiplicity. Verified with a mock grader built to the sample-grader protocol on the sample scenario, random full-range instances, 210 small-coordinate stress instances and duplicate-heavy multi-scenario tests.

---
*Statement summarised from the task page. Copyright IOI 2024 organizer / Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution 3.0 Unported licence.*
