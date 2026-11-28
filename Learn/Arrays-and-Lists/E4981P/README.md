# E4981P — Mark Multiples of One Prime (Python)

Source: https://judge.hkoi.org/task/E4981P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The array prime has indices 0 to N, initially all True. Set prime[0] and prime[1] to False (0 and 1 are not prime). Then mark the multiples of P as not prime: for each multiple m of P with 2P ≤ m ≤ N, set prime[m] to False — P itself is not marked. Print the array as a single line of 1s and 0s (1 for True, 0 for False) with no spaces, from index 0 to N. Complete the TODO section of the supplied program. (On a first load the sample outputs appeared with the leading "00" missing; the stable version on reload, consistent with the rule, is archived.)

## Input

Line 1: N. Line 2: P, a prime.

## Output

Print a single line of N+1 characters, each '1' or '0', with no spaces; the i-th character corresponds to prime[i].

## Constraints

- 2 ≤ N ≤ 100
- 2 ≤ P ≤ N
- P is prime

## Samples

### Sample 1

Input:
```
4
2
```

Output:
```
00110
```

### Sample 2

Input:
```
10
3
```

Output:
```
00111101101
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
