# S254 — Faultline of the Earthquake

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S254 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Cities (r, c) with 1 ≤ c ≤ r ≤ N are joined by roads (r, c)–(r+1, c), (r, c)–(r+1, c+1) and (r, c)–(r, c+1) — a triangular lattice. A faultline is a path that is a shortest path between its endpoints (a geodesic), with at most N cities. M sensors report D_i = the distance from their city to the nearest faultline city. Reconstruct any faultline consistent with all readings (one is guaranteed to exist).

## Answer

Put (u, v) = (r, r − c) and w = c. The lattice distance is the hex distance dist = max(|Δu|, |Δv|, |Δw|): each road changes exactly one of the three coordinates by ±1 in a suitable sense, and the bound is attainable inside the triangle.

Every geodesic has a **dominant axis**: one of u, v, w changes by ±1 at every step while the other two coordinates are monotone. In family coordinates (t, y) — t the dominant coordinate, y the second — the faultline is the graph of a monotone staircase y(t) with steps 0/+1 (the third coordinate is then automatically monotone, and K ≤ N is automatic since t takes distinct values in a range of size N).

For a sensor q_i, the set of path points at distance < D_i from it is, at each column t, an **open interval** (lo_i(t), hi_i(t)) of forbidden y values, where lo_i and hi_i are max/min of a constant and a slope-1 function. The path touches sensor i iff y(t) = lo_i(t) or y(t) = hi_i(t) at some interior column of the window [c_i − D_i, c_i + D_i], or y(t) ∈ [lo_i(t), hi_i(t)] at an edge column (|t − c_i| = D_i, where the dominant-coordinate gap alone makes the distance D_i).

The solver tries the three axis families. For each it first schedules touch points greedily in window-deadline order, checking corridor connectivity between consecutive touches with an interval-set DP (the allowed y-intervals per column), and connects the touches inside the corridor. If that fails, an exact DP over columns — state (y(t), bitmask of touched sensors among those whose windows are open) — is used when at most 16 windows are open simultaneously. Every candidate path is verified against all M readings before being output.

Verified on both samples and on 750 random instances (random faultline from a random family, random sensors, N ≤ 14), where the output was checked to be a genuine geodesic reproducing every reading. Worst-case complexity is exponential in the number of simultaneously open windows beyond the exact-DP cap (the greedy scheduler is then the fallback); moderate instances are fast.
