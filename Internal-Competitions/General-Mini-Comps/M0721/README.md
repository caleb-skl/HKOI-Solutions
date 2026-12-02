# M0721 Cube

Source: [HKOI Online Judge — M0721](https://judge.hkoi.org/task/M0721) · Standard I/O · Time limit 5.000 s · Memory limit 256 MB.

## Problem

A 3 × 3 × 3 cube of 0/1 cells must be transformed from an initial state into a final state. Four operations: shift up (the top layer moves to the bottom, the layers cycling), shift front and shift left (analogous: the front slab moves to the back, the left slab moves to the right), and toggle (flip the cells marked in a given toggle cube, a fixed mask). Input is three lines of 27 bits each — initial state, toggle cube, final state — ordered top layer first, within a layer front-to-back then left-to-right. Print the minimum number of operations; the statement guarantees it is at most 31 and that at most 3,000,000 states are reachable within that many operations.

Samples: a case where the initial state XOR the toggle cube equals the final state → `1`; a larger case → `15`.

## Answer

[solution.cpp](solution.cpp). Breadth-first search over the 27-bit state, exactly as the statement's reachability guarantee invites: one visited byte per state (128 MiB), each shift implemented as a few mask operations on the packed state, toggle as XOR with the fixed mask. The statement defines only shift up explicitly ("the top layer into the bottom") and leaves the other two shifts "similar"; the conventions used here — front slab to the back, left slab to the right, toggle mask fixed in space — are confirmed by the second sample, whose answer 15 is reproduced exactly (as is the first sample's 1). Also verified against an independent BFS on 30 random shallow instances (0 mismatches).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
