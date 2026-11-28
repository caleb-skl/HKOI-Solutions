# 30505 — Montesco vs Capuleto

Source: https://judge.hkoi.org/task/30505 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A man has invited N people to a party. Some of the people are enemies of each other, under a relation with the property that if a is an enemy of b, and b is an enemy of c, then a is a friend of c. He wants to invite a group of people which does not include any enemies of each other — and also no person who is an enemy of a friend of an invited person. Find the maximum number of people he can invite. For example, with 5 people where 1 has enemy 3, 2 has enemy 1, 3 has no enemy, 4 has enemy 5 and 5 has no enemy, he can invite persons 2, 3 and 4, for a total of 3.

## Input

The first line contains an integer N (1 ≤ N ≤ 100), the number of people. Then N lines follow; the line for person i starts with an integer K (0 ≤ K ≤ N−1), the number of enemies of person i, followed by K integers in [1..N], the enemies of person i. A person appearing twice in the same line counts as one enemy; entries outside [1..N] are ignored; nobody is their own enemy.

## Output

Print a single number: the maximum number of people that can be invited.

## Samples

Sample 1 input:
```
5
1 3
1 1
0
1 5
0
```
Sample 1 output:
```
3
```

Sample 2 input:
```
8
2 4 5
2 1 3
0
0
0
1 3
0
1 5
```
Sample 2 output:
```
5
```

Sample 3 input:
```
3
2 2 3
1 3
1 1
```
Sample 3 output:
```
0
```

## Notes

Modelling: build the (undirected) enemy graph — the statement never says the listings are symmetric, and the archived program symmetrises them. Within one connected component, the enemy-of-enemy-is-friend rule forces a 2-colouring: one colour class can be invited, the other cannot, so the best is the larger colour class; the archived program sums this over components. If a component is not bipartite, the relation is contradictory inside it (Sample 3 is a triangle of mutual enemies) and the program counts 0 for that component, matching Sample 3.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
