# D401 — Sieve of Eratosthenes

Source: https://judge.hkoi.org/task/D401 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Find all prime numbers less than or equal to N, using the Sieve of Eratosthenes: list the integers from 2 to N; starting with p = 2, mark the multiples of p from 2p to N (p itself is not marked); repeatedly take the smallest unmarked number greater than p as the next prime and mark its multiples; the numbers remaining unmarked are the primes. (An earlier load showed the constraint as 1 ≤ N ≤ 100000; the stable version is archived.)

## Input

An integer N.

## Output

Output all prime numbers less than or equal to N, one per line.

## Constraints

- 2 ≤ N ≤ 10^7

## Samples

### Sample 1

Input:
```
30
```

Output:
```
2
3
5
7
11
13
17
19
23
29
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
