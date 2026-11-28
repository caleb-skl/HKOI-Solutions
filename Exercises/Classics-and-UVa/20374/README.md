# 20374 — Big Mod

Source: https://judge.hkoi.org/task/20374 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Calculate R = B^P mod M, for large values of B, P, and M, using an efficient algorithm.

## Input

Three integer values (in the order B, P, M) will be read one number per line. B and P are integers in the range 0 to 2147483647 inclusive. M is an integer in the range 1 to 46340 inclusive.

## Output

For each set of input, you should compute the value of R and print it on a line by itself.

## Samples

Sample 1 input:
```
3
18132
17
```
Sample 1 output:
```
13
```

## Notes

This is UVa 374. The page never states how input sets are terminated; the archived program reads triples until the input is exhausted and uses binary modular exponentiation (Python's built-in three-argument pow). Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
