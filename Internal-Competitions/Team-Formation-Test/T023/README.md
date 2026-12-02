# T023 Game of Life II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T023). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Standard Conway Life (a cell is occupied next step iff it has exactly 3 occupied neighbours, or is occupied with exactly 2) on a 512 × 512 board with a dead border. Given the board at T = 1, output the board that occurs most frequently, breaking ties by earliest occurrence.

**Statement/sample discrepancy (important):** the text says to consider the boards at T = 2, …, 512, but the sample — a single blinker, whose printed output is the horizontal board — only matches counting T = 1, …, 512: over T = 2..512 the vertical board occurs 256 times against the horizontal board's 255, whereas over T = 1..512 they tie 256–256 and the earliest (the horizontal board at T = 1) wins. The program follows the sample and counts T = 1..512.

## Answer

Simulate all 512 boards, hashing each (FNV-1a over the grid) to count occurrences and first-occurrence times, keeping a copy of the current best board. Runs in about 2.4 s of the 20 s limit.

Validation: the blinker input from the sample reproduces the sample output (the input board itself). Nothing was submitted to the judge; solutions are written and tested locally only.
