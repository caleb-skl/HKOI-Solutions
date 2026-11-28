# I0923 - Regions

Source: HKOI Judge — IOI 2009 "Regions" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem

A company tree has N employees; employee i has supervisor S_i (0 for the director) and region H_i. A is a manager of B if A is a proper ancestor of B. Each query (r1, r2) asks: how many pairs (a, b) are there with a in region r1, b in region r2, and a a manager of b? The sample pins down this pair-counting reading: query (1, 3) = 3 counts employee 1 once for each of the three region-3 employees below him.

Input: N, R, Q (1 <= N <= 200,000; 1 <= R <= 25,000; 1 <= Q <= 200,000), then the employees, then Q queries. Format note: employee 1 is the director, and the sample shows his line holding only H_1 (then (S_i, H_i) pairs for employees 2..N); the archived program accepts both that format and full pairs for everyone, distinguished by the total token count. The page presents the queries as an interactive run; the program reads all queries from standard input and writes all answers, which is equivalent for batch judging.

## Sample

Input:

```
6 3 4
1
1 2
1 3
2 3
2 3
5 1
1 2
1 3
2 3
3 1
```

Output:

```
1
3
2
1
```

## Answer

See `solution.py`: an Euler tour flattens subtrees to intervals; each region keeps its members' entry times sorted. Light regions (as r1) are answered by summing, over their members, the r2-members inside each subtree via binary search; heavy regions are precomputed against all regions. Verified on the sample and against brute force on random trees.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
