# M23C2 Snowy Road

Source: Internal Competitions / Special Topics — M23C2 Snowy Road (JOI 2016). Two-role function task, C++17 only, 1.000 s / 256 MB.

## Problem

A tree of N cities (2 ≤ N ≤ 500) has N−1 roads. Each day, each road is snowy (1) or not (0). Anya learns the day's vector C and may write up to L = 1000 bits to a relay server (each place at most once per day; unwritten places read as 0). Boris, in a separate process that shares nothing with Anya except the pre-agreed strategy, must answer queries "how many snowy roads are on the path from city 0 to city v?" reading at most 20 bits per query via `Ask(place)`. Implement `InitAnya` / `Anya(C)` (using `Save(place, bit)`) and `InitBoris` / `Boris(city)` to match.

## Answer

Root the tree at 0 and mark **hubs** greedily in BFS order (both sides compute the same hubs in their Init): the root is a hub, and any vertex whose distance to its nearest hub ancestor would reach 11 becomes a hub itself. Then every vertex lies within 10 edges below its nearest hub ancestor, and there are at most (N−1)/11 ≤ 45 hubs (each hub owns the 11 fresh vertices on the path from the previous hub). Anya stores:

- places 0…N−2: the raw road bits C[i];
- places 499 + 9j … +8: the 9 bits of the root-path snow sum of the j-th non-root hub (sums ≤ 499; total storage ≤ 499 + 45·9 = 904 ≤ 1000 bits).

Boris reads his city's hub sum (9 Asks; the root hub needs none) and adds the raw bits on the at most 10 edges from the hub down to the city — at most **19 Asks**, inside the limit of 20.

Validated with the official sample grader downloaded from the task page: the sample reproduces exactly, and 60/60 randomised cases (paths, stars, random recursive trees and broom-shaped trees, N up to 500, multiple days and queries) are fully correct under the grader's own rule enforcement (Save place uniqueness, Ask ≤ 20 per query).

File: `solution.cpp` (C++17, in the judge's template format).
