# C600 — Happy String

Source: https://judge.hkoi.org/task/C600 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Alice loves happy strings! The n-th happy string is denoted s(n). The first five are: s(1) = a; s(2) = aba; s(3) = abacaba; s(4) = abacabadabacaba; s(5) = abacabadabacabaeabacabadabacaba. Given n, output s(n). (Hint from the page: observe how s(n + 1) is formed from s(n).)

## Input

The input consists of an integer n.

## Output

Output the n-th happy string s(n).

## Samples

Sample 1 input:
```
3
```
Sample 1 output:
```
abacaba
```

## Constraints

1 ≤ n ≤ 22.

## Notes

s(n + 1) = s(n) + (the n-th letter) + s(n): s(2) = a + b + a, s(3) = aba + c + aba, and so on. The length of s(n) is 2^n − 1, so s(22) has about 4.2 million characters.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
