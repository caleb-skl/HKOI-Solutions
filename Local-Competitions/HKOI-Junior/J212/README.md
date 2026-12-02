# J212 Paint the Floor

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J212). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Tiles form a triangle: row x has tiles (x, 1)…(x, x), for x = 1…N. P painting actions are applied in order; an action names a colour and a line number, and paints a whole line of tiles in that colour (overwriting previous paint): per the statement's figures, a Red action with line L paints the diagonal x − y = L − 1, a Green action paints the column y = L, and a Blue action paints the row x = N − L + 1. After all actions, Q queries ask for the final colour of individual tiles (W if never painted). N, P, Q ≤ 2×10⁵.

## Answer

Each tile (x, y) lies on exactly one line of each family — red line x − y + 1, green line y, blue line N − x + 1 — so its final colour is determined by the latest of the three lines' last actions. Recording the last action index per line per family answers every query in O(1).

Validation: all three samples reproduce, and 150 random small triangles with random action sequences agree with a tile-by-tile simulation. Nothing was submitted to the judge; solutions are written and tested locally only.
