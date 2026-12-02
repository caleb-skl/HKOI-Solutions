# NP2324 — 天天愛打卡 (run)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2324). Time limit 2.000 s, memory 512 MB. File I/O: read from run.in, write to run.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Over n days (n ≤ 10⁹) you may run or rest each day; running costs d energy, and you may never run more than k consecutive days. Each of m ≤ 10⁵ challenges (x_i, y_i, v_i) pays v_i if all of days x_i − y_i + 1 … x_i are run days. Maximise the final energy. The file holds t ≤ 10 test cases; the answer for each case is printed on its own line (the statement's output section just says "one integer"; per-case lines are the only sensible reading for multi-case input).

Sample: n = 3, m = 2, k = 2, d = 1, challenges (2, 2, 4), (3, 2, 3) → 2.

## Answer

`solution.cpp` (C++17). Compress the timeline at all l_i = x_i − y_i + 1 and r_i + 1 = x_i + 1 boundaries. Inside an elementary segment no challenge starts or ends, so an optimal schedule runs every segment either fully or not at all: resting the run days of a partially run segment loses no reward (any challenge containing it was already unsatisfied), saves cost, and cannot break the k-consecutive rule.

DP over segments: G[t] = best profit on the first t segments. A block of consecutive fully run segments (s..e) of total length ≤ k collects exactly the challenges contained in it, giving value G[s−2] + W(s, e) − d·(prefLen[e] − prefLen[s−1]) with W(s, e) = Σ v_i over challenges with L_i ≥ s, R_i ≤ e. Sweeping e, a lazy segment tree over s maintains base(s) + W(s, e): challenges ending at e add v_i to all s ≤ L_i, and segments longer than k are forced rests that deactivate all block starts up to them. O((m + S) log S) per case with S ≤ 2m + 1 segments.

## Verification

Sample reproduces (2). 80 random small instances (n ≤ 10) against brute-force enumeration of all run/rest patterns: 0 mismatches.
