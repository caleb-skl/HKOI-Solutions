# C704 — Quick sort: analysis

Source: https://judge.hkoi.org/task/C704 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Run quick sort on the array, partitioning each sub-array a[l..r] with the procedure of C703 (pivot = last element) and recursing on a[l..i−1] and a[i+1..r], where i is the pivot position after partitioning. Output the sorted array, and the sum of the sizes of the sub-arrays that are quick sorted during the whole process. (See the Notes for how the samples pin down exactly which calls are counted.)

## Input

The first line contains a single integer N. The second line contains N integers.

## Output

The first line of the output contains the sorted array in non-decreasing order. The second line contains the sum of the sizes of the sub-arrays which are quick sorted during the whole quick sort process.

## Samples

Sample 1 input:
```
4
5 3 1 4
```
Sample 1 output:
```
1 3 4 5
8
```

Sample 2 input:
```
10
0 0 0 0 0 0 0 0 0 0
```
Sample 2 output:
```
0 0 0 0 0 0 0 0 0 0
55
```

Sample 3 input:
```
10
1 2 3 4 5 6 7 8 9 10
```
Sample 3 output:
```
1 2 3 4 5 6 7 8 9 10
55
```

Sample 4 input:
```
10
10 9 8 7 6 5 4 3 2 1
```
Sample 4 output:
```
1 2 3 4 5 6 7 8 9 10
55
```

Sample 5 input:
```
10
3 9 10 1 7 2 8 5 6 4
```
Sample 5 output:
```
1 2 3 4 5 6 7 8 9 10
30
```

## Constraints

1 ≤ N ≤ 100,000; −2147483648 ≤ a_i ≤ 2147483647. The page says the integers are distinct, but Sample 2 consists of ten 0s (see Notes).

## Notes

Which calls count is pinned down by the samples, not by the page's prose: the text says size-0/1 sub-arrays are "not counted" and describes the pivot as the first element, yet its own worked example partitions (5, 3, 1, 4) into (3, 1, 4, 5) — the last-element-pivot result from C703 — and Samples 2–4 give 55 = 10 + 9 + ... + 1, which counts size-1 calls. The archived program therefore sums the size of every quick_sort call with l ≤ r, using C703's last-element Lomuto partition; this reproduces all five samples (the worked example's calls have sizes 4, 2, 1, 1, also summing to 8 — its printed "4, 3 and 1" is another slip). The example also lists a call quick_sort(4, 4) for the right partition even though the pivot position it states is 3 (so the right partition starts at 4 — consistent). Worst case (already sorted input) the sum is N(N+1)/2 and the simulation is O(N^2); the program simulates the specified algorithm directly, as the task is an analysis of that algorithm. The judge rotated this task's statement between loads on 28 Nov 2026; an earlier variant is noted at the end of the Notes. The version archived here is the one that repeated on consecutive loads. The earlier variant asked only for the number of quick_sort calls (no sorted array) — a different quantity, although it coincidentally also gives 30 on the last sample's array.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
