# M2423 Sieving Numbers

Source: [HKOI Online Judge — M2423](https://judge.hkoi.org/task/M2423) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only

## Problem

Alice was given balls numbered 1 to N. She likes some set of primes and dislikes all other primes; she threw away every ball whose number is divisible by a disliked prime, leaving M balls. She labelled the remaining balls 1 to M in some shuffled order. You are told the set of remaining numbers (given in ascending order) and, for each label i, the list B_i of labels j such that the number on ball i divides the number on ball j. Recover a possible assignment: output a permutation of the given numbers (the i-th being the number on ball i) consistent with all the divisibility lists. Any valid permutation is accepted; at least one exists.

## Input

First line: M. Second line: the M remaining numbers in ascending order. Then M lines: line i starts with K_i = |B_i| followed by the K_i labels in B_i, ascending.

## Output

One line with M integers: a consistent assignment.

## Samples

Input:
```
4
1 2 3 4
1 2
0
3 1 2 4
0
```
Output:
```
2 4 1 3
```

Input:
```
6
1 2 4 5 8 10
1 6
3 3 5 6
1 5
5 1 2 3 5 6
0
0
```
Output:
```
5 2 4 1 8 10
```

Input:
```
3
1 2 3
0
0
2 1 2
```
Output (samples 3 and 4 print two different valid answers, `2 3 1` and `3 2 1`):
```
2 3 1
```

## Constraints

1 ≤ M ≤ N ≤ 2×10^5. Subtasks: (1) 7 pts: the only liked prime is 2; (2) 18 pts: the only liked primes are 2 and 3; (3) 21 pts: all primes liked, N ≤ 30; (4) 17 pts: all primes liked, N ≤ 5000; (5) 26 pts: all primes liked; (6) 11 pts: no additional constraints.

## Answer

[solution.py](solution.py) — The remaining numbers form a divisor-closed set, and the lists define the divisibility poset on the labels. Values are assigned in increasing order (proper divisors always come first). A label's signature — the tuple of labels already assigned to its divisors, plus its number of still-unassigned multiples — is matched against the same signature computed for each value from the set itself; labels are bucketed by signature, ambiguous buckets are resolved by backtracking, and the final assignment is verified in full before printing. Verified on all samples and on random generated instances (random liked-prime sets, random labellings).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under Creative Commons Attribution-ShareAlike 4.0 International licence.*
