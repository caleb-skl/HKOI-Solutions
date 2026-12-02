# M1411 Hotel Booking

Source: [HKOI Online Judge — M1411](https://judge.hkoi.org/task/M1411) · Standard I/O.

## Problem

n people each have a personal budget b_i; the hotel has m rooms with prices p_j; the group also shares a lottery prize of a dollars. Each person can book at most one room and each room at most one person; a room's price is paid partly from the booker's own budget and partly from the prize, split arbitrarily. Output x, the maximum number of rooms they can book, and y, the minimum total personal budget that must be spent to book x rooms (0 0 if no room can be afforded). (n, m ≤ 10^5 in the current statement; b_i, p_j, a ≤ 10^9.)

## Answer

[solution.cpp](solution.cpp). The samples pin down the model: a matching is feasible iff its total deficit Σ max(0, p − b) over booked pairs is at most a (each person must personally cover at least the part of the price above their budget… and the prize covers the rest), and for a booking with total price P the minimum personal spending is max(0, P − a), since the split is free. For a fixed count x, both the deficit and the total price are minimised by the x cheapest rooms matched against the x largest budgets in the same sorted order (the pair cost max(0, p − b) is Monge, and componentwise-extremal choices dominate). Feasibility is monotone in x, so binary search gives the maximum x; then y = max(0, (sum of the x cheapest prices) − a).

Validated against exhaustive matching enumeration on 150 random small instances (0 mismatches). Samples: → 2 3 and → 3 5. (The judge page rotated between two statement versions during research — n, m ≤ 2000 with b_i ≤ 10^9, and n, m ≤ 10^5 with b_i ≤ 10^4; the solution covers both.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
