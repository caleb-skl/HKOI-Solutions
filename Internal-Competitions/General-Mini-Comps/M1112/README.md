# M1112 Expand

Source: [HKOI Online Judge — M1112](https://judge.hkoi.org/task/M1112) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

An expression is built from digits and brackets, where d(q) means the expansion of q repeated d times (d a single digit); a digit not immediately followed by '(' is a literal digit of the expansion. Parentheses may nest and may be empty, and a zero multiplier erases its bracket — none of this is spelled out in the statement, but all of it is shown by the samples. Given one valid expression (length ≤ 100), output the counts of digits 0–9 in the fully expanded result, as 10 integers on one line. (Each count is less than 2^31 − 1.)

Samples:

```
3714(56)2        ->  0 1 1 1 0 4 4 1 0 0     (expansion: 371565656562)
75()0(12)2(3(6)) ->  0 0 0 0 0 0 6 1 0 0     (expansion: 7666666)
```

## Answer

[solution.cpp](solution.cpp). A recursive-descent parser returns the digit-count vector of each subexpression instead of building the expansion: a literal digit contributes 1 to its own count, and a bracket's count vector is scaled by its multiplier and added in. Validated against naive string expansion on random generated expressions (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
