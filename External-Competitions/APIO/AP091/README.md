# AP091 Digging for Oil

Source: [HKOI Online Judge — AP091](https://judge.hkoi.org/task/AP091) · APIO 2009 · Time limit: 1.500 s · Memory limit: 128 MB

## Problem

An oil field is an N × M grid of plots, each with an estimated oil reserve (reserves may be negative, except in subtask 3). Place three pairwise non-overlapping K × K square blocks on the field to maximise the total estimated reserve covered by the blocks.

## Input

The first line contains N, M and K. Each of the next N lines contains M integers: the estimated reserve of each plot.

## Output

One integer: the maximum total reserve covered by the three blocks.

## Samples

Input:
```
9 9 3
1 1 1 1 1 1 1 1 1
1 1 1 1 1 1 1 1 1
1 8 8 8 8 8 1 1 1
1 8 8 8 8 8 1 1 1
1 8 8 8 8 8 1 1 1
1 1 1 1 8 8 8 1 1
1 1 1 1 1 1 8 8 8
1 1 1 1 1 1 9 9 9
1 1 1 1 1 1 9 9 9
```
Output:
```
208
```

## Subtasks

1. (30 points) N ≤ 12.
2. (10 points) N ≤ 1500, K ≤ 20.
3. (60 points) N ≤ 1500; at least three disjoint K × K blocks fit in the field, and every reserve is non-negative and at most 500.

(In all subtasks 1 ≤ K ≤ M.)

## Answer

[solution.py](solution.py) — 2D prefix sums give every K × K block sum in O(1). The three blocks are placed in all essentially distinct relative positions: three horizontal strips, three vertical strips, and every "T" arrangement (one block split off by a full horizontal or vertical line, the other two split perpendicularly on the other side), keeping the best total. Verified on the sample and against triple enumeration of all block triples on 120 random small fields.

---
*Statement summarised from the task page. Copyright APIO 2009 organizer. Task used under fair use as a license was not specified.*
