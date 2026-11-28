# A412 — Maximum Flow: Exam Assembly

Source: https://judge.hkoi.org/task/A412 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N questions in a bank; question i belongs to a set of categories (listed in its input line). There are K categories in total. Select questions to form an exam paper so that exactly A_i of the selected questions are counted under category i, for each i (Σ A_i = M). A question may belong to several categories but is counted in exactly one. Output any valid assembly, or `No Solution!` if none exists.

## Input

The first line contains two integers K and N (2 ≤ K ≤ 20, K ≤ N ≤ 1000). The second line contains K positive integers A_1, ..., A_K whose sum M satisfies K ≤ M ≤ 1000 and M ≤ N. Each of the following N lines starts with P_i followed by P_i distinct category numbers of question i (1 ≤ P_i ≤ K).

## Output

Output K lines: line i is `i:` followed by the question numbers counted under category i, in any order. If no solution exists, output `No Solution!`. Any valid assembly is accepted; the sample output below is one valid assembly.

## Samples

Sample 1 input:
```
3 15
3 3 4
2 1 2
1 3
1 3
1 3
1 3
3 1 2 3
2 2 3
2 1 3
1 2
1 2
2 1 2
2 1 3
2 1 2
1 1
3 1 2 3
```
Sample 1 output:
```
1: 1 6 8
2: 7 9 10
3: 2 3 4 5
```

Sample 2 input:
```
4 10
2 1 1 2
2 1 2
1 1
2 1 4
1 2
2 3 4
1 4
1 3
2 2 4
2 1 4
2 2 3
```
Sample 2 output:
```
1: 1 2
2: 4
3: 5
4: 3 6
```

## Constraints

2 ≤ K ≤ 20; K ≤ N ≤ 1000; K ≤ M ≤ 1000; M ≤ N; 1 ≤ P_i ≤ K.

## Notes

A bipartite flow model: source → category i with capacity A_i; category i → question q with capacity 1 when question q belongs to category i; question q → sink with capacity 1 (each question counted once). An assembly exists iff the max flow equals M, and the saturated category → question edges give the assignment. The archived program's output need not match the sample output — any valid assembly is accepted.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
