# D404 — Heung Shing MTR fare

Source: https://judge.hkoi.org/task/D404 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Heung Shing has N MTR stations numbered 1 to N, with an N × N fare table: the cell in row i, column j is the fare from station i to station j. There are two ticket types: the adult fare between two stations is the entry in the UPPER triangle of the table (row min(S,E), column max(S,E)), and the concessionary fare is the entry in the LOWER triangle (row max(S,E), column min(S,E)). For example, with the 5-station table in the statement, the adult fare from station 1 to 3 is 6.5 (row 1, column 3) while the concessionary fare from 1 to 3 is 3.5 (row 3, column 1). Answer M queries.

## Input

Line 1: N. The next N lines are the fare table rows (numbers with one decimal place). Then a line with M. The next M lines are queries S E T, where T is 'A' (adult) or 'C' (concessionary), S ≠ E.

## Output

For each query, output the fare rounded to one decimal place, one per line.

## Constraints

- 2 ≤ N ≤ 100
- 1 ≤ M ≤ 100
- 1 ≤ S, E ≤ N, S ≠ E

## Samples

### Sample 1

Input:
```
5
0.0 4.5 6.5 7.0 10.5
2.5 0.0 3.5 4.0 8.0
3.5 2.0 0.0 3.5 7.0
3.5 2.5 2.0 0.0 5.5
5.5 4.5 3.5 3.0 0.0
4
1 3 A
4 3 C
1 5 C
4 2 A
```

Output:
```
6.5
2.0
5.5
4.0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
