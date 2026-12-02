# NP2024 — 微信步數 (WeChat Steps)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP2024). Time limit 1.000 s, memory limit 512 MB. (The problem statement is © China Computer Federation.)

## Problem

A field is a `k`-dimensional box: a position `(a_1, …, a_k)` satisfies `1 ≤ a_i ≤ w_i`. Xiao C starts once from **every** one of the `P = w_1 × … × w_k` positions. Each day he follows the same route of `n` steps — step `i` moves coordinate `c_i` by `d_i ∈ {−1, +1}` — repeating the route from the top until he first steps outside the field. The task is the total number of steps over all `P` starting positions, modulo `1,000,000,007`; if some starting position never leaves the field, output `−1`.

Constraints: `1 ≤ n ≤ 5×10⁵`, `1 ≤ k ≤ 10`, `1 ≤ w_i ≤ 10⁹`.

Input is read from `walk.in`: the first line gives `n k`; the second line gives `w_1 … w_k`; then `n` lines give `c_i d_i`. Output goes to `walk.out`.

### Samples

Input:

```
3 2
3 3
1 1
2 -1
1 1
```

Output: `21` (the nine starting positions take 2, 4, 4, 2, 3, 3, 1, 1, 1 steps).

Input:

```
5 4
6 8 6 5
3 1
2 1
1 1
2 1
2 -1
```

Output: `10265`.

## Answer

`solution.cpp` (C++17, file I/O via `freopen` on `walk.in` / `walk.out`).

The dimensions evolve independently. For dimension `j`, let `p_j(t)` be its walk (prefix sums of the steps that move `j`) and `R_j(t) = max p_j − min p_j` over `[0, t]`. A start coordinate in dimension `j` survives `t` steps iff it lies in an interval of length `cnt_j(t) = max(0, w_j − R_j(t))`. A combined start survives `t` steps iff every coordinate does, so the answer is `Σ_{t≥0} Π_j cnt_j(t)`.

The walk is `n`-periodic; write `t = qn + s`. The `q = 0` terms are maintained directly (the product is updated incrementally, tracking zero factors and modular inverses). For `q ≥ 1`, with `Δ_j` the per-period drift of dimension `j`, one has `cnt_j(qn + s) = max(0, L_j(s) − (q−1)|Δ_j|)`, where `L_j(s) = cnt_j(n + s)` is computed from the period's prefix extremes. For fixed `s` the product over `j` is a polynomial in `q' = q−1` of degree `D* = #{j : Δ_j ≠ 0} ≤ 10`, positive exactly for `q' < Q_s = min_j ⌈L_j / |Δ_j|⌉`; its prefix sum at `Q_s` is evaluated by Lagrange interpolation on consecutive points. The answer is `−1` iff every dimension has `Δ_j = 0` and `w_j > MX_j − MN_j` (some start then survives forever).

## Verification

Both samples reproduce (21; 10265). Checked against a direct simulation of every starting position (with cycle detection for the `−1` case) on 400 random small instances — 0 mismatches. A targeted never-exit case (route `+1, −1` on a width-3 line) returns `−1`. A maximum-size random instance (`n = 5×10⁵`, `k = 10`, `w_i` up to `10⁹`) runs in about 0.83 s on the archive machine.
