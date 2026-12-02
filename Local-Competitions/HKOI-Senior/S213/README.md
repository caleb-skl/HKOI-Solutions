# S213 — Chinese Checkers

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S213). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Capture peg solitaire on an (R+2) × (C+2) board: the R × C interior starts full of marbles, the border ring is empty. A move jumps a marble over an adjacent (8-direction) marble into an empty cell two steps away; the jumped marble is removed. Output a move sequence (jumping marble + jumped marble per move). With M marbles remaining, the score is ⌊40/√M + 10^(1 − (M−1)/min(R,C)) + 50^(1 − (M−1)/(R·C))⌋ per test case, so M = 1 scores the full 100.

## Answer

`solution.cpp` (C++20) reaches **M = 1 for every 2 ≤ R, C ≤ 100** by construction. The interior is tiled into blocks of sizes 3–5 per dimension (decompositions into 3s and 4s, with 5 used only when a dimension is exactly 5). Blocks are cleared one at a time in boustrophedon order using precomputed patterns — move sequences found offline by randomised DFS and embedded in the source as data. Each pattern clears its block completely and hands exactly one survivor marble to the next block through a fixed interface cell: pattern A starts the board, B chains interior blocks (survivor in above the top-left, out above the top-right), T0/T turn at row ends (out at the frame cell beside the bottom-outer corner, feeding the next row's first block), and F finishes the board with a single marble. Odd rows use the same patterns mirrored horizontally. Boards with R = 2 use an analogous strip-pattern chain (SA/SB/SF), C = 2 is handled by transposition, a single-block board uses a whole-board F0 pattern, and 2 × 2 uses the judge's sample sequence.

## Verification

Every output was checked by an independent simulator (move legality, geometry, marble bookkeeping): **all 841 board sizes from 2×2 to 30×30 leave exactly M = 1**, as do 100×100, 99×99, 100×99, 37×41, and the extreme strips 2×100, 100×2, 3×100, 100×3. The assembly is deterministic and runs in milliseconds.
