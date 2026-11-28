# I1112 - Race

Source: HKOI Judge — IOI 2011 "Race" (External Competitions / IOI). Time limit 2.000 s; memory limit 1 GB.

## Problem

N cities are joined by N-1 bidirectional highways forming a tree; highway i has integer length C_i. A course is a path between two different cities (no highway or city repeated). Find a course whose total length is exactly K and which uses the minimum possible number of highways. Output that number, or -1 if no course of length K exists.

## Input

The first line gives N and K (2 <= N <= 200,000; 0 <= K <= 10^6). Each of the next N-1 lines gives a highway A_i B_i C_i (cities numbered from 0; 1 <= C_i <= 10^6).

## Output

One integer: the minimum number of highways on a course of total length K, or -1.

## Samples

Input:

```
3 3
0 1 1
1 2 2
```

Output: `2` (course 0-1-2 has length 1 + 2 = 3).

Input:

```
11 12
0 1 3
0 2 4
2 3 5
3 4 4
4 5 6
0 6 3
6 7 2
6 8 5
8 9 6
8 10 7
```

Output: `2` (course 10-8-6 has length 7 + 5 = 12; a 3-highway course 6-0-2-3 also totals 12).

## Note on sample 2

The page's second sample (N = 4, K = 2; highways 0-1 of length 2, 0-2 of length 4, 0-3 of length 1) is printed with output -1 and the explanation "There is no valid course". That contradicts the stated rules: the single highway 0-1 is a path of total length exactly 2 between different cities, so the answer under the statement is 1, which is what the archived program outputs. (If the first highway's length were 3 instead of 2, -1 would be correct.) The archived solution follows the statement.

## Answer

See `solution.py`: centroid decomposition. For each centroid it keeps, for every distance d <= K, the fewest edges of a path from the centroid achieving d, over the subtrees processed so far, and combines pairs of halves summing to K. Verified on the consistent samples and against brute force on small trees.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2011 organizer. Task used under fair use as a license was not specified.
