# J041 Traffic Lights

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J041). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

All traffic lights in the city have just switched from green to red at the same moment. Light i stays green for G_i seconds, then red for R_i seconds, and repeats. How long until all lights next switch from green to red simultaneously?

## Answer

The simultaneous moment is itself a green-to-red switch for every light, so light i next switches green-to-red after one full cycle R_i + G_i, and thereafter at multiples of it. The answer is the least common multiple of all cycle lengths, folded with divide-before-multiply in 64-bit (the statement guarantees it fits in 2³¹).

Validation: the sample reproduces (lcm(10, 20, 80, 150) = 1200), and 40 random instances agree with exact lcm arithmetic. Nothing was submitted to the judge; solutions are written and tested locally only.
