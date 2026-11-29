# M2411 Mirror Horror II

Source: [HKOI Online Judge — M2411](https://judge.hkoi.org/task/M2411) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A grid has 2N+1 rows and 2M+1 columns. Every cell with both coordinates even (1-based) holds a person; every other cell is empty (`.`) or a mirror block (`M`, mirrored on all four sides). Some persons already face a direction (`^ v < >`); the rest are undecided (`?`). An arrangement is valid if no person is **directly facing** another person or a mirror: looking along a person's row or column, the first person or mirror met decides — a mirror is always bad, a person is bad only if they face back. A person standing in between blocks the view completely (this blocking is the only difference from the earlier S241 Mirror Horror, per the statement). Assign directions to the `?` persons so the arrangement is valid, or report impossibility.

## Input

First line: N M. Then 2N+1 lines of 2M+1 characters: person cells hold one of `^ v < > ?`; other cells hold `M` or `.`.

## Output

`Impossible`, or `Possible` followed by the completed grid (only `?` cells changed).

## Samples

Input:
```
2 3
MM...MM
.?.v.?M
MM.....
M?.?.<.
MM..MMM
```
Output:
```
Possible
MM...MM
.<.v.vM
MM.....
M>.v.<.
MM..MMM
```

Input:
```
2 2
MMMMM
M?.?M
M...M
M?.?M
MMMMM
```
Output:
```
Possible
MMMMM
M>.vM
M...M
M^.<M
MMMMM
```

Input:
```
2 2
MMMMM
M?.?M
M..MM
M?.?M
MMMMM
```
Output:
```
Impossible
```

## Constraints

1 ≤ N, M ≤ 1000. Subtasks: (1) 8 pts: all directions decided; (2) 23 pts: none decided, boundary all mirrors except one cell, no other mirrors; (3) 26 pts: none decided, boundary all mirrors; (4) 19 pts: none decided; (5) 24 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — Since persons block views, only adjacent persons interact: in each direction a person's nearest object is a mirror one cell away (direction forbidden), the adjacent person two cells away, or nothing (the ray leaves the grid — a free "exit"). So each person must pick one allowed choice (an exit, or pointing at an adjacent person) with nobody pointing along the same adjacency as the person pointed at — a functional orientation without 2-cycles. The solver assigns exits and pointers at already-decided persons greedily (always safe), propagates forced single-option persons, and orients a cycle whenever the remaining option graph (min degree ≥ 2) stalls; a person left with no option proves impossibility (a tree component without an exit has fewer adjacencies than persons). Verified on all three samples and against brute-force enumeration on random small grids (verdicts and produced arrangements all agree).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
