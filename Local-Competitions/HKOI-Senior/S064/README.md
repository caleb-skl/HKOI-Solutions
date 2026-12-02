# S064 — Tappy Game

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S064). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A Tetris variant on an N-wide, M-tall grid. K tetrominoes ("Tappies") drop one by one, each given by type (7 shapes), rotation (0/90/180/270 clockwise) and leftmost column. Unlike Tetris, a landed Tappy's atoms detach and fall individually. Full rows clear. Print the final grid.

## Answer

`solution.cpp` (C++20). The shapes are taken from the statement's Figure 1, whose coordinates are (x, y) pairs; converted to (row, col) they are: 1: 2×2 square; 2: vertical bar; 3: (0,0),(0,1),(1,1),(2,1); 4: (0,0),(0,1),(1,0),(2,0); 5: (0,1),(1,0),(1,1),(2,0); 6: (0,0),(1,0),(1,1),(2,1); 7: upright T. Cross-checks: type 4 at rotation 90 is a top row of 3 with one atom below the right end (as the sample requires), and type 3 at rotation 270 matches the statement's Figure 4.

Semantics, following the statement's Figure 3 (a landed Tappy's atoms separate and fall into the spaces below them while the existing stack stays put): the piece falls rigidly; then only its own four atoms fall individually (bottom-most first); then all full rows clear simultaneously and the rows above drop rigidly, with no re-settling. Note the sample does not discriminate this from board-wide re-settling — its final state is column-compact under both readings; the Figure-3 reading is implemented and the ambiguity is recorded here.

## Verification

The sample is reproduced exactly. 242 random small games match an independent tick-by-tick simulator of the same semantics (the full-compaction variant produced identical results on all of those random games, so they do not discriminate the two readings either).
