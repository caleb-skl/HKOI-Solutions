# T224 Paint the Ceiling

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T224). Output-only task: 10 fixed pictures, each with a budget of K rectangle-painting operations (paint any axis-aligned rectangle in one colour, overpainting allowed, starting from an all-`.` grid). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

For each case, output at most K operations reproducing as much of the target picture as possible. If p is the fraction of matching cells, the case scores 100·(1 − √(1 − p²)); the task score is the mean over the 10 cases.

## Answer

Four engines, best result per case kept; every output below was re-verified by an independent simulator (op count ≤ K and exact match fraction):

- **Engine A** — recursive partition DP (memoised on rectangle × background colour) minimising the exact op count, with whole-paint trials and a loss-aware reducer that drops the lowest-loss operations when an exact decomposition exceeds K (`solution.cpp`).
- **Engine B** — reverse-greedy maximal monochromatic rectangles.
- **Engine C** — exact strange-printer DP for one-row cases.
- **Engine D/E** — histogram maximal-rectangle greedy: all inclusion-maximal monochromatic rectangles are enumerated from per-column height histograms and taken largest-first while they still cover enough new cells (`solve8.cpp` for the single-colour case 8, `solveE.cpp` generalised to all colours). Case 10's grid (3000×3000) additionally needed a tiled variant of Engine A (`solve10.cpp`), which scored worse and was not used.

Per-case results (independently verified):

| Case | Size | K | Ops used | p | Score | Engine |
|---|---|---|---|---|---|---|
| 1 | 40×71 | 13 | 13 | 0.9451 | 67.31 | B |
| 2 | 56×32 | 691 | 691 | 0.9548 | 70.27 | A + reducer |
| 3 | 1×53 | 21 | 21 | 1.0000 | 100.00 | C |
| 4 | 1×204 | 62 | 62 | 1.0000 | 100.00 | C |
| 5 | 1×4995 | 1387 | 1387 | 1.0000 | 100.00 | C (exact minimum = K) |
| 6 | 25×96 | 1000 | 1000 | 0.7662 | 35.75 | B |
| 7 | 397×397 | 7213 | 7213 | 0.7798 | 37.40 | B |
| 8 | 5000×4998 | 50000 | 17736 | 0.8706 | 50.81 | D |
| 9 | 1099×1099 | 50000 | 50000 | 0.9069 | 57.87 | A (compressed) + reducer |
| 10 | 3000×3000 | 50000 | 50000 | 0.6246 | 21.91 | E |

Estimated task score ≈ **64.1 / 100**. Nothing was submitted to the judge; the outputs are archived here as the answer files.
