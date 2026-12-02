# M1011 Benford's Law

Source: [HKOI Online Judge — M1011](https://judge.hkoi.org/task/M1011) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

One line of text is given (at most 200 characters). An integer in the text is a maximal string of digits delimited by spaces or by the beginning/end of the line — digits embedded in a word (such as the 2010 in "HKOI2010") do not count. Count the distinct integer values by their first digit: each distinct value is counted once, however often it recurs. For each first digit that occurs, in increasing order, output one line `d count`. All integers fit in a signed 32-bit integer and none has leading zeros.

Sample input (one line): `Our unofficial statistics in 2010 shows that 99 percents of contestants attempt problem1 first but this situation may change after 2010 as people will learn from their mistakes`

Sample output:

```
2 1
9 1
```

(2010 occurs twice but is counted once; the 1 in "problem1" is embedded in a word and does not count.)

## Answer

[solution.cpp](solution.cpp). Split the line on spaces; a token counts iff it consists entirely of digits. Distinct values are deduplicated in a set (parsed as integers), and each new value increments the bucket of its first character — which is its first digit, since there are no leading zeros. Validated against an independent Python reference on 200 random lines mixing words, embedded digits, punctuation-adjacent numbers and repeats (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
