# T26G4 Mountains

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T26G4). Standard stdin/stdout task, 2.5 s / 256 MB.

## Problem

An N×N grid (1 ≤ N ≤ 10⁹) has M mountains (M ≤ 5×10⁴); mountain i peaks at cell (X_i, Y_i) with height H_i ≤ 10⁶ (cells are 1-indexed). The height of a cell is h(u,v) = max_i max(0, H_i − |X_i−u| − |Y_i−v|). Output any height t minimising Σ_cells |h(cell) − t| — i.e. any median of the multiset of cell heights.

Samples: sample 1 → 1 (the statement prints the costs of t = 0, 1, 2, 3 as 38, 21, 22, 39, minimised at t = 1); sample 2 → 1; sample 3 → 2 (both 1 and 2 are optimal there). The sample inputs are behind the judge login and were not available locally, so the solver is validated against brute force instead (below); the printed sample-1 cost table is consistent with the median rule.

## Answer

Let C(v) = #{cells : h(cell) ≥ v} for v ≥ 1, a non-increasing step function. A value t is optimal iff #{h ≤ t} ≥ N²/2 and #{h ≥ t} ≥ N²/2, so with T = N² the answer is t = v* − 1 where v* is the smallest v with C(v) ≤ ⌊T/2⌋; binary search over v ∈ [1, max H_i + 1] (with a C(1) check first: if C(1) ≤ ⌊T/2⌋ the median is 0). All that is needed is an exact C(v).

For fixed v, the cells with h ≥ v are the grid cells covered by the L1 balls of radius r_i = H_i − v around the peaks with H_i ≥ v. Rotate coordinates: u = x + y, w = x − y. Since |a| + |b| = max(|a+b|, |a−b|) (both squares equal a² + b² + 2|ab|), an L1 ball becomes an axis-aligned square [u_i−r_i, u_i+r_i] × [w_i−r_i, w_i+r_i] in (u, w), and grid cells are exactly the integer points (u, w) of that square with u ≡ w (mod 2) inside the window wlo(u) ≤ w ≤ whi(u), where wlo(u) = 2−u for u ≤ N+1 and u−2N for u ≥ N+1, and whi(u) = u−2 resp. 2N−u.

C(v) is computed by sweeping u over all event points: square u-ends, plus every u where a window line crosses a critical value of a square (A or B+1, and B+2 in phase 2, for the lower line; A−1 or B for the upper line — A, B being the square's w-bounds). Between consecutive events ("slabs") the active squares, the merged covered intervals, and each interval's classification w.r.t. both window lines (fully inside / fully outside / straddling) are constant. A segment tree over compressed w maintains the covered set with, per node, the covered length S1 and the parity balance D = (#even w) − (#odd w); the number of covered points of a row u in any fixed interval set is then (S1 ± D)/2 according to the parity of u.

Per slab the count is full − below − above: "full" counts covered parity points ignoring the window (root S1, D and the numbers of even/odd rows in the slab); "below"/"above" subtract the points outside the window. Intervals lying fully outside contribute through (S1, D) range queries on the segment tree; the at most one interval straddling each window line has a clipped part that grows/shrinks linearly with u and contributes through floor sums (AtCoder-style floor_sum) over the slab's rows, splitting the count by the parity condition w ≡ u (mod 2). Everything is int64/__int128 (counts up to N² = 10¹⁸).

Complexity: O(M log M) preprocessing and O(#slabs · log M) sweep per C(v) evaluation, with #slabs = O(M) after filtering crossings to each square's active u-range; ~20 evaluations for the binary search. Measured on a throttled VM: ~0.28 s CPU for a sparse worst case (N = 10⁹, M = 5×10⁴, answer 0 after the single C(1) evaluation) and ~1.9 s CPU for a dense worst case (N = 10⁶, M = 5×10⁴ peaks of height ≈ 10⁶, median ≈ 987046, verified against the threshold: C(987046) = 500,080,536,728 > T/2 = 500,000,000,000 ≥ C(987047) = 499,999,583,248).

Verified: C(v) compared against brute force for every v on 1019 randomised small cases (N ≤ 30, peaks biased to corners/edges, duplicate peaks, H = 0, N = 1), and the returned t checked to attain the brute-force minimum cost on all of them; the (u, w) geometry (squares + parity + window) was additionally verified against brute force on 300 further cases. Two bugs were found and fixed by this testing: the upper window line's straddle classification changes at τ = B (not only at B+1), and an interval starting exactly at the line as it moves away must be treated as straddling.

---
*Statement summarised from the task page. HKOI task statement licensed under CC BY-SA 4.0.*
