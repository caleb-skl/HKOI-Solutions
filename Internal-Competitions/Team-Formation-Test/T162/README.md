# T162 Avoiding the Crows

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T162). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N×M grid, Alice walks from (1,1) to (N,M) moving between side-adjacent cells. K crows sit on given cells (her path may pass through a crow's cell). She wants to maximise, over all such paths, the minimum Manhattan distance between any cell of her path and any crow. Output that maximum.

The page rotates between two subtask variants: variant A bounds N, M ≤ 1000 and K ≤ 1000; the live-last variant B allows N, M ≤ 10^9 with K ≤ 2000. The algorithm below is exact for both regimes (it never materialises the grid), so the rotation does not matter.

## Answer

Binary-search the answer D. For a fixed D, call a cell blocked if its distance to the nearest crow is < D; the blocked set is a union of Manhattan balls (diamonds) of radius ρ = D − 1 around the crows. By planar duality for 4-connected paths against 8-connected obstacles, no valid path exists iff the start or target cell is blocked, or the diamonds join one of four border pairs: top–left (sealing the start corner), bottom–right (sealing the target corner), top–bottom, or left–right.

Connectivity is tested with a union–find over the crows plus four border nodes. A diamond touches a border iff it reaches that edge (e.g. top iff r_i − ρ ≤ 1). Two diamonds are 8-connected iff, in the rotated coordinates u = r + c, v = r − c (in which a Manhattan ball is an axis-aligned square of half-side ρ), the axis gaps satisfy gap_u + gap_v ≤ 2, where gap = max(0, |Δ| − 2ρ). Feasibility is monotone in D, so binary search over [0, N + M] gives the optimum in O(K² log(N + M)).

Validation: both samples reproduce (2 and 1), and the algorithm matches a BFS brute force (distance transform + per-D grid search) on 3,000 randomised small grids (sizes 1×1 up to 6×6, including single-row and single-column grids). Nothing was submitted to the judge; solutions are written and tested locally only.
