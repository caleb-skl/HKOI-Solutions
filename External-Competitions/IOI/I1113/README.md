# I1113 - Ricehub

Source: HKOI Judge — IOI 2011 "Ricehub" (External Competitions / IOI). Time limit 2.000 s; memory limit 1 GB.

## Problem

N rice fields sit at positions X_i along a straight road of length L. A single rice hub may be built anywhere on the road. Serving a field costs the distance between the field and the hub. Given a total budget B for the sum of the serving costs, maximise the number of fields served.

## Input

The first line gives N, L and B (1 <= N <= 100,000; 1 <= L <= 10^9; 0 <= B <= 2 x 10^10). The next N lines give the positions X_i (0 <= X_i <= L), sorted in non-decreasing order.

## Output

One integer: the maximum number of fields that can be served within the budget.

## Sample

Input:

```
5 20 6
1
2
10
12
14
```

Output: `3` (place the hub anywhere from 10 to 14 to serve the fields at 10, 12 and 14 for a total cost of 6).

## Answer

See `solution.py`. The served fields can always be taken to be a contiguous window of the sorted positions; for a window, the cheapest hub position is a median field, and the cost follows from prefix sums in O(1). A two-pointer scan finds the widest feasible window for each left end. Verified on the sample and against brute force over subsets on small cases.

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2011 organizer. Task used under fair use as a license was not specified.
