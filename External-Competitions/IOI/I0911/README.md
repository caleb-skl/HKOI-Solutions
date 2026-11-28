# I0911 - Archery

Source: HKOI Judge — IOI 2009 "Archery" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem

There are N targets (1 is best) and 2N archers, each with a unique rank (1 is best). Two archers stand at each target. Each round, the two archers at each target shoot; the better (smaller) rank wins. The winner moves to the next better target (the winner of target 1 stays), and the loser stays — except the loser of target 1, who moves to target N. You have rank S0 and may insert yourself anywhere into the line of the other 2N-1 archers; the line is then dealt two per target starting from target 1. Output the number of the target you should start on.

## A note on the objective

The page's stated objective — end up on target 1 after R rounds, fastest first, then smallest starting target — cannot be what decides its own samples. On sample 1 (N = 4, R = 8, your rank 7), exhaustive simulation of all 8 insertions under the movement rules gives final targets 4, 2, 2, 4 by starting target: nobody can end on target 1 (the rank-1 archer camps there and you can only arrive as the winner of target 2, whose other occupant is always a better archer in the rotation). Yet the page's answer is 3, and its explanatory note matches the simulation exactly ("start on target 3, you will beat the worst archer and then move to target 2 and stay there"). The rule that reproduces both samples and that note is: **minimise your target after R rounds; among insertion positions achieving that, choose the one with the largest starting target**. The archived program implements that rule. (A second page variant with N <= 50,000 shows samples whose output 3 is impossible for N = 2; it is a corrupted version and was not used.)

## Samples

Input (ranks one per line: yours first, then the line order):

```
4 8
7
4
2
6
5
8
1
3
```

Output: `3`

Input:

```
4 9
2
1
5
8
3
4
7
6
```

Output: `2`

Constraints (main version): 1 <= N <= 200,000; 2N <= R <= 10^9.

## Answer

See `solution.py`: exact simulation of every insertion position, with full-state cycle detection to jump to round R (the configuration is deterministic, so a repeated configuration makes the trajectory periodic). The cycle detection was cross-checked against direct simulation on hundreds of small cases. This is a reference implementation: its worst case is far above the stated limits for N = 200,000.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
