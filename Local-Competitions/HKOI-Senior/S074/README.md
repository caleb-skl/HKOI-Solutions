# S074 — Meet in the Middle

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S074). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

In a maze (up to 100×100) with one entrance E and the COW team at X, the rescue team travels along a shortest E–X path. The COW team backtracks from X toward E but must never risk missing the rescuers. Output the maze with the nearest-to-E position they can safely reach marked '*'.

## Answer

`solution.cpp` (C++20). The safe cells are exactly the **common suffix of all shortest paths**: cells that merely lie on every shortest path are NOT enough — in Sample 2 the paths share a common prefix near E, but X has two shortest-path predecessors, so the team cannot move at all and the '*' stays at X. Algorithm: BFS distances from E; walk back from X, repeatedly moving to the unique neighbour with distance one smaller while it is unique; the end of that chain is the answer. (If the whole path is forced, the chain ends at E and E is marked.)

## Verification

Both samples reproduced — the first implementation (plain dominators in the shortest-path DAG) failed Sample 2, which pins the common-suffix rule. Random small mazes match a brute force that enumerates all shortest paths and takes their maximal common suffix.
