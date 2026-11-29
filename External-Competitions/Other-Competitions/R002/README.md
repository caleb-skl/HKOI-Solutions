# R002 Power Strings

Source: [HKOI Online Judge — R002](https://judge.hkoi.org/task/R002) · Waterloo ACM 2002 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Treating concatenation of strings as multiplication, a^n means the string a repeated n times. For each given string s, find the largest n such that s = a^n for some string a.

## Input

The first line contains T (1 ≤ T ≤ 10). Each of the next T lines is one string s of printable characters, of length between 1 and 1,000,000.

## Output

For each test case, one line with the largest n.

## Samples

Input:
```
3
abcd
aaaa
ababab
```
Output:
```
1
4
3
```

## Answer

[solution.py](solution.py) — the smallest period of s is L − π[L−1] from the KMP prefix function; if it divides L the answer is L / period, otherwise 1. Verified on the sample and against brute force on 150 random strings.

---
*Statement summarised from the task page. Copyright Waterloo ACM 2002 organizer. Task used under fair use as a license was not specified.*
