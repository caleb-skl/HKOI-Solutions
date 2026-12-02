# NP1904 — 加工零件 (Processing Parts)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP1904). Time limit 1.000 s, memory limit 256 MB. (The problem statement is © China Computer Federation.)

## Problem

A factory has `n` workers joined by two-way conveyor belts (at most one belt per pair — an undirected graph). If worker `x` wants to produce a part at stage `L > 1`, every worker directly connected to `x` must produce a stage-`L−1` part (but `x` himself need not). If `x` wants to produce a stage-1 part, every directly connected worker must supply him with a raw material. Worker 1 is Xuan Xuan. For each of `q` orders — worker `a` wants a stage-`L` part — decide whether worker 1 has to supply a raw material to someone, and output `Yes` or `No`.

Constraints (largest subtask group): `n, m, q ≤ 10⁵`, `1 ≤ L ≤ 10⁹`.

Input is read from `work.in`: the first line gives `n m q`; then `m` lines give the belts `u v`; then `q` lines give the orders `a L`. Output goes to `work.out`.

### Samples

Input:

```
3 2 6
1 2
2 3
1 1
2 1
3 1
1 2
2 2
3 2
```

Output: `No Yes No Yes No Yes` (one per line).

Input:

```
5 5 5
1 2
2 3
3 4
4 5
1 5
1 1
1 2
1 3
1 4
1 5
```

Output: `No Yes No Yes Yes` (one per line).

## Answer

`solution.cpp` (C++17, file I/O via `freopen` on `work.in` / `work.out`). Unrolling the recursion, the workers who must make stage-1 parts for order `(a, L)` are exactly those reachable from `a` by a walk of length exactly `L−1`, and their neighbours must supply raw materials — so worker 1 supplies iff there is a **walk of length exactly `L`** from `a` to worker 1. A BFS on the parity state graph `(v, p)` from `(1, 0)` gives `dist[v][p]`, the shortest walk from 1 to `v` with length parity `p`. A walk of length exactly `L` exists iff `dist[a][L mod 2] ≤ L`, because any such walk can be padded to length `L` by back-and-forth traversals of one of its edges (+2 each). (The degenerate case of an isolated worker 1 with `a = 1, L > 0` is guarded separately: the length-0 walk cannot be padded without an incident edge.)

## Verification

Both samples reproduce exactly. Checked against direct walk-set expansion on 200 random small graphs with `L ≤ 12` — 0 mismatches.

## Note on the statement version

During research, the browser's text extraction of this page intermittently produced a different variant — an extra input line of `n` integers `a_1..a_n`, `L ≤ 1000`, `n ≤ 2×10⁵` — resembling the published NOIP 2019 original. The rendered page (verified on repeated loads) has no such line, and the samples are decisive: sample 1's input has exactly the 19 tokens of the version above, not the 22 the variant would need. The solution implements the rendered, sample-consistent version.
