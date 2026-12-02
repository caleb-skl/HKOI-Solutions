# M1111 Smallest and Largest

Source: [HKOI Online Judge — M1111](https://judge.hkoi.org/task/M1111) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given a positive integer N (without leading zeroes), rearrange its digits to form the largest possible number and the smallest possible number, with no leading zeroes. Output the largest on line 1 and the smallest on line 2. N can be as large as 10^500000 — up to 500,001 digits — so it must be handled as text.

Sample: `32042` → largest `43220`, smallest `20234`.

## Answer

[solution.cpp](solution.cpp). Count the digits. Largest: all digits in descending order. Smallest: the smallest non-zero digit first, then all the zeroes, then the remaining digits in ascending order. Both are built directly from the counts, so the running time is linear in the number of digits. Validated against a sorting-based reference on 200 random digit strings (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
