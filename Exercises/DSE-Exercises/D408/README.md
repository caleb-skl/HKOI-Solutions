# D408 — Tic-tac-toe

Source: https://judge.hkoi.org/task/D408 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Tic-tac-toe is played on a 3 × 3 board by X and O. The first player to get three of their marks in a row, column or diagonal wins. If the board is full and no player has won, the game is a draw; if the board is not full and no player has won, the game has not ended. Given a board, determine the result. (The page's input specification begins with a test-case count T, but its sample tests each show a single board with no T line; the archived program accepts both forms. An earlier load's Sample 4 showed a full board with no winning line as "Not ended", contradicting the rule; the samples archived here are the stable, consistent ones.)

## Input

Line 1: T, the number of test cases; each test case is 3 lines of 3 characters, each 'X', 'O' or '.'. (A single board without the T line is also accepted.)

## Output

For each test case, output "X wins", "O wins", "Draw" (full board, no winner) or "Not ended" (board not full, no winner).

## Constraints

- 1 ≤ T ≤ 100

## Samples

### Sample 1

Input:
```
.X.
O..
...
```

Output:
```
Not ended
```

### Sample 2

Input:
```
XOO
OX.
..X
```

Output:
```
X wins
```

### Sample 3

Input:
```
OOO
X.X
.X.
```

Output:
```
O wins
```

### Sample 4

Input:
```
XOX
OXX
OXO
```

Output:
```
Draw
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
