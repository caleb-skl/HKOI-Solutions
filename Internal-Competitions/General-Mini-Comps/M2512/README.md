# M2512 Dishwashing

Source: [HKOI Online Judge — M2512](https://judge.hkoi.org/task/M2512) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

N housemates wash dishes. Housemate i washes one dish in V_i seconds; their threshold is T_i, except at the single second immediately after they finish a dish, when their threshold is the secondary threshold S_i ≤ T_i instead. At the start of every second, dirty dishes may be produced into the sink. Then housemates check the sink: a housemate who is at home, is not washing, and could finish a dish before they must leave (starting at second t inside a stay [Y, Z] requires t + V_i ≤ Z + 1) starts washing one dish if the current number of unwashed dishes is strictly more than their current threshold. If several housemates could take the same dish, the one with the highest current threshold takes it; ties go to the smallest room number. Dishes produced at a second are in the sink before that second's checks. Determine how many dishes each housemate washes in total.

(This page also served a different, simpler-looking variant on its first loads — different input format (N Q, one threshold per housemate, a single integer output) — whose full text could not be recaptured; the variant above is the one served consistently afterwards and is what is archived.)

## Input

First line: N. Next N lines: V_i T_i S_i. Then M, then M event lines, pre-sorted by time (stays before productions at equal times): `1 D X` produces D dishes at the start of second X; `2 E Y Z` says housemate E is home from the start of second Y to the end of second Z.

## Output

N lines: the number of dishes housemate i washed.

## Samples

Input:
```
1
2 5 2
3
2 1 0 9
1 4 0
1 2 5
```
Output:
```
2
```

Input:
```
3
3 2 1
2 3 2
3 3 2
5
2 3 0 6
2 2 1 4
1 4 1
2 1 3 9
1 1 3
```
Output:
```
2
1
1
```

Input:
```
2
2 5 3
3 4 1
5
1 3 0
2 1 2 9
1 3 5
2 2 7 14
1 5 12
```
Output:
```
2
2
```

## Constraints

1 ≤ N, M ≤ 10^5; 1 ≤ V_i ≤ 10^9; 0 ≤ S_i ≤ T_i ≤ 10^5; 1 ≤ D_i, ΣD_i ≤ 2×10^5; times up to 10^9. Subtasks (points): 4, 7, 11, 15, 15, 18, 21, 9 — restricted by the numbers of production/stay events, a single stay or a single production, and bounds on N, M, ΣD_i and the maximum time U.

## Answer

[solution.py](solution.py) — Event-driven simulation. Nothing can change between event times (productions, arrivals, dish completions), so the simulation jumps between them. Candidates (housemates at home and free) sit in buckets keyed by current threshold, with a Fenwick tree over the threshold range 0…10^5 to find the largest threshold below the current sink count; entries are validated lazily (still home, still free, threshold still current, able to finish before leaving). Each dish taken schedules a completion event at which the housemate re-enters with their secondary threshold for that second. Verified on all three samples and against a naive second-by-second simulator on 300 random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
