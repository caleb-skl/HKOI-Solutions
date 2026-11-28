# 30513 — Bangladesh Sequences

Source: https://judge.hkoi.org/task/30513 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A sequence of length N of upper case letters from A to O is called a Bangladesh sequence if any one of the following rules is followed:
a. If any two characters are equal. (So ABAD is a Bangladesh sequence according to this rule.)
b. If the absolute value of the difference of position of any two characters is equal to the absolute value of the difference of their values. (So ABCD is one: positions of A and B differ by 1, and their values differ by 1.)
c. If the absolute value of the difference of position of any two characters is equal to the absolute value of the difference of values of any two other characters. (So ABCDEF is one: positions of A and D differ by 3, and the values of C and F differ by 3.)

Given, for each position, the set of letters that can be used there, count the total number of Bangladesh sequences that can be generated. Any letter in a position's set may be used; if a set has only one letter, that letter must be used.

## Input

The first line contains an integer N (1 ≤ N ≤ 15), the length of the sequences. The next N lines contain the sets of letters: a line containing "?" means all letters can be used in that position (see the note below); otherwise the line is a string of the letters (from A to O) that can be used in that position; a letter appearing more than once counts once.

## Output

Print the number of Bangladesh sequences on a line by itself.

## Samples

Sample 1 input:
```
4
AB
?
CD
?
```
Sample 1 output:
```
64
```

Sample 2 input:
```
4
AB
?
?
?
```
Sample 2 output:
```
128
```

## Notes

The page is inconsistent about "?": the Input section defines it as all letters from A to O, but the samples only work if "?" stands for the four letters A–D (Sample 1: 2 × 4 × 2 × 4 = 64 and Sample 2: 2 × 4 × 4 × 4 = 128 are the total numbers of combinations, and indeed every such sequence satisfies one of the rules), and the page's own explanation of Sample 1 says the other positions "can contain any letter between A and D". The archived program therefore expands "?" to A–D, and counts total combinations minus the "bad" sequences (all letters distinct, no pair satisfying rule b, and no pair of pairs satisfying rule c). Rule c is very permissive: if two letters differ by d with 1 ≤ d ≤ N−2, there are at least two positional pairs with difference d, so rule c is unavoidable — the counting backtracking only continues while all pairwise letter differences are at least N−1, which keeps it tiny; a final check handles difference exactly N−1, which only the first/last position pair may realise without rule c holding.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
