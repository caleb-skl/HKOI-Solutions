# S034 — Largest Continuous Region

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S034). Time limit 1.000 s, memory 8 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An M×N greyscale image (M, N ≤ 100, values 0–200) and a critical value gcritical. Clicking a reference point q selects the "continuous region" of pixels similar to q (|value − g(q)| ≤ gcritical). Given a point pgiven, find the reference point whose selected region contains pgiven and is as large as possible; output the reference point (smallest row, then smallest column, on ties) and the region size.

## Answer

`solution.cpp` (C++20). The region is the **connected component** of q within the similar set — the statement's figure pins this reading: its best region has size 66, while 67 pixels are merely in range (one is isolated). Adjacency is never defined; 4-directional connectivity is used (the figure's example gives 66 under both 4- and 8-connectivity, and its shading is in fact inconsistent with either at two cells). The region depends only on the reference value v, so for each distinct value v with |v − g(pgiven)| ≤ gcritical the solver takes pgiven's component in S_v = {p : |g(p) − v| ≤ gcritical}; a component is a genuine candidate only if it contains a cell of value v (the reference point itself), and the tie-break ranges over those value-v cells.

## Verification

The sample ("1 5 66") is reproduced. 300 random images match a per-cell BFS brute force. Two bugs were caught this way and fixed: the tie-break initially picked the smallest cell of the component regardless of its value, and a component containing no value-v cell was initially recorded as a candidate.
