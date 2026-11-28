# 01050 — Bin Packing

Source: https://judge.hkoi.org/task/01050 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You have N objects to be packed in some identical bins. Each of the bins has the same capacity C and can hold objects of total volume not exceeding C. Given the volume V_i of each object, at least how many bins are needed to pack all N objects?

## Input

The first line of the input contains two integers N and C separated by a space (1 ≤ N ≤ 40, 1 ≤ C ≤ 200). The second line contains N integers V_i (1 ≤ V_i ≤ C, 1 ≤ i ≤ N). V_i represents the volume of the i-th object.

## Output

The output consists of a line containing an integer which is the minimum number of bins required to pack all objects.

## Samples

Sample 1 input:
```
5 50
10 20 30 50 20
```
Sample 1 output:
```
3
```

## Constraints

1 ≤ N ≤ 40; 1 ≤ C ≤ 200; 1 ≤ V_i ≤ C.

## Notes

The archived program solves the problem exactly: objects are placed largest-first by depth-first search over bins, with symmetry breaking between bins of equal remaining capacity, a first-fit-decreasing initial bound, and a volume lower bound for pruning.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
