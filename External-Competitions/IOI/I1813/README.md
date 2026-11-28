# I1813 — Werewolf

Source: https://judge.hkoi.org/task/I1813 · Time limit: 2.000 s · Memory limit: 1024 MB · Languages on the judge: C++20 only

## Problem

There is a country with N cities, numbered 0 to N−1, and M undirected roads; each road connects two different cities, any pair of cities is connected by at most one road, and the country is connected. A werewolf starts the day as a human at city S and wants to reach city E as a wolf. It can transform from human to wolf at any time during the day, but only once. In human form it can only visit cities with numbers greater than or equal to L; in wolf form only cities with numbers less than or equal to R. It may transform at a city only if that city can be visited in both forms (L ≤ city ≤ R). Determine whether the werewolf can reach E.

## Implementation

Implement one function: `bool check_validity(int N, int X[], int Y[], int S, int E, int L, int R)`, where X and Y are arrays of length M and the i-th road connects cities X[i] and Y[i]. Return true if the werewolf can reach E, false otherwise. The grader calls check_validity exactly once per test case. (Note the signature has no M parameter; the array length is the grader's business.)

## Samples

The sample grader makes these calls (same X, Y in all three):
`X = [0, 1, 1, 3, 4, 5, 1, 2]`, `Y = [5, 2, 3, 4, 3, 2, 1, 0]`, N = 6.
1. `check_validity(6, X, Y, 4, 2, 1, 2)` → true (go 4 → 3 → 1 as a human, transform at 1, then 1 → 2 as a wolf).
2. `check_validity(6, X, Y, 4, 2, 2, 2)` → false.
3. `check_validity(6, X, Y, 5, 4, 3, 4)` → false.

## Constraints

1 ≤ N ≤ 200000; 0 ≤ M ≤ 400000; 0 ≤ S, E ≤ N−1; 0 ≤ L ≤ R ≤ N−1; 0 ≤ X[i], Y[i] ≤ N−1; X[i] ≠ Y[i]; the graph is connected. Subtasks: (1) 5 pts, N ≤ 100; (2) 7 pts, N ≤ 1000, M ≤ 2000; (3) 13 pts, the roads form a line (X[i] = i, Y[i] = i + 1); (4) 20 pts, L = 0; (5) 26 pts, N ≤ 50000; (6) 29 pts, no additional constraints.

## Notes

Because the grader calls the function only once per test case, the archived program answers directly: compute the cities reachable from S using only cities ≥ L, the cities reachable from E using only cities ≤ R, and check whether the two sets share a city in [L, R] — an O(N + M) computation. One page quirk: the language restriction says C++20 only, while the sample-grader table on the same page says "Compile C++17". The page's footer: "Copyright IOI 2018 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2018 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
