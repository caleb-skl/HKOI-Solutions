# I0914 - Raisins

Source: HKOI Judge — IOI 2009 "Raisins" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem

An N x M chocolate bar has A_ij raisins in piece (i, j). It must be cut into individual pieces; every cut is a straight line across the whole of one current piece, and costs the number of raisins in that piece. Find the minimum total cost.

Input: the first line gives N and M (1 <= N, M <= 50); then N lines of M integers (0 <= A_ij <= 1,000). Output: the minimum total cost.

## Sample

Input:

```
2 3
2 7 5
1 9 5
```

Output: `77` (29 for the first vertical cut, then 10 + 19 + 9 + 10 as in the page's note).

## Answer

See `solution.py`: memoised DP over subrectangles — the cost of a rectangle is its raisin sum (from 2D prefix sums) plus the cheaper of its best horizontal and vertical first cuts; a single piece costs 0. Verified on the sample and against an independent naive recursion on small grids.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
