# 04990 — City Planning

Source: https://judge.hkoi.org/task/04990 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A bridge is a rectangle of width 1. It is built between two buildings in a city. Two buildings are said to be connected by a bridge if the bridge intersects a side of each building. A bridge can be horizontal or vertical. A network of bridges connects all the buildings if for any two buildings, there is a path between them using bridges and going through the interior of buildings. A path may pass through a building only at points where bridges connect to it. Note that a bridge may pass through a building but it cannot stop inside a building. Bridges cannot cross each other except at the point where they touch the side of a building. The total length of a network of bridges is the sum of the lengths of bridges. Find the minimum total length of a network of bridges connecting all the buildings in the city.

Specification:
- The city is of a size smaller than 1000 × 1000, with coordinates of all points ranging from 0 to 999 inclusive.
- The number of buildings is at least 2 and at most 100.
- Two integral coordinates, NE and SW corners, represent the position of each building.
- A bridge may be built if and only if it is horizontal or vertical of width 1 such that the bridge intersects a side of each building.
- The interior regions of any two buildings do not intersect.

## Input

First line: the number of buildings. Subsequent lines: the two coordinates of each building (four integers per line: the NE corner and the SW corner).

## Output

Single integer representing the minimum total lengths of the bridges OR the word FAIL if no such connection is possible.

## Samples

Sample 1 input:
```
3
50 40 10 20
100 80 75 60
90 30 80 10
```
Sample 1 output:
```
60
```

## Constraints

Coordinates range from 0 to 999 inclusive; the number of buildings is at least 2 and at most 100.

## Notes

The judge page alternates between two genuinely different versions of this task. The version archived here (buildings given by two corner coordinates, with a FAIL case) is the one seen on the later loads, and it is also the only version under which the sample output can be reproduced: the buildings are [10,50]×[20,40], [75,100]×[60,80] and [80,90]×[10,30]; a horizontal bridge of length 30 joins the first and third buildings (their y-ranges overlap), a vertical bridge of length 30 joins the second and third (their x-ranges overlap), totalling 60. (The other version reads each line as X, Y, W, H; under that reading only one direct bridge exists and the sample's 60 cannot be obtained.) In the archived model, a direct bridge joins two buildings exactly when their projections on one axis overlap by at least 1 (room for the width-1 bridge) — its length is then the gap on the other axis — and the answer is the weight of a minimum spanning tree of these bridges, or FAIL when the graph is disconnected. A bridge passing through a third building is never cheaper than ending bridges at that building, so pass-throughs do not change the optimum.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
