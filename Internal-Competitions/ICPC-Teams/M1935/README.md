# M1935 Nice Graph

Source: [HKOI Online Judge — M1935](https://judge.hkoi.org/task/M1935) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Decide whether an undirected graph (1 ≤ N, M ≤ 10⁵; self-loops and repeated edges may appear) is "nice": it has exactly one special vertex v, where v is special iff deg(v) ≥ 3, removing v leaves exactly deg(v) components, each component is a simple chain whose one end connects to v and whose other end connects to a simple cycle of size at least 3, and there is no extra edge or vertex.

Samples: a 15-vertex three-arm example → Yes; three triangles attached directly to the centre → No (a cycle may not touch v directly — a chain of at least one edge must intervene, as sample 2's explanation states).

## Answer

[solution.cpp](solution.cpp). Self-loops and parallel edges are rejected outright (they cannot occur in a chain-plus-cycle arm, and the statement's "no extra edge" clause excludes them). A component of G − v is a valid arm iff it is unicyclic with exactly one vertex of degree 1 (the attachment to v), exactly one of degree 3 (where the chain meets the cycle), the rest of degree 2, and cycle length ≥ 3. The special vertex is located from any cycle found by leaf stripping: in a nice graph every cycle has exactly one degree-3 vertex and the rest degree 2, and following that vertex's non-cycle edge along degree-2 chain vertices leads to v; the candidate is then verified directly against the definition (in a nice graph no other vertex can also be special). Verified on both samples, 200 random small graphs and 120 mutations of constructed nice graphs against a brute-force check of the definition over all candidate vertices, plus 60 constructed nice graphs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
