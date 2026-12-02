# J241 Watermelon Game

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J241). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Squares of side L drop into a W-wide, infinitely tall box at chosen integer positions x. A fruit falls straight down until its bottom rests on another fruit or the floor. If at any moment during the fall, or at rest, any side of the falling fruit shares a positive-length segment with a side of a same-size fruit, they merge and the game ends. Given the claimed sequence of N drops, decide whether the first merge happens exactly at step N.

## Answer

Simulate the drops. A fruit's resting bottom is the maximum skyline height over its span, maintained with a segment tree (range maximum query, range assign). It merges with a same-size fruit F iff F's top is exactly the resting height and their spans overlap (it lands on F), or F lies in an immediately adjacent column range with its top above the resting bottom (side contact while falling past). Same-size fruits are indexed by left edge (maximum bottom per edge) for the side test and by bottom height (ordered set of left edges) for the support test.

Validation: all four samples reproduce, and 400 random small games agree with a direct geometric simulation. (An early version keyed the side index by L·(W+1) + x without range-checking the neighbour position, letting negative positions alias other fruits' keys — caught by the random tests and fixed.) Nothing was submitted to the judge; solutions are written and tested locally only.
