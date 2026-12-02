# M24C1 Legendary Dango Maker

Source: Internal Competitions / Special Topics — M24C1 Legendary Dango Maker (JOI 2020). Output-only: six test cases, outputs `dango1.out` … `dango6.out` submitted in a zip (≤ 2²⁴ bytes).

## Problem

Each case is an `R × C` grid (`3 ≤ R, C ≤ 500`; cases 1–5 are 500×500, case 6 is 499×499) of letters P, W, G. A *beautiful stick* is three consecutive cells in a line — vertical, horizontal, or either diagonal — reading P-W-G or G-W-P (the middle cell is W, the ends are one P and one G). Choose a set of pairwise cell-disjoint sticks maximising the count. The output is the input grid with the middle cell of each chosen stick replaced by `|` (vertical), `-` (horizontal), `\` (↘ diagonal) or `/` (↗ diagonal); all other cells keep their letters.

Scoring per case (`S` points): below `X` sticks scores 0, at `Z` sticks scores the full `S`, piecewise-linear in between (with `Y` a reference point). Thresholds: case 1: S = 15, X/Y/Z = 44000/47000/47220; case 2: 15, 39000/41700/41980; case 3: 15, 45000/51000/51390; case 4: 15, 18000/19000/19120; case 5: 20, 43000/48200/48620; case 6: 20, 44000/46000/46500.

## Answer

`solution.cpp` is a heuristic solver (the inputs are fixed, so the generated outputs are filed alongside it): enumerate every candidate stick (a W cell whose two neighbours along one of the four directions are one P and one G), then repeat randomised greedy packing (shuffled candidate order, take every stick whose cells are free) followed by local improvement with 1→2 and 2→3 ejection moves (drop one or two chosen sticks blocking a candidate, refill greedily from the freed neighbourhood, keep the change only if the count grows) until the time budget ends, keeping the best packing found.

Results on the real inputs (90 s per case; every output re-verified for validity — middles are W, ends are {P, G}, no cell shared, all other cells unchanged):

| Case | Sticks | X | Y | Z | Estimated score |
|---|---|---|---|---|---|
| 1 | 46,761 | 44,000 | 47,000 | 47,220 | ~12.9 / 15 |
| 2 | 41,100 | 39,000 | 41,700 | 41,980 | ~10.6 / 15 |
| 3 | 50,012 | 45,000 | 51,000 | 51,390 | ~11.8 / 15 |
| 4 | 18,020 | 18,000 | 19,000 | 19,120 | ~0.2 / 15 |
| 5 | 47,152 | 43,000 | 48,200 | 48,620 | ~14.8 / 20 |
| 6 | 45,065 | 44,000 | 46,000 | 46,500 | ~8.5 / 20 |

Estimated total ≈ 59 / 100 (single-segment linear estimate between X and Z; the exact piecewise formula is the judge's). All six cases clear X. Case 4 is the weakest: its grid is W-rich but P/G-poor (26k ends of each kind against 47,709 candidates), and the packing plateaus just above X.

Files: `solution.cpp` (solver), `dango1.out` … `dango6.out` (generated outputs).
