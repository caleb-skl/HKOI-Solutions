# T172 City Reform

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T172). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A tree of N cities with weighted roads (w_i ≤ 10^4) is given, with Q independent plans (N, Q ≤ 3·10^5). In plan j a new road is built between the given cities x_j and y_j; the unique cycle formed (the tree path between them) becomes the capital region. A city's inconvenience is its distance to the cycle; output, for each plan, the maximum inconvenience over all cities. The endpoints are fixed per plan, so each answer is simply the maximum distance from any city to the tree path x_j–y_j (the statement's "minimum possible maximum inconvenience" phrasing notwithstanding).

## Answer

For a city z, dist(z, path) is realised through the unique path node where z's branch joins the path, so the answer is the maximum, over path nodes u, of the longest distance from u that does not use u's (at most two) path edges. Precompute at every node the three largest **branch depths** — for each incident direction, the longest distance from u into that direction (rerooting DP: downward depths plus an "up" depth per node). A path node excludes at most two directions, so its hanging height is always among its top three branch values.

Queries are answered with heavy-light decomposition. For interior nodes of a heavy-path segment, the two excluded directions are exactly {parent, heavy child}, so their heights are precomputed in an array `base[]` and segment interiors are answered with a sparse-table range maximum. Segment bottoms (whose second excluded direction is a light child), the two endpoints and the LCA are evaluated directly from the top-3 lists in O(1) each. Total complexity O((N + Q) log N).

A tempting shortcut is false: although dist(z, path) = (dist(z,x) + dist(z,y) − dist(x,y)) / 2, the maximising z is **not** always a diameter endpoint (in sample 1, plan 1, the answer comes from city 5, which beats both diameter ends) — hence the branch-depth machinery above.

Validation: all four samples reproduce exactly (2/4/7; 8/0/7/5; 4/5/4/5; 4/5/3/7), 200 randomised small trees with ~20 queries each match a brute-force distance computation, and a maximal random instance (N = Q = 3·10^5) runs in under a second. Nothing was submitted to the judge; solutions are written and tested locally only.
