# C702 — Merge sort

Source: https://judge.hkoi.org/task/C702 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Merge sort divides an array a[l..r] into a[l..mid] and a[mid+1..r], sorts the left sub-array first, then the right, then merges them. If the array size is odd, the left sub-problem is 1 larger than the right one. Without actually merging, record the merges: whenever a[l..r] is to be merged, output the two sub-arrays as l1 r1 l2 r2 with l1 = l, r1 = mid, l2 = mid + 1, r2 = r, in the order the merges happen. (For example, merging a[1..6] outputs `1 3 4 6`.)

## Input

The first line contains a single integer N, the size of the array.

## Output

Output N − 1 lines, each containing 4 integers l1, r1, l2, r2: the two sub-arrays that are merged, in the order of merging.

## Samples

Sample 1 input:
```
3
```
Sample 1 output:
```
1 1 2 2
1 2 3 3
```

Sample 2 input:
```
6
```
Sample 2 output:
```
1 1 2 2
1 2 3 3
4 4 5 5
4 5 6 6
1 3 4 6
```

Sample 3 input:
```
4
```
Sample 3 output:
```
1 1 2 2
3 3 4 4
1 2 3 4
```

## Constraints

2 ≤ N ≤ 100.

## Notes

With mid = (l + r) // 2, an odd-sized interval gives the left half one extra element, as the statement requires. The merges are emitted in post-order (left sub-array, right sub-array, then the merge). The judge rotated this task's statement between loads on 28 Nov 2026; an earlier variant is noted at the end of the Notes. The version archived here is the one that repeated on consecutive loads. The earlier variant also gave the array values and described the output differently, but its sample numbers were identical.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
