# PL19B — Blokus Duo

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19B). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given a 14 × 14 Blokus Duo end position that is guaranteed to be valid (both players placed at least one piece), output any sequence of moves that recreates it from the empty board. Purple moves first and must cover (5, 5); Orange must cover (10, 10). Every later piece must lie on empty cells, touch at least one corner of an existing piece of the same colour, and touch no edge of any piece of the same colour. A player who surrenders (even by mistake) makes no more moves. A move is output as: colour, number of cells, then the cells' (row, column) pairs.

## Answer

`solution.cpp` (C++17). Two pieces of the same colour never share an edge in a legal position, so the edge-connected components of each colour in the final board are exactly the pieces that were placed (each is a free polyomino of at most 5 cells, hence one of the 21 Blokus pieces). Order each colour's pieces by BFS over the corner-adjacency graph — pieces are adjacent when a cell of one is diagonally next to a cell of the other — starting from the piece covering the colour's start cell. Every later piece in this order touches a corner of an earlier same-colour piece (the graph is connected for a valid position, since the original game built it one corner-touching piece at a time), and the no-edge rule is automatic. Interleave the two orders P, O, P, O, …; when one colour runs out it has surrendered and the other's remaining pieces follow consecutively.

## Verification

The sample position is recreated with a sequence that a strict independent checker confirms move by move (start cells, alternation/surrender pattern, corner and edge rules, exact final board). The solver was also tested on 32 randomly simulated legal games (random piece placements with occasional early surrenders): every produced sequence passed the same checker.
