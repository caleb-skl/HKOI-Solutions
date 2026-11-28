# 01042 — Knights in FEN II

Source: https://judge.hkoi.org/task/01042 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

On a 5 × 5 board there are twelve black knights (1), twelve white knights (0) and one empty square. A move consists of moving a knight (in the chess knight's move) into the empty square. Reach the final position below in the minimum number of moves, and output the moves. (The final position is given on the page only as a diagram; it is reproduced here in the input's format.)

Final position:
```
11111
01111
00 11
00001
00000
```
(the empty square is at row 3, column 3).

## Input

The input consists of 5 lines, each representing one row of the board: `0` for a white knight, `1` for a black knight, and a space for the empty square.

## Output

S lines, where S is the minimum number of moves: each line gives the row and column (1-based, from the top-left) of the knight that moves into the empty square. The number of moves is guaranteed not to exceed 20.

## Samples

Sample 1 input:
```
10101
01011
1011 
00001
00101
```
Sample 1 output:
```
1 4
2 2
3 4
5 5
4 3
3 5
1 4
3 3
1 2
3 1
2 3
1 5
3 4
5 3
4 1
3 3
```

## Constraints

5 × 5 board; twelve knights of each colour and one empty square; the minimum number of moves is at most 20.

## Notes

The target position and the sample's starting board appear on the page only as images; the target transcribed here (empty square at (3,3)) is confirmed by the sample: applying the sample's 16 moves to the sample input reaches exactly this position, and the sample's last move (3 3) leaves the empty square at (3,3). Knights of the same colour are indistinguishable, so a position is encoded by the set of black-occupied squares plus the empty square; the search is a meet-in-the-middle breadth-first search (10 moves from each end, the guaranteed bound being 20), which also proves the move count minimal. Despite the title, the input format is not FEN but five rows of 0/1/space.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
