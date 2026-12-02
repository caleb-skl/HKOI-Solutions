# M1634 AlphaTTT

Source: [HKOI Online Judge — M1634](https://judge.hkoi.org/task/M1634) · Interactive / function task, C/C++/Pascal only.

## Problem

Play four tic-tac-toe variants against the grader: 3x3, 4x4, 3x3x3 and 4x4x4 (win = complete a full line, including the space diagonals in the cube variants). You move first. Implement one procedure per variant (`ttt3x3`, `ttt4x4`, `ttt3x3x3`, `ttt4x4x4`) using the grader function `play(pos)`: it places your stone on the empty cell `pos` (cells are numbered row-major, layer by layer), returns −1 if you won or the board filled up (draw), and otherwise returns the grader's reply move. A variation scores if your program never loses any game of it.

## Answer

[solution.cpp](solution.cpp), following the template given in the statement. One engine generates all winning lines for each geometry (8 / 10 / 49 / 76 lines). Move choice layers tactical rules over a negamax alpha-beta search with a line-count evaluation:

1. take an immediate win;
2. block the grader's immediate win (if it has two at once, block one — the position is lost against perfect play);
3. create a double threat (fork);
4. defend the grader's fork — occupy a single fork cell, or against several fork cells make a counter-threat whose forced blocking cell does not itself create a double threat;
5. otherwise alpha-beta search (full-depth exact minimax for 3x3; node-capped deep search for 4x4; shallower capped searches for the cubes).

Local testing against a mock grader: **3x3** draws a perfect alpha-beta opponent every game and never loses (exact solution). **4x4** never lost in 200 games against greedy and depth-7 alpha-beta opponents. **3x3x3** won all 100 games against a greedy opponent and all 20 against a depth-5 alpha-beta opponent. **4x4x4** (Qubic — a first-player win in theory, but the full game tree is far beyond exhaustive search) is best-effort: it won all 60 games against random play and about 85% of 200 games against a strong win/block/degree greedy opponent, losing the rest to matured double threats; a perfect never-lose 4x4x4 player is not claimed.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
