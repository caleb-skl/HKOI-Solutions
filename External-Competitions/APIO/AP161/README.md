# AP161 Boat

Source: [HKOI Online Judge — AP161](https://judge.hkoi.org/task/AP161) · APIO 2016 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N boating schools along a river, numbered 1 to N. School i may send no boats at all, or send any number of boats from a_i to b_i inclusive. The numbers of boats sent must be strictly increasing with the school number, considering only the schools that send boats. Count the number of ways the schools can send boats, given that at least one school sends boats, modulo 1,000,000,007.

## Input

The first line contains the integer N. Each of the next N lines contains a_i and b_i for school i, with 1 ≤ a_i ≤ b_i ≤ 10^9.

## Output

One integer: the number of valid choices modulo 1,000,000,007.

## Samples

Input:
```
2
1 2
2 3
```
Output:
```
7
```

(Only one school sending: 2 + 2 = 4 ways; both sending: (1,2), (1,3), (2,3) = 3 ways.)

## Subtasks

1. (9 points) N ≤ 500 and a_i = b_i for all i.
2. (22 points) N ≤ 500 and the sum of (b_i − a_i) is at most 10^6.
3. (27 points) N ≤ 100.
4. (42 points) N ≤ 500.

## Answer

[solution.py](solution.py) — coordinate-compress all a_i and b_i + 1 values into elementary segments inside which the set of schools covering the segment is constant. Sweeping the segments in increasing order, G[i] counts the valid assignments of the first i schools using values below the current segment. Within a segment of length L, a chain of r active schools can choose its r increasing values in C(L, r) ways; chain weights are accumulated school by school. The answer is G[N] − 1 (excluding the empty choice). Verified on the sample and against brute-force enumeration on 150 random small instances.

---
*Statement summarised from the task page. Copyright APIO 2016 organizer. Task used under fair use as a license was not specified.*
