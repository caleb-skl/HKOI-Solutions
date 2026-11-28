# D109 — Segment Intersection

Source: https://judge.hkoi.org/task/D109 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are two line segments on the number line: the first from l1 to r1, the second from l2 to r2. The length of the intersection is the length of the overlapping part. Calculate the length of the intersection of the two segments. (Note: an earlier load on 28 Nov 2026 showed a different variant that only asked whether the segments intersect, outputting 'Intersect' or 'Not intersect'; the version archived here is the stable one seen on repeated loads, in which segments sharing an endpoint have intersection length 0.)

## Input

The first line contains l1 and r1; the second line contains l2 and r2.

## Output

If the two segments intersect (including sharing an endpoint), output the length of the intersection. If they do not intersect, output 'Not intersect'.

## Constraints

- 1 ≤ l1 < r1 ≤ 10^9
- 1 ≤ l2 < r2 ≤ 10^9

## Samples

### Sample 1

Input:
```
1 6
3 7
```

Output:
```
3
```

### Sample 2

Input:
```
5 10
1 5
```

Output:
```
0
```

### Sample 3

Input:
```
7 10
1 5
```

Output:
```
Not intersect
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
