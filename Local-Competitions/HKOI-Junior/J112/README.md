# J112 Housekeeper

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J112). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N rooms are non-overlapping segments on a line, given left to right. Two rooms are neighbours if they share an end-point. Place all M housekeepers in distinct rooms to maximise the number of guests, where a guest's room must neighbour at least one housekeeper's room and each room holds at most one person.

## Answer

Neighbouring only ever links consecutive rooms that touch, so the rooms split into paths. On a path of length L, h ≥ 1 housekeepers cover at most min(L, 3h) rooms (themselves plus their neighbours), so the guest count is g(L, h) = min(L − h, 2h), with g(L, 0) = 0. This g is concave in h, so handing the housekeepers out one at a time to the path with the largest marginal gain (a max-heap) is optimal — including the forced placements with zero or negative gain once every useful slot is taken (isolated rooms absorb spare housekeepers for free).

Validation: the sample reproduces, and 120 random small room layouts agree with a brute-force search over all housekeeper placements. Nothing was submitted to the judge; solutions are written and tested locally only.
