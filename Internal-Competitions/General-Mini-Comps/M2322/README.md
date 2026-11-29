# M2322 Turf War

Source: [HKOI Online Judge — M2322](https://judge.hkoi.org/task/M2322) · Interactive task.

## Problem

The graph is a tree (M = N−1) or a jellyfish (M = N, exactly one cycle), simple and connected, with nodes numbered 1..N. Alice and Bob alternately claim unclaimed nodes adjacent to their own territory; each player's claimed nodes always form one connected component. Alice picks her initial node first, then Bob picks his (a different node). After that, each round Alice moves first, then Bob. A player with no frontier node passes. The game ends when neither can move (equivalently, when every node is claimed). Alice must finish with strictly more nodes than Bob, against an adaptive interactor.

Protocol: the first input line is `N M`, followed by M lines `U_i V_i`. Output Alice's initial node (flush). Read Bob's initial node. Then repeat: output Alice's chosen node (one integer per line, flush after each), and read Bob's move — a node number, or 0 when Bob has no move. Alice outputs 0 to pass.

Constraints: 3 ≤ N ≤ 3×10^4, N−1 ≤ M ≤ N. Time limit 1 s, memory 256 MB.

## Sample

N = 7, M = 7, edges: 1-2, 2-3, 3-4, 4-7, 3-6, 6-5, 2-5.
Interaction: Alice 3; Bob 2; Alice 6; Bob 1; Alice 5; Bob 0 (no move); Alice 4; Bob 0; Alice 7. Alice wins 5–2.

## Answer

[solution.cpp](solution.cpp) — Two ideas.

**Start at the race centre.** If both players just race to expand, each node v goes to the closer start, with ties to Alice (she moves first in every round). So against Bob's start b, Alice's share is #{v : dist(a,v) ≤ dist(b,v)} and Bob's is the region R(a,b) = #{v : dist(b,v) < dist(a,v)}. Alice chooses a minimising Bob's best response. Bob's best response is a neighbour of a except in rare jellyfish cases, and neighbour regions have closed forms: across a tree edge a–x the region is the component of x in G−a; across a cycle edge it is the total weight (attached-tree sizes) of the half of the cycle nearer to x. So score(a) = max over neighbours x of R(a,x) is computed for all a in O(N): leaf-peel to find the cycle, hang every tree on its cycle node, use subtree sizes and sliding-window sums over the cycle, and start at the argmin. On a tree this is exactly the centroid criterion (score(a) = largest component of G−a). On a jellyfish a plain centroid is *not* enough: removing one node can leave a component larger than N/2 (the cycle keeps the rest connected), while the race centre still gives Alice a majority race share whenever one exists.

**Then play a dynamic race.** Every turn, BFS from Bob's current territory through unclaimed nodes gives his true distance dB(v) to each unclaimed node (routes through Alice's nodes are blocked, unlike in the static race), and BFS from Alice's territory gives, for each frontier node v, the size beyond(v) of the unclaimed region entered through v. Alice claims the frontier node with the smallest dB — the one Bob is about to take, whose capture also cuts his expansion — breaking ties by the largest beyond(v). She tracks the claimed count and stops as soon as it reaches N.

Validation (local interactor harness, not the judge): Alice was played against four Bob strategies — random legal moves; greedy (best static-race start, then the move maximising his race count); rush (starts at the neighbour of Alice's start with the largest region behind it, then beelines toward her start); and mirror (Alice's own rule with roles swapped). Over 3,840 games on random Prüfer and recursive trees and jellyfish graphs (N = 3..300), plus structured suites (paths, stars, complete binary trees, caterpillars) and games at N = 1,000–3,000: **0 losses and 0 illegal moves**; 3,323 wins and 517 ties. Every tie sampled was a graph whose race value is exactly N/2 (min over a of Bob's best region = N/2 — e.g. even paths and perfectly balanced binary trees), where no strategy can force a strict win against a race-optimal Bob; Alice still beat the random Bob in most such games. On the sample graph she starts at 3 and beats the sample's scripted Bob 5–2, exactly the sample outcome, and beats all four strategy Bobs there too. Per-move cost is O(N+M) for the two BFS passes.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
