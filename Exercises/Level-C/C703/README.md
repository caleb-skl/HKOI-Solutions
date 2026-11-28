# C703 — Quick sort: partitioning

Source: https://judge.hkoi.org/task/C703 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Perform one partitioning step of quick sort on the whole array, using the procedure given on the page: the pivot p is the last element a[r]; indexes i and j both start at l; while j < r, if a[j] > p then only j advances, otherwise a[i] and a[j] are swapped and both i and j advance; finally a[r] and a[i] are swapped, moving the pivot to its correct position. Afterwards a[l..i−1] are ≤ p and a[i+1..r] are > p. (Here l = 1 and r = N.)

## Input

The first line contains a single integer N. The second line contains N integers.

## Output

Output the partitioned array in one line, the N integers separated by spaces.

## Samples

Sample 1 input:
```
4
5 3 1 4
```
Sample 1 output:
```
3 1 4 5
```

Sample 2 input:
```
5
7 2 -3 1 1
```
Sample 2 output:
```
-3 1 1 2 7
```

## Constraints

1 ≤ N ≤ 100,000; −2147483648 ≤ a_i ≤ 2147483647. The page says the integers are distinct, but Sample 2 contains the value 1 twice (see Notes).

## Notes

This is the Lomuto partition scheme. Two slips on the page: its step 2 says "If a[i] > p" although the element tested is a[j] (the worked example follows a[j]), and its Sample 2 input repeats the value 1 although the Input section promises distinct integers; the ≤ comparison used here handles duplicates exactly as the sample shows. The judge rotated this task's statement between loads on 28 Nov 2026; an earlier variant is noted at the end of the Notes. The version archived here is the one that repeated on consecutive loads. The earlier variant used the first element as the pivot and also output the final pivot index.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
