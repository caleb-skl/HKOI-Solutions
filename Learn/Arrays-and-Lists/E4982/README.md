# E4982 — Mark Multiples of Prime Candidates

Source: https://judge.hkoi.org/task/E4982 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Run the Sieve of Eratosthenes marking step: the array prime has indices 0 to N, initially all True. Set prime[0] and prime[1] to False. Then for each candidate p from 2 to N, if prime[p] is still True, mark its multiples as not prime: for each multiple m of p with 2p ≤ m ≤ N, set prime[m] to False (p itself is not marked). Print the array as a single line of 1s and 0s with no spaces, from index 0 to N. Complete the TODO section of the supplied program.

## Input

One line: an integer N.

## Output

Print a single line of N+1 characters, each '1' or '0', with no spaces; the i-th character corresponds to prime[i].

## Constraints

- 2 ≤ N ≤ 100

## Samples

### Sample 1

Input:
```
4
```

Output:
```
00110
```

### Sample 2

Input:
```
10
```

Output:
```
00110101001
```

### Sample 3

Input:
```
2
```

Output:
```
001
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
