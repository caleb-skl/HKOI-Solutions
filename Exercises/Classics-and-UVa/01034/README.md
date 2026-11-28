# 01034 — Arithmetic with Parenthesis

Source: https://judge.hkoi.org/task/01034 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Evaluate arithmetic expressions made of single-digit operands (0–9), the operators `+`, `*` and `^` (power), and parentheses. Precedence: parentheses first, then power, then multiplication, then addition. The power operator is right-associative: a^b^c means a^(b^c). The operands of `^` are never both zero, and every result is at most 32767.

## Input

The first line contains an integer N (1 < N < 10), the number of expressions. Each of the following N lines contains one expression of at most 100 characters, possibly with parentheses.

## Output

N lines, each containing the value of one expression, in the input order.

## Samples

Sample 1 input:
```
4
1+2
3*5
3^3
1+(2*4)^2
```
Sample 1 output:
```
3
15
27
65
```

## Constraints

1 < N < 10; each expression has at most 100 characters; operands are single digits 0–9; results are at most 32767. (Credits: LAW Wing Hei, 2003-03-15.)

## Notes

This is 01033 with parentheses added at the top of the precedence order; the two pages are otherwise nearly identical (same limits, same right-associativity of `^`).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
