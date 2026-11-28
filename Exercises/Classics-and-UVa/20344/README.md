# 20344 — Roman Digititis

Source: https://judge.hkoi.org/task/20344 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Most of us are familiar with the Roman numeral system. It has seven symbols: I, V, X, L, C, D, and M. The system is such that any number 1 to 3999 can be represented in Roman numerals, using the following rules:

- A symbol can be repeated up to three times, except that V, L, and D cannot be repeated.
- A smaller symbol may be placed before a larger symbol to indicate subtraction, but only I, X, and C can be used for subtraction, and only one smaller symbol can be used.
- The symbols I, X, C, and M can be subtracted from V, X, L, C, D, and M respectively, but only if the symbol is immediately before the larger symbol and the larger symbol is at most 10 times the smaller symbol.
- The system is based on the number 10, and the number 0 does not exist in the Roman numeral system.

Some people, however, suffer from Roman Digititis, an illness that makes them count the number of times each of the symbols I, V, X, L, and C appears in the Roman numerals for the numbers 1 to n, for a given n. Note that the symbols D and M are not counted, since the illness only affects the symbols I, V, X, L, and C. In this problem, n will be at most 99, so you can only count up to 99.

## Input

The input consists of a sequence of numbers n, one per line, each in the range 1 to 99, with a 0 indicating the end of input.

## Output

For each n, output a line "Problem n" followed by a line "i, v, x, l, c", where i, v, x, l, c are the numbers of times the symbols I, V, X, L, and C appear in the Roman numerals for the numbers 1 to n, respectively — in the sample's format, e.g. "1 i, 0 v, 0 x, 0 l, 0 c".

## Samples

Sample 1 input:
```
1
2
20
99
0
```
Sample 1 output:
```
Problem 1
1 i, 0 v, 0 x, 0 l, 0 c
Problem 2
3 i, 0 v, 0 x, 0 l, 0 c
Problem 20
28 i, 10 v, 14 x, 0 l, 0 c
Problem 99
140 i, 50 v, 150 x, 50 l, 10 c
```

## Constraints

1 ≤ n ≤ 99 (input terminated by 0).

## Notes

The archived program precomputes the symbol counts of every Roman numeral from 1 to 99 (standard subtractive notation: 4 = IV, 9 = IX, 40 = XL, 90 = XC) and answers each query from the prefix sums. Footer on the page: "Copyright ACM. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
