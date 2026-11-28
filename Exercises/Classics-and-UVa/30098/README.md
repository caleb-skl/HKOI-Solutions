# 30098 — Generating Fast Permutation

Source: https://judge.hkoi.org/task/30098 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Your task is to generate all distinct permutations of a string. However, if the input strings are long, the generated list of permutations might be long. So, to cut down the time, you need to generate the permutations quickly.

## Input

The input consists of several lines. Each line contains a string to generate its permutations. The string may consist of lowercase letters only. The length of the string is from 1 to 10. Input is terminated by a line containing '#'.

## Output

For each input string, output all distinct permutations of the string in lexicographic order, each on its own line. Additionally, output a blank line after each string's permutations.

## Samples

Sample 1 input:
```
bca
#
```
Sample 1 output:
```
abc
acb
bac
bca
cab
cba

```

Sample 2 input:
```
aab
#
```
Sample 2 output:
```
aab
aba
baa

```

## Notes

The archived program sorts the string and repeatedly applies the next-permutation algorithm, which enumerates each distinct permutation exactly once, in lexicographic order, even with repeated letters. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
