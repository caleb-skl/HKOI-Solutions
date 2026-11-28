# 20514 — Rails

Source: https://judge.hkoi.org/task/20514 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There is a famous railway station in PopPush City. The station is a dead-end (see the picture on the page): a train enters the station from track A and must leave towards track B, and all its coaches must be put on the same track. The coaches are numbered 1 to N from the front to the back and enter the station in the order 1, 2, …, N; inside the station they can be rearranged by the dead-end track, which behaves as a stack. Write a program that determines whether it is possible to get the coaches out in the order required.

## Input

The input will consist of several blocks. Each block consists of a line with the number of coaches N (0 < N ≤ 1000), a line with the number of permutations M (0 < M ≤ 1000), and M lines each with a permutation of the numbers 1, 2, …, N. The input ends with a block with N = 0.

## Output

For each permutation, output 'Yes' if it is possible to get the coaches out in the required order, and 'No' otherwise. Print a blank line after each block.

## Samples

Sample 1 input:
```
5 2
1 2 3 4 5
5 4 1 2 3
```
Sample 1 output:
```
Yes
No

```

## Notes

This is UVa 514. The archived program simulates the stack directly: coaches 1…N are pushed in order, popping whenever the top of the stack is the next coach wanted; a permutation is feasible iff the simulation never gets stuck. The sample input prints N and M on one line ("5 2") although the Input section puts them on separate lines; the program reads whitespace-separated tokens, so both layouts work. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
