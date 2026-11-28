# E4631 — Grid Border without Repeated Corners

Source: https://judge.hkoi.org/task/E4631 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Print the values on the border of an h × w grid in clockwise order starting from the top-left corner, without repeating any corner: the top row left to right, then the right column (excluding the top-right corner), then the bottom row right to left (excluding the bottom-right corner), then the left column bottom to top (excluding both corners). (Note: the page's Sample 3 for a 1 × 3 grid shows "5 6 7 6 5", which repeats values and contradicts the task's own title and rule; it matches the page's starter program, whose second loop condition uses `or` instead of guarding the single-row case. The archived program follows the stated rule — each border cell once — so for that input it prints "5 6 7".)

## Input

Line 1: h and w. Then h lines, each with w integers.

## Output

Print all border values on a single line, separated by a single space.

## Constraints

- 1 ≤ h, w ≤ 100
- -1,000 ≤ each grid value ≤ 1,000

## Samples

### Sample 1

Input:
```
3 3
1 2 3
4 5 6
7 8 9
```

Output:
```
1 2 3 6 9 8 7 4
```

### Sample 2

Input:
```
2 4
1 2 3 4
5 6 7 8
```

Output:
```
1 2 3 4 8 7 6 5
```

### Sample 3

Input:
```
1 3
5 6 7
```

Output:
```
5 6 7 (per the stated rule; the page shows 5 6 7 6 5 — see the note above)
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
