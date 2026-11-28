# 20825 — Walking on the Safe Side

Source: https://judge.hkoi.org/task/20825 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Square City is divided into regular blocks by two-way streets running north–south and east–west. Most street intersections are safe for pedestrians to cross; some are unsafe and are avoided by walkers. The entry to the city park is at the north-west corner of town and the railway station is at the south-east corner. Count the number of different paths from the park to the station that walk no more than the required number of blocks (i.e. shortest paths — only moving south or east) and avoid the unsafe intersections.

## Input

The input consists of multiple data sets. The first line of each data set contains two integers W and H (1 ≤ W, H ≤ 50): the numbers of east–west streets and north–south streets. Each of the following W lines starts with the number of an east–west street, followed by zero or more numbers of the north–south crossings (avenues) which are unsafe on that street; a line containing only the street number means that street has no unsafe intersections. The input is terminated by a data set with W = 0, H = 0.

## Output

For each data set, output the number of different shortest paths from the north-west corner (street 1, avenue 1) to the south-east corner (street W, avenue H) that avoid the unsafe intersections.

## Samples

Sample 1 input:
```
4 5
1
2 2
3 3 5
4
0 0
```
Sample 1 output:
```
4
```

## Notes

This is UVa 825. The judge page's own statement text does not match its data: the text printed on the page describes a different question (counting intersections that could be "disrupted" while keeping the city connected — that reading gives 16 for the sample data, not 4), while its input format (each street line starts with the street number followed by the unsafe avenues) and its sample are exactly those of UVa 825, and the path-counting dynamic program reproduces the sample answer 4 (unsafe intersections (2, 2), (3, 3) and (3, 5); the 7-block shortest paths avoiding them number exactly 4). The archived program implements the sample-consistent task above. Counts can be large, so it uses exact integer arithmetic. Footer on the page: "Copyright ACM ICPC 2010 Problemsetter. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
