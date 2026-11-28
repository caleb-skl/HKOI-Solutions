# 01058 — The Triangle II

Source: https://judge.hkoi.org/task/01058 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a triangle of numbers as follows:
```
        7
      3   8
    8   1   0
  2   7   4   4
4   5   2   6   5
```
A route is a path from the top of the triangle to the bottom. The route starts from the top number and ends at a number on the bottom row. Each step of the route will take you to one of the two numbers adjacent to the current number on the next row.

In this problem, there are two routes that go down the triangle at the same time, and the two routes may share common numbers on the way. We want to find the maximum sum of the numbers passed by the two routes.

## Input

The first line of the input contains a positive integer N, where N is the number of rows of the triangle. The next N lines contain the number of the triangle, row by row. That is, the i-th line contains i numbers separated by a single space. N ≤ 50, and each number in the triangle is a non-negative integer less than 100.

## Output

Output the maximum sum of the numbers passed by the two routes.

## Samples

Sample 1 input:
```
5
7
3 8
8 1 0
2 7 4 4
4 5 2 6 5
```
Sample 1 output:
```
49
```

## Constraints

N ≤ 50; each number is a non-negative integer less than 100.

## Notes

The statement never says explicitly how a number passed by both routes is counted; the sample settles it — it is counted once. The best pair of routes is 7–3–8–7–5 (= 30) and 7–8–1–4–6 (= 26), and 30 + 26 − 7 = 49 because the shared top number 7 is counted a single time. The archived program advances both routes together row by row (dynamic programming over the pair of columns), adding a shared cell's value only once.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
