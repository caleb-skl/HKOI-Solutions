# NP1502 掃雷遊戲 (Minesweeper)

Source: CSP-JS-and-NOIP group, NP1502. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1502 — file I/O: `mine.in` / `mine.out`. Limits: 1 s, 128 MB.

## Problem

Given an $n \times m$ board ($n, m \le 100$) where `*` marks a mine and `?` an empty cell, output the board with every `?` replaced by the number of mines among its eight neighbouring cells (horizontal, vertical and diagonal); mines stay `*`.

Samples: `*?? / ??? / ?*?` becomes `*10 / 221 / 1*1`, and `?*? / *??` becomes `2*1 / *21`.

## Answer

For each non-mine cell, count the mines in the surrounding $3 \times 3$ block (clipped at the borders) and print the digit.

Verification: both samples reproduce.
