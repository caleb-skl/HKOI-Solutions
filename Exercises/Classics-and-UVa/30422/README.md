# 30422 — Knights in FEN

Source: https://judge.hkoi.org/task/30422 · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

There are black and white knights on a 5 by 5 chessboard. There are twelve of each colour, and one square is empty. At any time, a knight can move into the empty square as long as it moves like a knight in normal chess. Given an initial position of the board, find the minimum number of moves in which we can reach the final position:

```
11111
01111
00 11
00001
00000
```

(1 = black knight, 0 = white knight, blank = the empty square; the target position is shown on the page only as a diagram, transcribed above.)

## Input

The input consists of 5 lines, each representing one row of the chessboard. White knights are marked by 0, black knights by 1, and a space corresponds to the empty square.

## Output

Output one line containing the minimum number of steps. You may assume that the number of steps will not exceed 10.

## Samples

Sample 1 input:
```
10110
01 11
10111
01001
00000
```
Sample 1 output:
```
7
```

## Notes

Despite the title, no FEN notation is involved; the board is given as five plain rows. The archived program encodes a position as the bitmask of black-occupied squares plus the empty square and searches bidirectionally (five moves from each end suffice by the page's guarantee), with a plain breadth-first search as a fallback. The page does not say what to output for a board that cannot reach the target within 10 moves.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
