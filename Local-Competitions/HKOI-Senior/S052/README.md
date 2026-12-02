# S052 — Land

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S052). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An orthogonal simple polygon (N ≤ 30000 vertices, given in order) is to be split by a vertical line x = K into two parts — either part may be disconnected — of equal total perimeter. Output the smallest such integer K (one is guaranteed to exist).

## Answer

`solution.cpp` (C++20). Sweep the distinct vertex x-coordinates. Inside a strip between consecutive vertex x's, the cross-section S is constant and the left perimeter is linear, L(K) = C + sK with s the number of spanning horizontal edges, so D(K) = L − R = 2(C + sK) − P (the cross-section cancels) is solved directly. On a vertex line, L is computed exactly: vertical edges strictly left, vertical edges on the line whose interior side is west (from the polygon's orientation), left portions of horizontal edges, plus the cut length — the cross-section just left of the line minus the spans of those on-line west-interior edges; symmetrically for the right part. Cross-sections update across a vertex line by +(east-interior length) − (west-interior length). All aggregates are maintained with grouped events in O(N log N).

## Verification

The sample (K = 4, both parts perimeter 16) is reproduced. Random x-monotone orthogonal polygons match a unit-cell brute force over all integer K (118 cases with a solution, covering both vertex-line and in-strip answers, plus translated and reversed-order copies). Two bugs were caught this way and fixed: the strip equation initially subtracted the cross-section twice, and edge orientation was initially read from a partially accumulated signed area instead of the total.
