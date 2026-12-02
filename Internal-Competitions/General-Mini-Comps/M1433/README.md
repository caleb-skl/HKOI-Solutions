# M1433 Watching Movies

Source: [HKOI Online Judge — M1433](https://judge.hkoi.org/task/M1433) · Standard I/O.

## Problem

m people hold 50-dollar bills and n hold 100-dollar bills; a ticket costs 50, so a 100-holder can be served only when the office already holds a 50 for change — in the queue order, at every prefix the number of 100s served is at most the number of 50s served. Count the orders in which all m + n distinct people can buy tickets. Multiple test cases (m, n ≤ 50), input ends with `0 0`; output `Test #i:` followed by the answer. (The sample itself uses n = 0 despite the stated 1 ≤ n bound.)

## Answer

[solution.cpp](solution.cpp). The valid type sequences are counted by the ballot / reflection principle: C(m+n, n) − C(m+n, n−1) = (m−n+1)/(m+1) · C(m+n, n) (0 if n > m). Multiplying by m! · n! for the distinct people and using C(m+n, n) · m! · n! = (m+n)! gives the closed form **(m+n)! · (m−n+1) / (m+1)**. No modulus is given and (100)! has 158 digits, so the computation uses a small exact big integer (base 10^9 limbs, multiply/divide by small ints).

Validated against permutation enumeration for all small (m, n) and against Python big-integer factorials for all 2,600 pairs with m, n ≤ 50. Samples: → 6, 18, 180.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
