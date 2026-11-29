# M2542 Rainbow Cards

Source: [HKOI Online Judge — M2542](https://judge.hkoi.org/task/M2542) · Time limit: 1.000 s · Memory limit: 256 MB · File I/O: rainbow.in / rainbow.out

## Problem

Bob has N cards. Card i shows colour A_i with value X_i on one side and colour B_i with value Y_i on the other. For each i from 1 to N, consider only the first i cards: put all of them down, choosing one side of each to face up, so that all upward-facing colours are different. Output the maximum possible sum of the upward-facing values, or −1 if no valid choice exists.

(The page's first loads showed a different story — a walk on tiles where the i-th answer was a shortest-path length — with the same file names, the same global constraints and the same sample numbers; its exact tile definition could not be recaptured on later loads, so only the version above is archived.)

## Input

First line: N. Then N lines, each with A_i X_i B_i Y_i.

## Output

N lines; the i-th line is the answer for the first i cards.

## Samples

Input:
```
4
1 2 2 4
2 3 3 1
3 1 1 3
3 5 1 6
```
Output:
```
4
5
8
-1
```
(For i = 1, take colour 2 for value 4. For i = 2, colours 2 and 3 give 4 + 1 = 5. For i = 3, colours 2, 3, 1 give 4 + 1 + 3 = 8. For i = 4, only the colours {1, 2, 3} appear on any card, so four cards can never all show different colours.)

## Constraints

1 ≤ N ≤ 2×10^5; 1 ≤ A_i, B_i ≤ 2N; 1 ≤ X_i, Y_i ≤ 10^9. Subtask groups: case 1: N ≤ 500, A_i = i, B_i = i+1; cases 2–3: N ≤ 5000, same; cases 4–6: N ≤ 2×10^5, same; cases 7–8: N ≤ 5000, 1 ≤ A_i < B_i = i+1; cases 9–10: N ≤ 2×10^5, same; cases 11–13: N ≤ 5000; cases 14–20: N ≤ 2×10^5.

## Answer

[solution.cpp](solution.cpp) — Colours are vertices and cards are edges: a valid placement is an assignment of each edge to one of its endpoints, all endpoints distinct. That exists iff every component has at most as many edges as vertices (a pseudoforest); once some component violates this, every later prefix is impossible too. A tree component is solved by a two-state DP (a vertex is free, or already used by the edge to its parent; at most one child edge may claim a free vertex); a card whose two colours agree is a loop forcing that colour at the better of its two values; a unicyclic component is solved by trying both endpoints of one cycle edge. Components are maintained with DSU plus small-to-large member/edge lists, recomputing the affected component per card — O(component size) per card, O(N²) worst case, so this is a reference implementation. (The program reads rainbow.in/rainbow.out, falling back to stdin/stdout.) Verified on the sample and against exhaustive search on random small decks.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
