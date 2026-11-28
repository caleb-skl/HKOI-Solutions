# I1522 — Sorting

Source: https://judge.hkoi.org/task/I1522 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N cards numbered 0 … N−1 in some order (a permutation S). The process runs in rounds. In each round, first the system applies one of M given swaps — in round i it swaps the cards at positions X_i and Y_i — and then you apply one swap of your own choice (any two positions; the two indices may be equal, which changes nothing). Before each round, if the sequence is already sorted, the process stops. Your task is to sort the cards in increasing order (card i at position i) in as few rounds as possible; it is guaranteed that sorting within M rounds is possible. (The HKOI page's prose describes the given swaps as the only swaps you may use; that reading is inconsistent with its own samples — in Sample 1 the output swaps (0, 4), (1, 3), (3, 4) are not among the given pairs. The reading above, which is the original IOI 2015 problem, reproduces both samples exactly.)

## Input

The first line contains N. The second line contains the initial permutation S[0] … S[N−1]. The third line contains M. The next M lines each contain a pair X_i Y_i.

## Output

The first line contains R, the number of rounds you use (R = 0 if the initial sequence is already sorted). Each of the next R lines contains a pair A B: in that round, after the system's swap, swap the cards at positions A and B. The sequence must be sorted after your swap in round R−1. Any valid sequence is accepted in subtasks 1–4; in subtasks 5 and 6, R must be minimal.

## Samples

Sample 1 input:
```
5
4 3 2 1 0
6
0 1
1 2
2 3
3 4
0 1
1 2
```
Sample 1 output:
```
3
0 4
1 3
3 4
```
Sample 2 input:
```
5
3 0 4 2 1
5
1 1
4 0
2 3
1 4
0 4
```
Sample 2 output:
```
3
1 4
4 2
2 2
```
(In Sample 2 the array is already sorted after the system's swap in round 2, so the third output swap (2, 2) is a pass.)

## Constraints

1 ≤ N ≤ 100,000; 1 ≤ M ≤ 100,000. Subtasks: (1) 9 pts, N ≤ 100, M = N²; (2) 18 pts, N ≤ 100, M = 30N; (3) 20 pts, N ≤ 1,000, M = 30N; (4) 18 pts, N ≤ 100,000, M = 30N; (5) 20 pts, N ≤ 100,000, M = 3N, R minimal; (6) 15 pts, N ≤ 100,000, M = 3N, R minimal.

## Notes

The archived program uses the classical plates-and-apples argument: view the system's swaps as acting on positions and your swaps as acting on values (swapping two values wherever they are); the two kinds commute, so t rounds have the same total effect as the system's t swaps followed by your t value swaps. If B_t is the initial array after the system's first t swaps, finishing in t rounds is possible iff B_t can be sorted by at most t value swaps, i.e. iff N − cycles(B_t) ≤ t; this is monotone in t, so binary search gives the minimal R, and the value swaps are translated back into position swaps round by round. The program reproduces Sample 1's output exactly and was verified optimal against exhaustive search on random small instances. The page's footer: "Copyright © IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
