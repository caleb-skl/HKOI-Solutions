# NP2114 — 交通規劃 (traffic)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2114). Time limit 3.000 s, memory 512 MB. File I/O: read from traffic.in, write to traffic.out. (The problem statement is © China Computer Federation.)

## Problem

An n×m grid of points (2 ≤ n, m ≤ 500) has non-negative weights on the edges between horizontally/vertically adjacent points. Each of T queries attaches k extra points to boundary grid points along distinct outward rays (numbered 1…2n+2m around the boundary; corner points have two rays), each extra point having a fixed colour (black/white) and a weighted connecting edge. Colour every grid point black or white to minimise the total weight of edges whose ends have different colours, and output that minimum per query. Σk over all queries ≤ 50.

## Answer

`solution.cpp` (C++17). By planar duality the problem becomes a shortest-path computation. Build the dual graph: nodes are the (n−1)(m−1) cells plus 2(n+m) outer sectors (sector i lies between rays i+1 and i+2 around the boundary); dual edges cross primal edges with equal weight, and consecutive sectors are joined by an edge crossing their shared ray, weighted by that ray's terminal weight in the current query (0 if the ray carries no terminal).

For a query, look at the maximal monochromatic runs of terminals around the boundary circle and the gaps after them (a gap is the set of sectors following one run). The minimum cut equals the minimum-weight **non-crossing perfect matching** on the circular sequence of gaps, where the cost of pairing two gaps is their distance in the dual graph (multi-source Dijkstra from each gap). The matching is evaluated with an interval DP over the circle.

Simpler formulas fail here: a single shortest path (adjacent-pair distance, run-flank distance, or distance between pure arcs) cannot express optima that pay off several terminals independently, and a spanning tree over the gaps overcounts — the matching structure is essential.

## Verification

The sample reproduces (12). The formula was verified against max-flow brute force on 180 random small instances (grids up to 3×3, up to 6 terminals) before implementation, and the compiled solution was re-checked against max-flow on 40 further random instances — 0 mismatches. Worst case (500×500 grid, 50 alternating terminals) runs in 0.65 s.
