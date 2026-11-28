# 01002 — A Counting Problem

Source: https://judge.hkoi.org/task/01002 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a string of characters, count the number of occurrences of a given target string in it. Overlapping occurrences are counted separately: for example, in `ababab` the target `abab` occurs 2 times. The string and the target string consist of lower-case letters only. (The page has no separate Input/Output sections; the format follows the description and sample.)

## Input

Line 1: the string to be searched. Line 2: the target string.

## Output

A single integer: the number of (possibly overlapping) occurrences of the target string in the string.

## Samples

Sample 1 input:
```
abcdefabcghiabcabcjklmnlabcw
abc
```
Sample 1 output:
```
5
```

## Constraints

The string and the target string consist of lower-case letters only. No length bounds are stated on the page.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
