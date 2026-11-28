# I9911 - Little Shop of Flowers

Source: HKOI Judge — IOI 1999 "Little Shop of Flowers" (External Competitions / IOI). Time limit 1.000 s; memory limit 256 MB.

## Problem

F bunches of flowers (1 ≤ F ≤ 100) must be placed into V vases in a row (F ≤ V ≤ 100), keeping their order: bunch i goes into vase v_i with v_1 < v_2 < … < v_F. Placing bunch i in vase j gives aesthetic value A_ij (−50 ≤ A_ij ≤ 50). Output the maximum total aesthetic value and a placement achieving it; among optimal placements choose the one with the smallest vase numbers.

## Sample

Input:

```
3 5
7 23 -5 -24 16
5 21 -4 10 23
-21 5 -4 -20 20
```

Output: `53` and `2 4 5`.

## Answer

See `solution.py`: suffix DP for the best total of bunches i…F with bunch i in each vase, then a greedy pass choosing the smallest vase that still attains the optimum (which yields the lexicographically smallest optimal placement). Verified on the sample and against brute force on random small cases.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
