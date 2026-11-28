# 01702 — Online Ranking

Source: https://judge.hkoi.org/task/01702 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

LCM is bored and creates an annoying problem. He gives you a sequence of N integers, let's call them a_1, a_2, ..., a_n. He also defines the following:
- b_1 = a_1
- b_i = a_i + rank(b_{i-1})

He ask you to output all rank(b_i). Here rank(x) is defined as (1 + number of elements less then x).

## Input

The first line of the input is N. The second line consists of N integers, the i-th one is a_i.

## Output

Output N lines. On the i-th line, output rank(b_i).

## Samples

Sample 1 input:
```
4
2 3 4 1
```
Sample 1 output:
```
1
2
3
2
```

## Constraints

1 ≤ a_i ≤ 2 × 10^9; 1 ≤ N ≤ 5 × 10^5.

## Notes

The definition of rank does not say which elements are counted; the page's own worked explanation settles it — the elements are the b-values inserted so far (b_1, ..., b_i), so rank(b_i) = 1 + the number of earlier-or-equal-position b-values strictly smaller than b_i. The b sequence is 2, 4, 6, 4 for the sample, giving ranks 1, 2, 3, 2. Because b_i depends on rank(b_{i-1}), the values cannot be coordinate-compressed in advance; the archived program keeps the inserted values in a blocked sorted list supporting order statistics.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
