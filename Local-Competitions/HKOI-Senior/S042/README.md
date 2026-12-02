# S042 — Teacher's Problem

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S042). Time limit 2.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Each student i lists the students who tease them; i can only receive a reward before all of their teasers have received theirs — i.e. i must come before every teaser of i. Output any valid order of the N students (2 ≤ N ≤ 100), or "No Solution" if none exists.

## Answer

`solution.cpp` (C++20). Topological sort (Kahn's algorithm) of the "i before teaser" graph; if fewer than N students can be ordered, a cycle exists and the answer is "No Solution".

## Verification

Both samples reproduced (the Kahn queue in index order yields the sample's exact order 1 4 2 3 5). 200 random graphs: every emitted order is verified to satisfy all constraints, and "No Solution" is emitted exactly for cyclic graphs (checked by an independent DFS colouring).
