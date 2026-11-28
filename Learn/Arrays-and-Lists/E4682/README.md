# E4682 — Tic-Tac-Toe Winning Line

Source: https://judge.hkoi.org/task/E4682 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a 3 × 3 tic-tac-toe board (each cell 'X', 'O' or '.'), determine whether either player has won: a player wins by occupying all three cells of a row, a column or a diagonal. Print "X wins", "O wins" or "No winner". (The page does not state what to output if both players have a winning line; the archived program checks X first. The starter snippet on the page has no "No winner" branch.)

## Input

3 lines, each containing 3 characters, each 'X', 'O' or '.'.

## Output

Print "X wins", "O wins" or "No winner".

## Constraints

- The board is always 3 × 3

## Samples

### Sample 1

Input:
```
XXX
OO.
...
```

Output:
```
X wins
```

### Sample 2

Input:
```
XOX
XO.
.O.
```

Output:
```
O wins
```

### Sample 3

Input:
```
XOX
OXO
OXO
```

Output:
```
No winner
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
