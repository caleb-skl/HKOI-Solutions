# S113 — Gravity Game

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S113). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N × M grid of obstacles (#) and open cells (.), a man is pushed K times in given directions (N/S/E/W); each push slides him until the cell ahead is an obstacle or outside the map. Output the total distance moved. The start (X, Y) is 1-based row and column.

## Answer

`solution.cpp` (C++20) precomputes the sorted obstacle columns of every row and obstacle rows of every column; each push is then a binary search for the next obstacle, O(log) per push regardless of slide length.

## Verification

The sample gives 7. 209 random small grids match a naive cell-by-cell simulation.
