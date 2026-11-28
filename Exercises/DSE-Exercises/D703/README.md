# D703 — Linked list: representation

Source: https://judge.hkoi.org/task/D703 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N nodes, 1 to N. Each node i stores Value[i] and Next[i], where Next[i] is the node following node i in the linked list, or 0 if node i is last. The head pointer H stores the first node; H = 0 means the list is empty. Traverse the list from H, following Next pointers until reaching 0, and output the values in order. For example, the list 4 2 3 1 5 with H = 1 has Value = [4, 2, 3, 1, 5] and Next = [2, 3, 4, 5, 0].

## Input

Line 1: N and H. Line 2: N integers, the values Value[1..N]. Line 3: N integers, the pointers Next[1..N].

## Output

Output the values in the linked list in order, each on a separate line, followed by a final line "End".

## Constraints

- 1 ≤ N ≤ 100000
- 0 ≤ H ≤ N
- -10^9 ≤ Value_i ≤ 10^9
- 0 ≤ Next_i ≤ N

## Samples

### Sample 1

Input:
```
6 4
1 2 3 4 5 6
2 6 5 1 0 3
```

Output:
```
4
1
2
6
3
5
End
```

### Sample 2

Input:
```
6 1
6 5 4 3 2 1
2 0 1 0 1 2
```

Output:
```
6
5
End
```

### Sample 3

Input:
```
3 0
1 2 3
2 3 1
```

Output:
```
End
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
