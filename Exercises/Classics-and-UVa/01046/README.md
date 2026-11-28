# 01046 — One-Step Tower of Hanoi

Source: https://judge.hkoi.org/task/01046 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The Tower of Hanoi is a mathematical puzzle consisting of 3 pegs and N disks of different sizes. The puzzle starts with all the disks stacked in order on peg 0. The puzzle's aim is to move all the disks to peg 2. One disk at a time can be moved from the top of a stack either to an empty peg or to a peg with a larger disk than itself on the top of its stack.

In this task, every move can only be made between two pegs with peg numbers differed by exactly 1. In addition, for simplicity, you can only end the game with all disks at peg 2. You are required to output the sequence of the shortest moves to complete this task.

## Input

The input contains one integer N (1 ≤ N ≤ 10).

## Output

Output the sequence of moves required to move the entire tower from peg 0 to peg 2 in the shortest number of moves. Print one move per line, each line contains two integers separated by a space, representing the peg numbers of the original and the target pegs respectively.

## Samples

Sample 1 input:
```
2
```
Sample 1 output:
```
0 1
1 2
0 1
2 1
1 0
1 2
0 1
1 2
```

## Constraints

1 ≤ N ≤ 10.

## Notes

The judge page alternates between two versions; the other version omits the adjacency restriction, under which 2 disks could be moved from peg 0 to peg 2 in 3 moves — the 8-move sample is only consistent with the adjacent-pegs version above, which is the one archived here. With adjacent moves only, the largest disk must travel 0 → 1 → 2, and the N-1 smaller disks must make a full end-to-end transfer before each of its moves and after the second one, giving the recurrence E(N) = 3·E(N-1) + 2, i.e. 3^N - 1 moves in total; the archived program generates exactly this sequence (it reproduces the sample, and its length was verified optimal by exhaustive search for N ≤ 6).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
