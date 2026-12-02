# S141 — Dividing the Cities

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S141). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A graph must be properly coloured with 10 colours. The same program runs twice: in Mode A it receives the graph and a valid colouring and outputs a 01-string hint S; in Mode B it receives the same graph and S and must output a valid colouring (not necessarily the same one). Score depends on |S|: 100 if |S| ≤ 4800, 0 if |S| > 12000, else 125 − |S|/120. The page rotates between two variants: N ≤ 100, M ≤ 200 (loads 1–2) and N ≤ 3000, M ≤ 10000 (load 3); statement and samples are identical in both.

## Answer

`solution.cpp` (C++20). Both modes build the same spanning forest from the graph alone (Kruskal over the edges in input order; BFS from each tree's smallest vertex, neighbours ascending). The hint is one mixed-radix number: each tree root contributes its colour in base 10; every other vertex contributes (its colour − parent's colour) mod 10 in base 9 (a proper colouring makes this 1..9). Mode B extracts the digits from the least significant end and propagates colours down the forest, recovering the exact colouring. Length ≈ 3.17(N − components) + 3.32·components bits: full score under the N ≤ 100 variant, about 9500 bits (≈45 points by the stated formula) at N = 3000 — a documented partial score for the large variant.

## Verification

300 random graph/colouring round-trips (Mode A then Mode B) all recover the exact colouring, including the sample graph (16-bit hint). The sample's own 17-bit hint uses a scheme the page does not specify, so it cannot be reproduced; the judge pairs the program with itself, which is what the round-trips verify.
