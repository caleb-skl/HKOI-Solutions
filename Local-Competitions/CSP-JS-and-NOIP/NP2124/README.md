# NP2124 — 棋局 (Chessboard)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2124). Time limit 4.000 s, memory 512 MB. File I/O: read from chess.in, write to chess.out. (The problem statement is © China Computer Federation.)

## Problem

On an n × m board (n·m ≤ 2×10⁵) every grid edge has a state 0–3. Pieces (colour, level) are placed one at a time on empty intersections, q ≤ 10⁵ placements per test case. After each placement, count the distinct intersections the new piece could move to in one move: all edges of a move share one state — state 1: a single step; state 2: any number of edges in a straight line; state 3: any number of edges with turns. Intermediate intersections must be empty; the destination may hold an enemy piece of level at most the mover's (a capture, which ends the move).

## Answer

`solution.cpp` (C++17). The three state types are counted as a union:

- **Forward pass** (placements in order): state-1 destinations are checked directly. For state 2, the maximal straight runs of state-2 edges are precomputed; an ordered set of occupied positions per run gives the nearest blocker in each direction, hence the empty ray segments and any capture candidate.
- **Reverse pass** (placements undone): un-placing only ever adds empty cells, so a DSU maintains the state-3 components of the empty graph. Each component stores its occupied boundary cells in a log-structured sorted store keyed by (colour, level), giving capture counts by level threshold, and its member cells indexed by row and column, so the part of each state-2 ray segment already inside the component can be subtracted (the union correction). State-1 destinations and state-2 capture candidates are likewise deduplicated against the component.

## Verification

Both samples reproduce (all 12 outputs). Checked against a direct move simulator on 400 random small boards and 12 medium boards (up to 12×12, all edge states) — 0 mismatches. Performance: a maximal board (500×400, q = 10⁵) runs in ~1 s with all edges state 3, and faster for mixed, all-state-2, or checkerboard patterns.
