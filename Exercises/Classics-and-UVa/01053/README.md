# 01053 — Longest Common Substring

Source: https://judge.hkoi.org/task/01053 · Time limit: 0.200 s · Memory limit: 256 MB

## Problem

Given two strings, what is the longest common substring of them? A substring is a contiguous sequence of characters in a string. If there are multiple longest common substrings, then output the one which occurs first in the first string.

## Input

The input consists of two lines. Each line consists of a string of lower case English letters. Both of them have at least 1 character and at most 1000 characters.

## Output

Output the longest common substring.

## Samples

Sample 1 input:
```
abcdexdf
debacd
```
Sample 1 output:
```
cd
```

## Constraints

Each string has between 1 and 1000 lowercase English letters.

## Notes

In the sample, "cd" and "de" are both common substrings of length 2; "cd" wins because it occurs first in the first string. The archived program builds a suffix automaton of the first string, scans the second string to find the maximum length, then returns the earliest substring of that length of the first string that also occurs in the second.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
