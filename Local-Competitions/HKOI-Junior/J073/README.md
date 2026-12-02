# J073 Shuttle Bus

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J073). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A shuttle bus loops forever through spots 1…N in order, with capacity C. W_ij passengers wait at spot i to ride to spot j along the forward route; they may wait at their origin for a later loop and may stay on the bus across round-trip boundaries. Find the minimum number of round trips after which everyone has been delivered.

## Answer

For each segment s let D_s be the total number of passengers whose forward arc from origin to destination uses s (computed with a difference array on the doubled route). Those D_s passengers must be spread over the trips with at most C on segment s per trip, so M ≥ ⌈D_s / C⌉ for every s — and this bound is attainable, because the arcs form an interval structure on the unrolled route (a passenger's ride is a contiguous block of segment-slots starting at a copy of their origin), for which the per-segment aggregate bounds are sufficient. The answer is max_s ⌈D_s / C⌉. In the sample the segment loads are 25, 35, 35 at C = 10, giving 4.

Validation: the sample reproduces, and for 50 random small instances an integer-programming model over start-loop assignments confirms the answer is feasible and one fewer trip is not. Nothing was submitted to the judge; solutions are written and tested locally only.
