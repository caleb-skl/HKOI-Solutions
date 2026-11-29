# N1811 - 歸程 (The Journey Home)

Source: HKOI Judge — NOI 2018 (External Competitions / NOI). Time limit 4.000 s (one served version says 2.000 s — see the note); memory limit 512 MB. The page names files return.in / return.out; the archived program uses stdin/stdout as usual for this judge.

## Problem

An undirected graph has edges with length l and altitude a; home is node 1. On each of Q days Yazid starts at node v with water level p. Edges with a ≤ p are flooded: his car cannot cross them, but he may park the car at any reached node and walk the rest of the way (walking may use any edge and costs its length). Minimise the total walked length for each day. Days may be encoded online: v = (v0 + K·lastans − 1) mod n + 1 and p = (p0 + K·lastans) mod (S + 1), where lastans is the previous day's answer. n up to 2·10^5, m up to 4·10^5, Q up to 4·10^5 per test case.

## Samples

Sample 1 (path graph 1–2–3–4, K=0) → `0 50 200 50 150`. Sample 2 (forced online) → `0 2 3 1` under the decoding rules.

Note: the judge serves two versions of this page. One version's sample 2 output (`3 2 2 0`) contradicts its own decoding rules — day 1 decodes to v=5, p=1, from where node 1 is reachable by car, so the answer must be 0. The self-consistent version (also giving the 4.000 s limit) is archived here.

## Answer

See `solution.py`: one Dijkstra from node 1 over lengths gives every node's all-walking distance d. Driving at level p reaches exactly one component of the graph of edges with a > p, and the answer is the minimum d in it. A Kruskal reconstruction tree over edges sorted by decreasing a (maximum-spanning-forest merges) stores each merge's altitude and the minimum d below it; binary lifting raises v to the highest ancestor whose merge altitude still exceeds p. Verified on both samples and against brute force on random small graphs, for both K=0 and K=1.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
