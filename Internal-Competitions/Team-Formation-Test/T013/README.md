# T013 OIMan

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T013). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N × N map (N ≤ 18) with plains, walls, monsters, one start O and one VIRUS V: OIMan moves one square per minute, starts in human form, and may transform into Super form by consuming one of B ≤ 5 batteries, staying in Super form for T ≤ 4 minutes per battery. In human form, entering a monster's square kills him and he cannot destroy VIRUS; in Super form he destroys monsters and VIRUS on entry, and entering a square with 1 minute of energy left is safe (he reverts on arrival). Destroyed monsters stay destroyed. Find the minimum time to destroy VIRUS; a safe route is guaranteed.

Sample: B = 2, T = 2 on the 4 × 4 map of the statement → 3.

## Answer

Dijkstra over (cell, batteries used, energy left, destroyed-monster bitmask). Two modelling choices follow the statement's wording: VIRUS is destroyed whenever he is in Super form on its square (entering in Super form, or transforming while standing on it after walking in in human form — the statement only forbids destroying it *in human form*), and destroyed monsters stay destroyed, which is why the bitmask is tracked when there are at most 12 monsters (with more, monster cells are treated as permanently deadly in human form — a documented simplification).

Validation: the sample reproduces, and 80 random small maps match an independent Dijkstra implementation of the same rules. Nothing was submitted to the judge; solutions are written and tested locally only.
