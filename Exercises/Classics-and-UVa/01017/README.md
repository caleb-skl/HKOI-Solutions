# 01017 — Car Sorter

Source: https://judge.hkoi.org/task/01017 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The entrance path divides into road 1 and road 2, which join again at the exit. Cars arrive one by one, each with a distinct identification number from 1 to N; each car is directed onto one of the two roads. The cars must be able to leave in sequential order. Decide, for each car as it arrives, which road it should take; if both roads can satisfy the requirement, choose road 1. Determine whether sorting is possible and, if so, which road each car uses.

(The cars on each road keep their relative order and leave in the order 1, 2, …, N; this is possible exactly when the arrival sequence can be split into two increasing subsequences — see the note.)

## Input

The first line contains an integer N (1 ≤ N ≤ 10000). The following lines contain the identification numbers of the cars in arrival order; they are distinct integers from 1 to N.

## Output

Print `YES` if the cars can be sorted, otherwise `NO`. If it is possible, print a second line with N integers: the road (1 or 2) used by each car, in arrival order.

## Samples

Sample 1 input:
```
5
1 3 2 4 5
```
Sample 1 output:
```
YES
1 1 2 1 1
```

Sample 2 input:
```
7
2 3 1 7 6 5 4
```
Sample 2 output:
```
NO
```

Sample 3 input:
```
6
3 6 1 2 4 5
```
Sample 3 output:
```
YES
1 1 2 2 2 2
```

## Constraints

1 ≤ N ≤ 10000; the identification numbers are distinct integers from 1 to N.

## Notes

The page never says whether a road is a queue or a stack, nor whether the exit order is ascending or descending; its diagram even shows the exit as 5 4 3 2 1. Both readings (queues leaving 1..N, or stacks leaving N..1) reduce to the same condition — the arrival sequence must split into two increasing subsequences, i.e. its longest decreasing subsequence has length at most 2 — and to the same greedy assignment: send each car to road 1 if it is larger than every car already there, else to road 2 if it fits there, else declare NO. Preferring road 1 is safe because of an invariant of this greedy: road 1's last car is never smaller than road 2's, so road 1 is always the "best fit" road; the greedy succeeds whenever any split exists (the archived program was verified against an exhaustive feasibility check on all permutations up to length 8).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
