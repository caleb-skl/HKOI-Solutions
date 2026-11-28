# A422 — Flows With Demands

Source: https://judge.hkoi.org/task/A422 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Over n days, Bob buys ingredients from m types. He must purchase at least G_x units of ingredient x in total. On day i there are C_i purchase listings; listing (T, L, R) offers ingredient T on that day in a quantity between L and R inclusive (each listing is a separate purchase; the same ingredient may be listed several times on one day). The total bought on day i must not exceed D_i. Maximise the total number of units bought, or print −1 if the requirements cannot be satisfied.

## Input

The first line contains n and m (1 ≤ n ≤ 40, 1 ≤ m ≤ 120). The second line contains m integers G_0, ..., G_{m−1} (0 ≤ G_x ≤ 300). Then follow n day segments: the first line of day i's segment contains C_i and D_i (1 ≤ C_i ≤ 120, 0 ≤ D_i ≤ 1000); the next C_i lines each contain T, L, R (0 ≤ T < m, 0 ≤ L ≤ R ≤ 20).

## Output

If the requirements cannot be satisfied, print −1. Otherwise print the maximum total number of units that can be bought.

## Samples

Sample 1 input:
```
2 3
10 11 10
3 17
0 3 4
1 8 8
2 5 7
3 20
0 6 6
1 3 5
2 3 7
```
Sample 1 output:
```
35
```

## Constraints

1 ≤ n ≤ 40; 1 ≤ m ≤ 120; 0 ≤ G_x ≤ 300; 1 ≤ C_i ≤ 120; 0 ≤ D_i ≤ 1000; 0 ≤ L ≤ R ≤ 20.

## Notes

Modelled as a flow with lower bounds (the title's "demands"): source → day i with capacity D_i; one edge per listing from day i to ingredient T with lower bound L and upper bound R; ingredient x → sink with lower bound G_x and no effective upper bound; and a return edge sink → source whose flow is the total bought. A feasible circulation is found by the standard lower-bound transformation (balances plus a super source/sink); the return edge's flow is then maximised by an ordinary max flow from source to sink in the residual network. Two points the page leaves ambiguous: the archived model treats each listing's L as a true lower bound (the listing is bought, in [L, R]) — the standard reading for flows with demands, and consistent with the sample; and G_x is a total over all days. In the sample, day 1 is capped at 17 (4 + 8 + 5, where ingredient 0 needs 4 on day 1 to reach 10 with day 2's fixed 6) and day 2 reaches 18 (6 + 5 + 7), totalling 35.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
