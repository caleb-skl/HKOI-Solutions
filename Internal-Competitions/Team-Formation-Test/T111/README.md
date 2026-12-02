# T111 Mars Exploration

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T111). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An N × N grid (N ≤ 800) has a height per square. For a given K, a spaceship can move between edge-adjacent squares whose heights differ by at most K; moving across a difference of d costs d fuel the first time, while returning to an already-visited square is free. Each spaceship is confined to one connected region. For each of Q ≤ 100,000 queries K, output S = the minimum number of spaceships (= the number of connected components under edges with difference ≤ K) and L = the common fuel capacity needed (= the largest, over components, of the minimum fuel to explore that whole component). Answers can exceed 32 bits. Time limit 4 s, memory 128 MB.

Sample (5 × 5 grid in the statement): K = 1 → "6 3"; K = 10 → "1 39"; K = 2 → "4 9".

## Answer

Exploring a component with revisits free costs exactly the weight of its minimum spanning tree (every first traversal is paid, and a spanning tree's edges are necessary and sufficient). Everything is computed offline: sort all grid edges (≈ 2N(N−1)) by weight, sort the queries by K, and sweep a disjoint-set union adding edges in Kruskal order. Because edges arrive in increasing order, when two components merge the connecting edge belongs to the union's MST, so MST(union) = MST(A) + MST(B) + w and the DSU can maintain each component's MST weight exactly. The component count drops by one per merge, and the maximum component MST weight is non-decreasing as K grows, so a single running maximum gives L for every query.

Validation: the sample reproduces exactly (including the statement's spot values: the upper-left component at K = 1 costs 3, the bottom component at K = 2 costs 9), and 40 randomised small grids with several K each match a per-query brute force (BFS components + per-component Kruskal). Nothing was submitted to the judge; solutions are written and tested locally only.
