# M24A2 Mineral Deposits

Source: Internal Competitions / Special Topics — M24A2 Mineral Deposits (BOI 2023). Interactive, standard I/O, 2.000 s / 1024 MB.

## Problem

`k` deposits are hidden at distinct integer points of `[-b, b]²` (`1 ≤ b ≤ 10⁸`, `1 ≤ k ≤ 20`). In each of at most `w` waves (`2 ≤ w ≤ 10⁴`) you may print `? s1 t1 … sd td` (`d ≤ 2000` probes per wave, coordinates within `±10⁸`, at most `2·10⁴` probes in total) and receive the `k·d` Manhattan distances from the probes to the deposits as one sorted line — the distances cannot be attributed to individual probes or deposits. Finish with `! x1 y1 … xk yk`. The statement prints no flush instruction; the solution flushes after every wave anyway.

Sample (b = 4, k = 2, w = 10; deposits (1, 2), (−3, −2)): `? -4 -3 -1 0 2 -1` → `2 4 4 4 6 10`; `? 1 2 0 -2` → `0 3 5 8`; `! 1 2 -3 -2`.

## Answer

Rotate coordinates: `u = x + y`, `v = x − y`. Manhattan distance is the L∞ distance in `(u, v)`, since `{|du|, |dv|} = {|dx| + |dy|, ||dx| − |dy||}`.

- **Wave 1** probes `(10⁸, 10⁸)`, whose distance to `(x, y)` is `2·10⁸ − u`: the response is the multiset `U` of u-coordinates. When the distance bands stay disjoint, two more probes join the wave: the origin (statistic `|x| + |y| = max(|u|, |v|)`) and `(10⁸, −5·10⁷)`, whose distance `max(5·10⁷ − u, 15·10⁷ − v)` depends on the *pairing* of u and v, not just on the separate multisets.
- **Wave 2** probes `(10⁸, −10⁸)` for the multiset `V` of v-coordinates, plus, greedily while bands stay disjoint and inside the probe square: `(10⁸, 5·10⁷)` (statistic `max(15·10⁷ − u, 5·10⁷ − v)`, also pairing-sensitive), one bounded probe inside the square, `(C, 0)` with `C = 6b + 2` (distance `C − min(u, v)`), and `(0, D)` with `D = 10b + 4` (distance `D − min(u, −v)`).
- **Matching search**: backtracking over bijections `U → V`, keeping only pairs with `u ≡ v (mod 2)` whose point `(x, y) = ((u+v)/2, (u−v)/2)` lies in `[-b, b]²` (this feasibility cut is essential — without it the search returns points outside the square), pruned by every collected statistic.
- **Extra waves**: ambiguity between matchings comes from `(u, v)`-rectangles — corners `(u1, v1), (u2, v2)` versus `(u1, v2), (u2, v1)`. For such a rectangle the distance pair to *any* probe derived from candidate points coincides between the two configurations (verified directly: the unions are identical), so candidate-point probes alone can never separate them. Each extra wave therefore also probes points strictly inside every disputed rectangle (rows disputed by any pair of up to 6 found matchings), at asymmetric fractions of the gaps and at offsets scaled by the *smaller* gap — the latter is what separates very flat rectangles, where one gap dominates every distance. The wave's merged response is added as a union-multiset constraint and the search repeated.

Verified locally with a mock interactor implementing the page's protocol: the sample passes, and on 200 random instances (`b` from 1 to 10⁸, `k` up to 20, `w ∈ {2, 3, 5, 10}`) 162 pass — every failure is a `w = 2` instance, where no third wave exists and the collected statistics can have several consistent matchings (for large `b` only `U` and `V` fit the band space at all); the solution then outputs the first consistent matching. All `w ≥ 3` instances in the suite pass, typically in 3 waves.

File: `solution.cpp` (C++20).
