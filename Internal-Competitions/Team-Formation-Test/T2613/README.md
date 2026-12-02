# T2613 Triple Keys

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2613). C++20 function task; template/grader zip `triple.zip`.

## Problem

Implement `void triple_keys(int N, vector<string> A)` once, then answer up to 10⁶ queries `int minimum_time(int R, int C)`. The N×N grid (N ≤ 1700) has cells marked `S`, `C`, `T` or `.`, with no obstacles. From the start cell, walk (4-directional, Manhattan distance) so as to visit at least one `S` cell, one `C` cell and one `T` cell, and return to the start; minimise the total steps. Starting on a marked cell counts as visiting that type.

Samples: grid 1 queries (0,0), (0,4), (4,4) → 10, 4, 6; grid 2 queries (2,1), (0,0), (2,2) → 8, 10, 8.

## Answer

**The answer is 2 × the semiperimeter of the smallest axis-aligned box containing the start and one cell of each type.**

Reason: a closed tour visiting cells a (S), b (C), c (T) and returning to s has a row projection that is a closed walk visiting all four rows, so it costs at least twice the row range of {s, a, b, c}; likewise for columns. For four points in the L1 metric this bound is always attainable (the shortest tour through four L1 points equals twice the semiperimeter of their bounding box), so the answer is

  min over a∈S, b∈C, c∈T of 2 · [ (maxRow − minRow) + (maxCol − minCol) ]  over {s, a, b, c}.

This identity was verified three ways before use: BFS over (cell, visited-mask) state space, exhaustive triple enumeration with TSP ordering, and the box formula agreed on 1,200 random small-grid queries; the filed solution additionally matches BFS on 2,708 all-cell queries over 120 further random grids.

**Per query computation.** Let UB = dS(s) + dC(s) + dT(s) (nearest-cell distances from three precomputed distance transforms); the box of the three nearest cells shows the optimum semiperimeter is ≤ UB, so every cell of an optimal triple lies in the L1 diamond of radius UB around s. Restrict each type to its **Pareto frontier** around s: within each quadrant, a cell that is dominated in both |dr| and |dc| by another cell of the same type can be swapped for the dominator without growing the box, so an optimal triple exists using frontier cells only. The frontier is extracted by scanning rows in increasing |dr| per quadrant and keeping a cell only when its |dc| beats all closer rows (one binary search per row side). Frontiers are tiny in practice (max 7 in random tests). The triple loop enumerates frontier combinations, maintaining the running box and pruning against the incumbent best; answers are memoised per cell.

Complexity: O(N²) preprocessing. Per query roughly O(UB log N + |FS|·|FC|·|FT|) with heavy pruning. Measured on this VM at N = 1700, 2,000 random queries: dense random grid 0.31 s, sparse corner-types grid 0.37 s, adversarial anti-diagonal type bands 0.93 s. (An earlier version that collected every cell in the diamond before filtering needed 5½ minutes on the band grid; the dominance-aware scan fixed that.)

Verified: both zip samples through the official sample grader (10 4 6; 8 10 8); the BFS differential tests above; the band/dense outputs are identical between the naive-collection and dominance-scan versions.
