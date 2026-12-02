# M2111 Marshmallows

Source: [HKOI Online Judge — M2111](https://judge.hkoi.org/task/M2111) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

N chefs stand at distinct cells P_1 < P_2 < … < P_N of a kitchen row of W cells (numbered 1..W). One fork carries a marshmallow, initially held by chef X, raw (Y = 0) or cooked (Y = 1). The endless job is to carry a raw marshmallow from the storage box at cell 1 to the grill at cell W, cook it, bring it back to cell 1 and swap it for a fresh raw one. Only the fork-holder is ever controlled (the statement's hint: this is optimal), and each action takes exactly 1 second:

- **Move**: the holder steps 1 cell left or right, if the target cell is unoccupied.
- **Pass**: the holder gives the fork to a chef in an adjacent cell.
- **Swap**: at cell 1 with a cooked marshmallow, exchange it for a raw one.
- **Cook**: at cell W with a raw marshmallow, cook it.

Played optimally, the fork always heads straight for its current target (cell W while raw, cell 1 while cooked): the holder walks toward the target until reaching it or standing adjacent to the next chef in that direction, then passes, and the receiver continues. Chefs move only while holding the fork, and their order never changes.

Bob asks Q questions: for each time T_i, output the fork's cell and the index of the chef holding it T_i seconds after the start (i.e. after T_i actions).

Input: W N; the N positions P_i; X Y; Q; then the Q times T_i in increasing order. Output: one line per question, `cell holder`.

Constraints: 2 ≤ W ≤ 10^6; 1 ≤ N ≤ min(W, 10^5); 1 ≤ Q ≤ 10^5; 0 ≤ T_1 < … < T_Q ≤ 10^9.

## Sample

Sample 1 — input:
```
8 1
4
1 0
4
2 4 5 6
```
Output:
```
6 1
8 1
8 1
7 1
```
(The single chef walks from cell 4 to the grill, cooks during the 5th second, and heads back.)

Sample 2 — input:
```
8 2
2 5
1 1
5
0 1 2 8 30
```
Output:
```
2 1
1 1
1 1
7 2
4 1
```
(Chef 1 carries the cooked fork to cell 1 and swaps at t = 2, then carries the raw fork right and passes to chef 2 at t = 6 from cell 4; chef 2 reaches cell 7 by t = 8.)

## Answer

[solution.cpp](solution.cpp) — Per-second simulation is hopeless (T_i up to 10^9), but the process has exact period 2W once it gets going. Write g_i = pos[i+1] − pos[i] − 1 for the empty cells between chefs i and i+1, L = pos[1] − 1 and R = W − pos[N]. Consider one full round trip starting just after a Swap, when chef 1 holds a raw fork at cell 1 (so L = 0):

- **Rightward leg.** Chefs act in order 1..N. When chef i starts walking, the chefs before it have only altered gaps to their own left, so chef i's right gap is still the round-trip-start g_i: chef i walks exactly g_i cells and passes; chef N walks R cells to cell W and cooks. The new gaps are L′ = g_1, g′_i = g_{i+1} for i ≤ N−2, g′_{N−1} = R, R′ = 0.
- **Leftward leg.** Symmetrically, chefs act in order N..1 and chef i walks exactly g′_{i−1} cells (chef 1 walks L′). Substituting the primed values shows every gap, L and R return to exactly their round-trip-start values.

So the chef positions at consecutive swaps are identical — from the first swap onward the trajectory is purely periodic. Each leg's walking totals (sum of all gaps) + margin = W − N seconds, plus N−1 passes and one end action (Cook or Swap), giving period 2(W−N) + 2(N−1) + 2 = **2W seconds**, independent of the configuration.

The program therefore simulates event by event — a maximal walk is a single segment, a Pass/Cook/Swap is a 1-second segment — from t = 0 until the first Swap completes at time t_s, then simulates one round trip covering [t_s, t_s + 2W). Segments tile time contiguously, each with a fixed holder and the fork cell moving at velocity −1/0/+1, so each query is answered by binary search, first reducing T ≥ t_s modulo 2W. There are O(N) segments, so the total cost is O((N + Q) log N).

Testing: both samples match exactly. An independent naive per-second simulator (occupancy found by scanning all chefs) agrees with the solution at **every** t in [0, 3000] on 400 randomised small configurations (W ≤ 14, N ≤ 5), at sampled times up to 10^6 on 40 more configurations and up to 10^7 on 6 more (thousands of periods, exercising the cycle reduction), and at every t up to 2×10^4–2.5×10^5 on wide-gap configurations (W = 1000 with 100 chefs; W = 10^5 with one or two chefs). Hand-built edge cases all pass: N = 1, holder starting at cell 1 with a cooked fork (Swap at t = 1), holder at cell W raw or cooked, a fully packed row N = W (pure pass chains), and the rightmost chef holding initially. The maximal case W = 10^6, N = 10^5 evenly spread chefs, Q = 10^5 queries up to 10^9 runs in ~0.1 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
