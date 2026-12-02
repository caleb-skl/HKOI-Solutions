# J101 Numpad

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J101). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A finger starts on key 5 of a numpad (rows 789 / 456 / 123 / 0␣.) and moves one square at a time up/down/left/right; pressing is free. Key 0 occupies two squares and can be pressed from either. Find the minimum number of moves to type the given integer (up to 30 digits).

## Answer

The pad is a complete 4 × 3 grid of squares, so travel between squares costs the Manhattan distance. A short DP over the 12 squares tracks where the finger rests after each digit — the state matters because after pressing 0 the finger may be on either of its two squares, which changes the cost of the next leg.

Validation: both samples reproduce (12 and 8), and 60 random short numbers agree with a breadth-first search over (square, digits typed) with unit moves and free presses. Nothing was submitted to the judge; solutions are written and tested locally only.
