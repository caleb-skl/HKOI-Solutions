# PL22E — Exclusive-or Merging

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22E). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given binary strings S and T (1 ≤ |T| ≤ |S| ≤ 10⁶), repeatedly replace two adjacent characters of S by their XOR (shrinking the string by one). Decide whether T can be obtained.

## Answer

`solution.cpp` (C++17). Merging a whole segment into one character yields the parity of its bits, so T is obtainable iff S can be split into |T| consecutive blocks whose parities are T's characters. Taking each block as short as possible is optimal: if a valid split's block is longer than the shortest block of the same parity, the difference is a parity-0 segment that can be moved into the next block without changing its parity. The greedy therefore matches T left to right with shortest blocks (always leaving at least one character per remaining block); the final block takes the rest of S, and its parity is checked directly. (The simpler necessary conditions — total parity and count of 1s — are not sufficient: S = `10`, T = `01` satisfies both but is impossible, and the greedy correctly rejects it.)

## Verification

Both samples reproduce. Checked exhaustively against BFS reachability for all S with |S| ≤ 6 and all valid T (10,668 cases) — 0 mismatches.
