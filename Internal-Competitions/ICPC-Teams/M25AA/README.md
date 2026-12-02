# M25AA Kowloon Walled City

Source: [HKOI Online Judge — M25AA](https://judge.hkoi.org/task/M25AA) · Standard I/O · Time limit 1.500 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A connected undirected graph (1 ≤ N, M ≤ 2×10⁵; parallel edges occur — sample 2 uses two distinct 4–5 edges) is given. Output a trail starting at vertex 1 that never reuses an edge and cannot be extended (its final vertex has every incident edge used), with final vertex ≠ 1 — or −1 if no such trail exists. The output is K (the number of vertices, K ≤ M+1) followed by the vertex sequence.

Samples: a 4-cycle → −1 (every maximal trail from 1 is an Euler circuit back to 1); sample 2 → `8 / 1 6 5 4 3 2 5 4`, ending stuck at 4.

## Answer

[solution.cpp](solution.cpp). The end vertex t of any such trail has odd used-degree and all its edges used, so deg(t) is odd — an Eulerian graph (all degrees even) gives −1. For the converse, pick t to be an odd-degree vertex **farthest from 1** (t ≠ 1 is automatic: odd-degree vertices come in pairs and dist(1) = 0). Build a subgraph H consisting of every edge incident to t (the "star") plus a T-join inside G − t for the terminal set S = {x : odd number of t–x edges} △ {1}. The T-join exists component by component: a component C of G − t with an odd-sized S ∩ C would contain an odd-degree vertex farther from 1 than t (the parity of the number of odd-degree vertices in C equals the parity of the number of t–C edges), contradicting the choice of t. Each component's T-join is found on a spanning tree by the leaf-up parity rule. H then has odd-degree set exactly {1, t} and is connected on its edge support, so a Hierholzer Eulerian trail of H from 1 ends at t with every t-edge used — maximal and stuck at t ≠ 1. Verified against exhaustive trail search on all connected simple graphs with n ≤ 5 (766 graphs) and on 400 random multigraphs with parallel edges and loops.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
