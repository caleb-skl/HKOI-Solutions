# 01054 — Matrix-chain Multiplication

Source: https://judge.hkoi.org/task/01054 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A matrix is a rectangular array of numbers. If a matrix has m rows and n columns, it is said to be of dimension m × n. We can multiply two matrices of dimensions m × n and n × p to get another matrix of dimension m × p. Note that for two matrices of dimension p × q and q × r, the number of scalar multiplications to compute their product is pqr.

You are given a sequence of matrices A1, A2, ..., An. Let Ai have dimension p_{i-1} × p_i. The matrix chain product A1 A2 ... An is defined to be the product of these matrices, but the result of multiplication depends on how the matrices are parenthesized, and so does the cost. Your task is to find a parenthesization with the minimum number of scalar multiplications.

## Input

The first line consists of an integer N, the number of matrices. The second line consists of N + 1 integers p0, p1, ..., pN separated by spaces. N ≤ 100, and each of p0, p1, ..., pN ≤ 1000.

## Output

Output the minimum number of scalar multiplications.

## Samples

Sample 1 input:
```
3
5 10 15 5
```
Sample 1 output:
```
1000
```

## Constraints

N ≤ 100; each p_i ≤ 1000.

## Notes

The classic interval dynamic program: dp[i][j] = min over k of dp[i][k] + dp[k+1][j] + p_i · p_{k+1} · p_{j+1}.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
