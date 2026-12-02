# PC2414 Fast Traveller

Source: CityU-HKSC group, PC2414. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2414 — standard I/O. Limits: 2 s, 256 MB.

## Problem

$N \le 2 \times 10^5$ points in the plane, $M$ bidirectional tunnels with given times, and teleportation between any two points $i, j$ costing $\min(|X_i - X_j|, |Y_i - Y_j|)$. Find the shortest travel time from point 1 to every other point.

Sample: points $(1,1), (4,6), (3,4), (4,3), (6,6)$ with tunnels $1\!-\!2\ (2)$, $1\!-\!3\ (1)$, $3\!-\!4\ (1)$, $4\!-\!5\ (5)$ give $2\ 1\ 2\ 2$ (point 5 is reached via point 2 and a 0-cost teleport, since they share $Y = 6$).

## Answer

Run Dijkstra from point 1 over the tunnels plus a sparse stand-in for the complete teleport graph: keep only the pairs of points adjacent when sorted by $X$, and adjacent when sorted by $Y$, each weighted by its true teleport cost. This preserves all shortest paths: for any pair $(i, j)$ whose teleport cost is attained by $|X_i - X_j|$, the chain of $X$-adjacent points between them has hop costs at most their $X$ gaps, which telescope to $|X_i - X_j|$; symmetrically for $Y$. Zero-weight edges (shared $X$ or $Y$) are handled by Dijkstra as usual.

Verification: the sample reproduces; 40 random small instances match Dijkstra on the full complete graph.
