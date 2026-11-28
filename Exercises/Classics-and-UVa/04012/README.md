# 04012 — Binary Lexicographic Sequence

Source: https://judge.hkoi.org/task/04012 · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

S is defined to be the set of all positive integers whose binary representation does not have consecutive 1's. Find the lexicographical order, i.e. the number of elements of S less than or equal to it, of the given number.

## Input

The input contains a positive integer less than 1 000 000 000.

## Output

The output should contains the lexicographical order. Output 0 if the number is not in set S.

## Samples

Sample 1 input:
```
17
```
Sample 1 output:
```
9
```
Note (on the page): The 8 numbers smaller than 17 in S are 1, 2, 4, 5, 8, 9, 10, 16.

Sample 2 input:
```
22
```
Sample 2 output:
```
0
```
Note (on the page): 10110 contains consecutive 1's.

## Notes

Despite the word "lexicographical", the page's own note shows the order is the ordinary numeric order: the answer for a member of S is its rank in S (how many elements of S are ≤ it), and 0 for a non-member. The counts are Fibonacci numbers: there are Fib(l) elements of S with bit length l, and Fib(r + 2) binary strings of length r with no consecutive 1s. The judge page alternates between two input bounds — "less than 1 000 000 000" on some loads and 1 ≤ N ≤ 10^100000 (a 100,000-digit integer) on others; the archived program uses arbitrary-precision integers and the same counting for either.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
