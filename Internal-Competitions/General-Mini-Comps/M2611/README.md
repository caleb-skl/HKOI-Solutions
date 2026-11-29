
# M2611 Bowling Score Recovery II

Source: [HKOI Online Judge — M2611](https://judge.hkoi.org/task/M2611) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Decide whether a total score of exactly K can be achieved in a game of N frames of ten-pin bowling under the scoring rules below, and if so output one such sequence of frames (any valid sequence is accepted).

Scoring per frame:
- Strike (first ball knocks down all 10 pins, written `X`): scores 10 plus the pins knocked down by the next two balls (if fewer than two balls remain in the game, only those count).
- Spare (both balls together knock down all 10, first ball not a strike, written `a /` where a is the first ball): scores 10 plus the pins of the first ball of the next frame, or 10 alone if it is the last frame.
- Open frame (pins remain, written `a b`): scores a + b, where a + b < 10.

For example, the three frames `X`, `3 /`, `4 1` score (10+3+7) + (10+4) + (4+1) = 39.

## Input

One line with two integers N and K.

## Output

If the total K is impossible, print `No`. Otherwise print `Yes` followed by N lines, one per frame, in the formats `X`, `a /` or `a b` described above.

## Samples

Input:
```
3 38
```
Output:
```
Yes
X
5 /
3 2
```

Input:
```
3 38
```
Output:
```
Yes
X
X
2 1
```

Input:
```
1 100
```
Output:
```
No
```

## Constraints

1 ≤ N ≤ 10^5; 0 ≤ K ≤ 10^9.

Subtasks: (1) 11 pts, N = 1, K < 10; (2) 8 pts, N = 1; (3) 14 pts, K ≤ 9N; (4) 24 pts, N ≥ 2, K ≤ 30N − 54; (5) 27 pts, N ≥ 2, K ≥ 30N − 58; (6) 16 pts, no additional constraints.

## Answer

[solution.py](solution.py) — For N ≤ 3 an exact DP over frames (state = the bonus multipliers pending on the next two balls) constructs a matching sequence whenever one exists. For N ≥ 4 a direct construction covers every K from 0 to the maximum 30N − 30: all-open frames for K ≤ 9N; a block of s strikes followed by tuned open frames in the middle band (the first open frame's first ball is counted three times — its own frame plus two strike bonuses — giving fine control); and dedicated tail constructions near the maximum (last frame spare, last frame open, or a spare followed by an open frame). Verified exhaustively: for every N from 1 to 9 and every achievable K, the produced frames were re-scored with an independent implementation of the rules above and matched K exactly.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
