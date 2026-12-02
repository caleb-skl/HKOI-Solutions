# G261 — Sushi Go

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G261). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Buy A_1 white dish sushi ($10), A_2 red ($12), A_3 black ($27), A_4 noodles ($33) and A_5 ice creams ($18) at minimum cost. Input is seven lines: the five A_i, then the arrival time as "H M", then X Y. A tea set (one white + one noodles) costs $40 and is sold from 14:00 to 16:59 inclusive. Ice cream has a buy-X-get-Y-free promotion (repeated; inactive when Y = 0).

## Answer

`solution.cpp` (C++20). The item groups are independent. Red and black are bought at list price. Each tea set replaces $43 of separate items for $40, so inside the window take s = min(A_1, A_4) sets (and none outside it). For ice cream, paying for p cups yields p + ⌊p/X⌋·Y; the yield is nondecreasing in p, so the cheapest sufficient p is found by binary search (p = A_5 when Y = 0).

Note: a first research pass mis-transcribed this page (tea window "12:00–15:00", A_i up to 10⁹, a one-line input format) and its samples then contradicted the prose; a verbatim re-read with enlarged screenshots established the spec above, under which all five samples follow exactly (12:00 is outside the window; 15:12 and 16:48 are inside).

## Verification

All five samples reproduced (109, 100, 72, 115, 1072). 300 random orders — including the window boundaries 13:59/14:00/16:59/17:00 — match a direct enumeration over set counts and paid ice creams.
