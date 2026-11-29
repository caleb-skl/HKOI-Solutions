# N1412 - 魔法森林 (Magic Forest)

Source: HKOI Judge — NOI 2014 (External Competitions / NOI). Time limit 3.000 s; memory limit 512 MB.

## Problem

An undirected graph has edges with two values a_i, b_i. A route from vertex 1 to vertex n is feasible with resources (A, B) iff every edge on it has a_i ≤ A and b_i ≤ B, so a route costs max a + max b over its edges. Output the minimum possible A + B, or −1 if n is unreachable. n up to 50,000; m up to 100,000; multiple edges and self-loops allowed.

## Samples

The 4-vertex, 5-edge sample → `32` (best route 1→3→2→4 with maxima 17 + 15). A disconnected sample → `−1`.

## Answer

See `solution.py`: exact bicriteria label setting — each vertex keeps a Pareto frontier of (A, B) labels; extending a label over an edge takes componentwise maxima; dominated labels are discarded (safe, since any continuation of a dominated label is matched by the dominating one). A priority queue ordered by A + B settles the target's best label first. Verified on both samples and against a threshold-enumeration brute force on random small graphs.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
