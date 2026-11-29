# M2351 Circle Yeet

Source: [HKOI Online Judge — M2351](https://judge.hkoi.org/task/M2351) · Function task (C++17 only): implement `circle_yeet(N, S, T, L)`, returning `std::vector<std::pair<double, double>>` — the list of intermediate points of a sequence of approved passes taking the ball from S to T. Time limit 1.000 s, memory 256 MB.

## Problem

N players stand at distinct points on the unit circle, pairwise at least 1.8° apart. A pass from A to B is executed iff at least ⌈N/2⌉ players vote for it; the player at X votes for A→B iff dist(X, B) ≤ dist(X, A). Find any sequence of at most 1.5×10⁶ passes (i.e. return at most 1.5×10⁶ − 1 intermediate points, all coordinates within [−1000, 1000]) taking the ball from S to T. A solution is guaranteed to exist.

Constraints: 2 ≤ N ≤ 200; S, T coordinates in [−300, 300]. Equality tolerance: |a − b| / max(1, max(|a|, |b|)) ≤ 10⁻⁶ counts as equal.

## Sample

```
circle_yeet(2, (0, 0), (6, 0), [(1, 0), (-1, 0)])
    = [(1, 1), (-1, 2), (3, 2), (-3, -3)]   (one valid answer)
```

With N = 2 each pass needs only 1 vote: S→P₁ keeps L₀'s distance equal, P₁→P₂ decreases L₁'s distance, and so on.

## Answer

[solution.cpp](solution.cpp) — Writing a pass as B = A + h·d with d a unit vector, player X approves iff (X − A)·d ≥ h/2. Hence, with q(d) the ⌈N/2⌉-th largest projection X·d over all players, the pass is executed iff h ≤ 2·(q(d) − A·d): the ⌈N/2⌉-th most favourable player is the pivotal voter, and q(d) depends only on the direction, so it is precomputed once on a 720-direction fan.

The key consequence is a *trampoline*: once |A| ≥ |T| + 2.5, every player satisfies dist(X, T) ≤ |T| + 1 ≤ |A| − 1 ≤ dist(X, A), so the single pass A→T is unanimous. The problem becomes reaching such an A. A full-length jump along d changes the squared radius by |B|² − |A|² = 4·q(d)·(q(d) − A·d), so radius is gained by jumping back across the circle along directions with q(d) > 0. Jump lengths are the maximum minus a tiny *absolute* slack (0.01): the gain parabola 2hu + h² has slope ≈ 2|A| near its right end, so a relative safety factor would destroy the gain of long jumps, while an absolute slack still leaves the pivotal voter a strict margin.

Three attempts, in order:

1. **Greedy gain** — repeatedly take the jump maximising the radius gain (fan plus exact inward/outward/tangent/toward-target directions, locally refined), with a stagnation guard (no |A|² growth within 400 jumps ⇒ a burst of deepest-margin jumps). This already settles most configurations; for even N some axis splits the players evenly and ping-ponging across it gains steadily.
2. **Beam-search gain** — for odd N, q(−d) = −q(d), so a jump and its reverse nearly cancel and gaining needs an *orbit*: lunge inward at a favourable angle, crawl tangentially, flip back with a radius-losing escape jump, crawl, lunge again. A beam search over jump sequences, keeping the largest-radius point per 6° polar bucket (parent-pointer paths), preserves exactly the angular diversity such orbits need.
3. **Greedy walk** — fan endpoints minimising the distance to T, deepest-margin escapes, and a tangential endgame: the last pass into T is made along the tangent at T, which at least one side always approves (from T ± s·t̂ with s ≥ 2 the perpendicular bisector leaves every player on T's side).

Testing: a local harness checks every pass of the returned sequence with exact arithmetic (approve iff dist(X, B) ≤ dist(X, A) + 10⁻⁹, requiring ≥ ⌈N/2⌉), plus the point-count and coordinate bounds. It passes the statement example and 868 randomised tests: two seeds × N ∈ {2, 3, 4, 5, 10, 50, 100, 200} with players generated at ≥ 1.8° separation and S, T uniform in [−300, 300]² (including S or T inside the circle and S = T), exact regular player grids at several rotations, corner-to-corner and origin targets, and players clustered in a 120° arc. Maximum points used over all tests: 28,581 (the near-regular N = 200 grid, where q(d) ≈ 0.016 in every direction and ~12,600 ping-pong jumps are needed), far under the 1.5×10⁶ budget.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
