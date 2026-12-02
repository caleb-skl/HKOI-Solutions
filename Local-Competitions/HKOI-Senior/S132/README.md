# S132 — Safe Storage

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S132). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Output an N × N layout with E at (1,1) and S at (N,N) (per the output specification), walls (#) and empty cells (.), whose E–S shortest path lies in [D−1, D+1]. A layout is guaranteed to exist.

## Answer

`solution.cpp` (C++20) builds the open cells as a single induced path, so the shortest distance equals the path length (necessarily even). Design A: serpentine corridors on even rows separated by wall rows, with a final leg; moving the first connector to column m shortens the path by 2(N−1−m), giving every even length from 2N−2 up to N²/2 − N/2 (N even) or (N²−1)/2 (N ≡ 3 mod 4). Design B (N ≡ 0 mod 4, top band): a two-row weave strip (6 cells per 4 columns) over an odd-row serpentine, reaching N²/2 − 2. Known limitation: the single case D = N²/2 with N ≡ 0 (mod 4) yields N²/2 − 2 (two short); longer paths exist (a computer search finds 38 steps for N = 8) but no closed-form construction is known to us.

The page itself is inconsistent: Sample 1's printed grid has BFS distance 16, outside the required [13, 15] for D = 14, and Sample 2 places E and S at the other pair of corners, contradicting the output specification followed here. The stated bound D ≤ 0.5N² is also unattainable in general — for N = 4 the maximum achievable distance is 6 (exhaustive check over all wall subsets), so the guarantee must mean test data stays within what is achievable.

## Verification

BFS-checked exhaustively for all 3 ≤ N ≤ 40 and every D in the feasible range: 9,566 of 9,576 cases land in [D−1, D+1]; the 10 exceptions are exactly the documented D = N²/2, N ≡ 0 (mod 4) cases (including the infeasible N = 4, D = 8).
