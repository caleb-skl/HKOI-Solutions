# D407 — Chinese Checkers Simulator

Source: https://judge.hkoi.org/task/D407 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Simulate Chinese Checkers on a rectangular board of R rows and C columns, initially filled with marbles ('X'; empty cells are '.'). A marble can move to an adjacent cell in any of the 8 directions if the destination is empty, or jump over an adjacent marble in any of the 8 directions onto the empty cell beyond it — the marble jumped over is removed. A move (r1, c1) → (r2, c2), 0-indexed, is valid if the start cell is on the board and holds a marble, the destination is on the board and empty, and the move is an adjacent move or such a jump; otherwise the move is invalid and the board is unchanged. (WARNING: the page's sample cannot be reproduced from its own input specification — the sample boards are 4 × 5 although the input line says "2 3 5", no initial board is given in the input although the output boards are mostly empty, and the later sample boards do not follow from the listed moves under the stated rules. The archived program implements the rules exactly as stated in the text; the sample is reproduced as shown for reference.)

## Input

Line 1: R, C and N — the board dimensions and the number of moves. The next N lines each contain r1 c1 r2 c2, 0-indexed.

## Output

For each move i (from 1), output "Move #i:" followed by the board after the move (R lines of C characters), or "Invalid move" instead of the board if the move is invalid.

## Constraints

- 1 ≤ R, C ≤ 10
- 0 ≤ N ≤ 100
- 0 ≤ r1, r2 < R
- 0 ≤ c1, c2 < C

## Samples

### Sample 1

Input:
```
2 3 5
2 2 1 1
2 3 1 2
0 1 0 0
0 0 0 1
0 2 1 3
```

Output:
```
Move #1:
X....
..XX.
.X.X.
.....
Move #2:
XX...
...X.
.X...
.....
Move #3:
Invalid move
Move #4:
..X..
...X.
.X...
.....
Move #5:
.....
.....
.X..X
.....
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
