# M1864 Civilizations

Source: [HKOI Online Judge — M1864](https://judge.hkoi.org/task/M1864) · Standard I/O, 2.0 s, 256 MB.

## Problem

On an N×N grid (N ≤ 10^9), K ≤ 10^5 civilizations start at distinct squares. Every year, each civilized square spreads to its 4 neighbours. Two civilizations combine when they spread to two adjacent squares, or when two or more civilizations propagate into one square; origins on adjacent squares are combined from the beginning. How many years until all civilizations are combined into one?

## Samples

```
5 4 / (1,1) (2,1) (2,5) (5,2) -> 2
10 3 / (1,1) (1,3) (1,8) -> 2
```

## Answer

[solution.cpp](solution.cpp) — Two origins at Manhattan distance d meet after ⌊d/2⌋ years (their radius-t diamonds share a square iff 2t ≥ d, and occupy adjacent squares iff 2t ≥ d − 1). Combination is transitive, so with D the bottleneck (largest edge) of the Manhattan MST of the origins, the answer is ⌊D/2⌋. Instead of building the MST, the solution binary-searches D directly: D is the smallest threshold T for which the graph of pairs at distance ≤ T is connected. Under the transform u = x + y, v = x − y, Manhattan distance equals the L∞ distance max(|Δu|, |Δv|), so connectivity at threshold T is tested by sweeping points in u-order with a sliding window (|Δu| ≤ T) held in an ordered set keyed by v, unioning each point with its v-neighbours in the window — O(K log K) per check. (An earlier version generated MST candidate edges from axis-quadrant nearest neighbours in (x, y); that candidate set is insufficient — the MST edge between (32, 8) and (10, 9) in the test set is nobody's quadrant-nearest — which is why the threshold approach is used.) Verified against both samples, an O(K²) Prim bottleneck computation on 750 random point sets, and a direct year-by-year simulation of the spreading process on 150 small grids.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
