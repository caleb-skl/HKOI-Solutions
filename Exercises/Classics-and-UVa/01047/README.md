# 01047 — Partially-Solved Tower of Hanoi

Source: https://judge.hkoi.org/task/01047 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Refer to Q1046 for the rules of the Tower of Hanoi. In the exhibition, some students didn't finish the game, but just packed the disks up into one single peg for another guest to play. You are now given the current states of all the disks. To pass the time, you can now either finish the game or rollback to the original positions following the rules, whichever is faster. You are required to output the sequence of the shortest moves to complete this task.

## Input

The first line of the input contains an integer N (1 ≤ N ≤ 10). Each of the next N lines contains an integer, representing the peg numbers of the N disks in increasing sizes.

## Output

Output the sequence of all moves. Print one move per line, each line contains two integers separated by a space, representing the peg numbers of the original and the target pegs respectively.

## Samples

Sample 1 input:
```
3
1
0
1
```
Sample 1 output:
```
1 2
0 1
2 1
```

## Constraints

1 ≤ N ≤ 10.

## Notes

As the sample shows, the goal is to gather all disks onto one single peg — any of the three pegs, whichever takes the fewest moves: from pegs (smallest to largest) 1, 0, 1 the sample finishes in 3 moves with all disks on peg 1, which is faster than completing the game to peg 2 or rolling back to peg 0. The rules are those of 01046, including the restriction that moves are only between pegs whose numbers differ by exactly 1 (the sample's moves all satisfy this). The archived program runs a breadth-first search over the 3^N configurations, which guarantees a shortest sequence.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
