# 01022 — Ranklist

Source: https://judge.hkoi.org/task/01022 · Time limit: 3.000 s · Memory limit: 256 MB

## Problem

Generate a ranklist of students from their scores: sort by score in descending order; in case of a tie, output the records in alphabetical order (by name).

## Input

The first line contains an integer N (1 ≤ N ≤ 30000). Each of the N records consists of two lines: the student's name (at most 10 characters) and the score (between 0 and 65535).

## Output

One line per student: the name and the score separated by a space, sorted as described.

## Samples

Sample 1 input:
```
5
tcchung
14005
cylee
16128
cmliu
18824
wppang
16736
kftsang
14336
```
Sample 1 output:
```
cmliu 18824
wppang 16736
cylee 16128
kftsang 14336
tcchung 14005
```

## Constraints

1 ≤ N ≤ 30000; names have at most 10 characters; scores are between 0 and 65535. (Credits: TSE Chi Yung, 2003-03-07.)

## Notes

"Alphabetical order" is implemented as ordinary string (codepoint) order; the page does not define it further and the sample has no tie to illustrate it.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
