# M1531 Unable to connect to the Internet

Source: [HKOI Online Judge — M1531](https://judge.hkoi.org/task/M1531) · Standard I/O.

## Problem

The Chrome offline dinosaur game, formalised. The dinosaur is a point starting at (1, 1), moving right one unit per time unit. Pressing Up (only effective on the ground) starts a jump: it rises one unit per time unit for H − 1 units, reaching height H, then falls symmetrically — a jump lasts L = 2(H − 1) steps, and s steps into the jump the height is 1 + min(s, L − s). Cactus i stands at x_i and covers heights 1..h_i; the dinosaur crashes if it is ever at (x_i, y) with y ≤ h_i. The game ends on reaching x = W (score W) or on crashing (score = last safe x-coordinate). Output the highest achievable score. (N ≤ 10^5, W, H ≤ 10^9.)

## Answer

[solution.cpp](solution.cpp). The answer is W if every cactus can be crossed, and otherwise (first uncrossable cactus position) − 1: a play that reaches that cactus has crossed all previous ones, can always be continued to arrive at x_i − 1, and crashes stepping onto x_i; no play can do better.

Crossability is tracked with the set of jump phases the dinosaur can have at each cactus — a phase s at cactus i is survivable iff h_i ≤ s ≤ L − h_i. The phase set is a union of disjoint intervals. Between cacti the phases shift by the gap length; phases whose jump lands strictly inside the gap make the dinosaur grounded there, and from the grounded interval [g, x − 1] fresh phases [1, x − g] become available at the next cactus (g = earliest landing position). Intersecting with [h, L − h] at each cactus and continuing gives the first uncrossable cactus, if any.

Validated against an exhaustive BFS over (position, phase) states on 600 random small instances (0 mismatches); runs in well under a second on 10^5-cactus instances. Samples: → 26 and → 3.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
