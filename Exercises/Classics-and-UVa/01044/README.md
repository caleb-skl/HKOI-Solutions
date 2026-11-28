# 01044 — LCY Machine

Source: https://judge.hkoi.org/task/01044 · Time limit: 3.000 s · Memory limit: 256 MB

## Problem

Dr. L has invented a strange machine called the LCY machine. It can be used to transform a positive integer into another positive integer. The machine uses bits to represent integers. For example, the machine can represent integers from 0 to 7 using 3 bits. Dr. L would like to know the minimum number of bits n required such that all integers from 0 to M can be represented by n bits. Note that the integer represented by n bits must be in the range [0, 2^n - 1].

## Input

The input contains a positive integer M (1 ≤ M ≤ 10^1000).

## Output

Output an integer n.

## Samples

Sample 1 input:
```
65535
```
Sample 1 output:
```
16
```

## Constraints

1 ≤ M ≤ 10^1000 (M has up to 1000 digits).

## Notes

The judge page alternates between two versions of this statement. The other version describes a Collatz-style process (even: divide by 2; odd: multiply by 3 and add 1) and asks how many distinct integers can be reached from x; it is inconsistent with the sample (starting from 65535, the Collatz trajectory visits far more than 16 distinct integers). The sample fits the version above exactly: 2^16 - 1 = 65535, so 16 bits are necessary and sufficient. The answer is simply the number of bits in the binary representation of M.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
