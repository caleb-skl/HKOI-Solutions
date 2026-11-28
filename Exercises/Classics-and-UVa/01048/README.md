# 01048 — Generating Fast Combinations

Source: https://judge.hkoi.org/task/01048 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a string s consisting of k letters, a combination is a string t of length k containing letters which are also in s, arranged in the same order as they appear in s. For example, 'adh' is a combination of 'abcdh', but 'dah' is not. (Note that the letters in s are distinct.) Please write a program to generate all combinations of size k of the given string s. A combination is a string consisting of k letters chosen from the input string. The combinations must be printed in lexicographical order.

## Input

The first line contains a string s. The second line contains an integer k (0 < k ≤ |s| ≤ 20). The input string contains only lowercase letters.

## Output

Output all combinations of size k of the given string s, one per line.

## Samples

Sample 1 input:
```
bcad
2
```
Sample 1 output:
```
ab
ac
ad
bc
bd
cd
```

Sample 2 input:
```
hkoi
3
```
Sample 2 output:
```
hik
hio
hko
iko
```

## Constraints

0 < k ≤ |s| ≤ 20; the letters in s are distinct lowercase letters.

## Notes

The statement's opening definition (letters "arranged in the same order as they appear in s") conflicts with its own samples: for s = bcad the combinations are printed as ab, ac, ad, bc, bd, cd — the combinations of the *sorted* letters in lexicographical order, not subsequences of bcad in its original order (which would start with bc, bd, cd, ad). The samples are followed here: sort the letters, then list the k-combinations in lexicographical order.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
