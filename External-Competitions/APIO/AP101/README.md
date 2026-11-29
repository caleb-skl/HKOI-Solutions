# AP101 Commando

Source: [HKOI Online Judge — AP101](https://judge.hkoi.org/task/AP101) · APIO 2010 · Time limit: 1.000 s · Memory limit: 64 MB

## Problem

A line of n soldiers has strengths x_1, …, x_n. The line is split into consecutive groups. A group whose strengths sum to S has effectiveness a·S² + b·S + c, where a, b, c are given constants with a < 0. Maximise the total effectiveness over all splits.

## Input

The first line contains n. The second line contains a, b and c. The third line contains x_1, …, x_n.

## Output

One integer: the maximum total effectiveness.

## Samples

Input:
```
4
-1 10 -20
2 2 3 4
```
Output:
```
9
```

## Subtasks

1. (20 points) n ≤ 1000.
2. (30 points) n ≤ 10000.
3. (50 points) n ≤ 1,000,000; −5 ≤ a ≤ −1, |b| ≤ 10,000,000, |c| ≤ 10,000,000, 1 ≤ x_i ≤ 100.

## Answer

[solution.py](solution.py) — DP over prefixes with prefix sums S_i: dp[i] = c + b·S_i + max over j < i of (dp[j] − a·S_j² ... ) evaluated with a monotone convex hull trick: the candidate lines have slopes −2a·S_j, inserted in increasing order because a < 0 and S_j increases, and queries at S_i are also increasing, so a deque gives overall O(n). Verified on the sample and against the O(n²) DP on 120 random instances.

---
*Statement summarised from the task page. Copyright APIO 2010 organizer. Task used under fair use as a license was not specified.*
