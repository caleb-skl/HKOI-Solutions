# J232 Move Pads

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J232). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N × M grid (up to 2000 × 2000) of move pads (U/D/L/R), stone floors (.) and ice floors (#), a player starting on a pad is moved step by step: a pad pushes them one cell in its direction, and ice preserves the direction, sliding them until they reach a non-ice cell. They either stop on a stone cell or move forever. Count the distinct stone cells that at least one pad start can end on.

## Answer

A slide is a straight ray that always ends at the first non-ice cell (the border is all stone), resolved by binary search in per-row and per-column lists of non-ice cells. Each pad cell therefore has a single deterministic successor — a stone cell or another pad cell — forming a functional graph. Terminals are resolved for all pad cells with an iterative three-colour walk; starts whose paths enter a cycle contribute nothing, and the distinct terminal stone cells are counted.

Validation: all four samples reproduce, and 200 random small grids agree with a per-start simulation with loop detection. Nothing was submitted to the judge; solutions are written and tested locally only.
