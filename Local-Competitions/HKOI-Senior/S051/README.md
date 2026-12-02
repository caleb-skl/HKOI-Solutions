# S051 — Symbolic Links

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S051). Time limit 10.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N files; M symbolic links a → b (each file links to at most one other). For each query file, output the file it ultimately opens by following links, or "Error" if the chain loops forever.

## Answer

`solution.cpp` (C++20). The links form a functional graph. Every node is resolved once with memoised walks: a walk ends at a file with no outgoing link (that file is the answer for the whole walk), at an already-resolved node (inherit its answer), or at a node of the current walk (a cycle — every node on the walk, including those merely leading into the cycle, resolves to "Error"). Total O(N + Q).

## Verification

The sample is reproduced. 200 random instances (including self-loops and cycles) match a naive per-query walk with a visited set.
