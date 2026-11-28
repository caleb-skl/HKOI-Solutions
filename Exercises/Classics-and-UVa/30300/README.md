# 30300 — Ecological Premium

Source: https://judge.hkoi.org/task/30300 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

German farmers are given a premium depending on the conditions at their farmyard. For a farmyard of size X square metres with Y animals, the premium is the number of animals times the square metres per animal, multiplied by the farmer's friendliness towards his animals (a positive integer). Equivalently: the farmyard is divided into cells of 1 square metre, each animal gets a cell, and the premium is the number of animals times the number of cells per animal, times the friendliness. Either way the premium of one farmer works out to size × friendliness. Write a program that computes the total premium of a test case.

## Input

The first line contains an integer n (< 20), the number of test cases. Each test case starts with a line containing the number of farmers f (1 ≤ f ≤ 1000), followed by f lines, each with three integers: the size of the farmyard (1 ≤ size ≤ 100000), the number of animals (1 ≤ animals ≤ 100000), and the friendliness of the farmer (1 ≤ friendliness ≤ 1000).

## Output

For each test case, print the summed premium of all its farmers on a single line.

## Samples

Sample 1 input:
```
3
5
1 1 1
2 2 2
3 3 3
2 3 4
8 9 2
3
9 1 8
6 12 1
8 1 1
3
10 30 40
9 8 5
100 1000 70
```
Sample 1 output:
```
38
86
7445
```

## Notes

This is UVa 10300. The animals cancel out of the formula ((size / animals) × animals = size), so the answer is simply the sum of size × friendliness over the farmers; the samples confirm this (third case: 10×40 + 9×5 + 100×70 = 7445). The page also says "Input is terminated by end of file" although the first line already gives the number of cases; the archived program reads exactly the n given cases. The Output section calls the total a "summed burden" although the statement calls it a premium.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
