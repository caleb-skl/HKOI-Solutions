# 01703 — Asteroids

Source: https://judge.hkoi.org/task/01703 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Bessie wants to navigate her spaceship through a dangerous asteroid field in the shape of an N × N grid (1 ≤ N ≤ 500). The grid contains K asteroids (1 ≤ K ≤ 10,000), which are conveniently located at the lattice points of the grid. Fortunately, Bessie has a powerful weapon that can vaporize all the asteroids in any given row or column of the grid with a single shot. This weapon is quite expensive, so she wishes to use it sparingly. Given the location of all the asteroids in the field, find the minimum number of shots Bessie needs to perform to fire all of the asteroids.

The following diagram represents the data, where X is an asteroid and . is empty space:
```
X.X
.X.
.X.
```
Bessie may fire across row 1 to destroy the asteroids at (1,1) and (1,3), and then she may fire down column 2 to destroy the asteroids at (2,2) and (3,2).

## Input

- Line 1: Two integers N and K, separated by a single space.
- Lines 2..K+1: Each line contains two space-separated integers R and C (1 ≤ R, C ≤ N) denoting the row and column coordinates of an asteroid, respectively.

## Output

- Line 1: The integer representing the minimum number of times Bessie must shoot.

## Samples

Sample 1 input:
```
3 4
1 1
1 3
2 2
3 2
```
Sample 1 output:
```
2
```

## Constraints

1 ≤ N ≤ 500; 1 ≤ K ≤ 10,000.

## Notes

This is the USACO "Asteroids" problem (the page credits "Copyright USACO NOV05 organizer"). Choosing rows and columns that cover all asteroids is a minimum vertex cover problem on the bipartite graph between rows and columns, so by Kőnig's theorem the answer equals the size of a maximum matching, which the archived program finds with Hopcroft–Karp. On the first two loads of the judge page a different version appeared (much larger limits, asteroids described in groups, with a subtask table); it never reappeared in five further loads, so the version above — seen identically five times in a row — is the one archived.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
