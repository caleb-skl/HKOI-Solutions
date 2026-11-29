# N1523 - 小園丁與老司機 (The Little Gardener and the Old Driver)

Source: HKOI Judge — NOI 2015 (External Competitions / NOI). Time limit 1.000 s; memory limit 512 MB.

## Problem

Trees stand at distinct points (x_i, y_i) with y_i > 0. A driver starts at the origin and repeatedly picks one of five directions — left, right, up, up-left at 45°, up-right at 45° — that still contains an unwished tree, and drives to the nearest unwished tree in that direction. He maximises the number of trees visited. Output that maximum, one optimal visiting order, and a third number: consider every up/up-left/up-right segment that occurs in at least one optimal route; rollers travel along such segments only (starting anywhere, changing direction only at trees), and the third output is the minimum number of rollers needed to cover all those segments. n up to 50,000.

## Samples

Trees (−1,1), (1,1), (−2,2), (0,8), (0,9), (0,10) → `3`, route `2 1 3`, `3` rollers. Trees (0,1), (−2,1), (2,1), (3,2) → `4`, route `1 2 3 4`, `2` rollers.

## Answer

See `solution.py`: an exact state-space solver — memoised search over (current point, visited set) for the optimum and one optimal route; up-segments on some optimal route are collected by a reachability pass over optimal states; the minimum roller count is (#segments − maximum matching) in the bipartite graph linking each segment to the segments that can follow it (minimum edge path cover in a DAG). Verified on both samples and against exhaustive route enumeration plus set-cover on random small fields. The state space is exponential, so this reference solver is exact for small inputs; the judge's large inputs require the problem's structural algorithm, which is beyond this archive entry.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
