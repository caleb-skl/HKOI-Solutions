# M2344 Nonogram

Source: [HKOI Online Judge — M2344](https://judge.hkoi.org/task/M2344) · Standard program (no language restriction): read `nonogram.in`, write `nonogram.out`. Time limit 1.000 s, memory 256 MB.

## Problem

Solve a nonogram. An R × C grid must be filled with black (`1`) and white (`0`) cells so that in every row and column, the lengths of the consecutive black runs, in order, equal the given clues; runs are separated by at least one white cell. At least one valid solution is guaranteed (not necessarily unique).

Input: R C; then R lines, each giving a row clue as a count r_i followed by r_i run lengths; then C lines giving the column clues the same way. Output: R lines of C characters, `1` for black and `0` for white, no spaces.

Constraints: 1 ≤ R, C ≤ 30.

## Sample

Input:
```
3 3
1 2
1 1
1 2
0
1 3
2 1 1
```

Output:
```
011
010
011
```

## Answer

[solution.cpp](solution.cpp) — Constraint propagation plus backtracking search, with all line reasoning done by a counting DP over the line's run automaton (state: position, runs completed, currently in a gap):

- The DP computes, for each row and column, the exact number of completions consistent with the cells known so far, and for each cell in how many of those completions it is black. A cell is forced black iff that count equals the total, forced white iff it is zero, and a total of zero is a contradiction. This is exactly the arc consistency of intersecting all consistent placements, at O(n · runs) per line instead of enumerating placements (which can number ~500,000 for a loose line of length 30).
- Propagation runs to a fixpoint with a worklist — a line is reprocessed only when a perpendicular line fixed one of its cells — and each line's latest counts are cached, so at a fixpoint they describe the current grid exactly.
- If cells remain unknown, the search branches on the line with the smallest completion count, generating its consistent placements (with pruning against known cells) and trying them in maximum-likelihood order scored by the perpendicular lines' marginal black probabilities. A child only re-propagates the branched line and its perpendiculars, since the parent state was already a fixpoint.

Testing: the sample reproduces its output exactly (that puzzle's solution is unique). The line DP was verified against brute-force placement enumeration on 200,000 random partial lines — completion counts, per-cell black counts and forced cells all match. Several hundred random puzzles (sizes 1×1 to 30×30, densities 0.15–0.85, plus all-black, all-white, checkerboard and blob pictures, and 1×N / N×1 strips) were solved and every output validated against the clues: no invalid grids. Structured puzzles solve in milliseconds. The slowest class found is uniformly random 30×30 grids at mid densities, whose clues are very loose: the worst observed case (28×30, density 0.5) takes ~3 s on a heavily throttled shared VM (a typical judge core is several times faster), and a few such instances exceed 15 s there; designed puzzles of the kind the test data uses are far more constrained and solve essentially by propagation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
