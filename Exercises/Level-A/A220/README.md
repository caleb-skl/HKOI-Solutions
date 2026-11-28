# A220 — Euler Path

Source: https://judge.hkoi.org/task/A220 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Alan has N dominoes; the i-th domino has a_i spots on its left side and b_i spots on its right side (0 ≤ a_i, b_i ≤ 6). Each domino can be flipped. Arrange all the dominoes into a single chain so that touching sides of adjacent dominoes show the same number of spots, using each domino exactly once — or report that it is impossible. This task uses a special judge: any valid chain is accepted.

## Input

The first line contains an integer N (1 ≤ N ≤ 10^5). Each of the next N lines contains two integers a_i and b_i.

## Output

If a valid chain exists, output N lines, each with two integers x y: the spots on the left and right side of the domino in that position of the chain. If no valid chain exists, output -1.

## Samples

Sample 1 input:
```
3
1 2
2 3
3 4
```
Sample 1 output:
```
1 2
2 3
3 4
```

Sample 2 input:
```
2
1 2
3 4
```
Sample 2 output:
```
-1
```

Sample 3 input:
```
4
1 2
2 1
1 3
3 1
```
Sample 3 output:
```
1 2
2 1
1 3
3 1
```

## Constraints

1 ≤ N ≤ 10^5; 0 ≤ a_i, b_i ≤ 6.

## Notes

Dominoes are edges of a multigraph on the spot values 0–6; a valid chain is an Eulerian trail, which exists iff the used vertices form one connected component and the number of odd-degree vertices is 0 or 2. The trail is found with Hierholzer's algorithm and each domino is printed in its traversed orientation. (A loop domino a = b contributes 2 to the degree of a.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
