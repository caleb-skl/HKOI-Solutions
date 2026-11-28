# I0913 - POI

Source: HKOI Judge — IOI 2009 "POI" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem

N contestants each attempt the tasks; the results table entry is 1 if contestant i solved task j. A task's score is the number of contestants who did NOT solve it; a contestant's score is the sum of the scores of the tasks they solved. Ranking is by score descending, ties broken by the smaller contestant number. Output Philip's rank, where Philip is contestant P.

## Input format

The page's prose says the first line holds N and P and the table is N x N, but its own sample has three header numbers and a 5 x 3 table: the format is N (contestants), T (tasks), P, followed by N rows of T values (1 <= N <= 2,000). The archived program reads that format (and falls back to T = N if only two header numbers are present).

## Sample — and an inconsistency

Input:

```
5 3 2
0 0 1
1 1 0
1 0 0
1 1 0
1 1 0
```

The task scores are 1, 2, 4 (unsolved by 1, 2, 4 contestants) and the contestant scores are 4, 3, 1, 3, 3 — the page's note agrees with all of that. But the page prints the answer `3`, while its stated ranking rule applied to its own score list gives Philip (contestant 2) rank 2: only contestant 1 is ahead of him, and he wins the three-way tie at score 3 by having the smallest number. (3 would be Philip's rank if he were contestant 4.) The archived program follows the stated rule and outputs 2 for this input.

## Answer

See `solution.py`: column sums give the task scores; contestant scores and the rank follow directly.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
