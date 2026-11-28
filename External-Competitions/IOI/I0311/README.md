# I0311 - Trail Maintenance

Source: HKOI Judge — IOI 2003 "Trail Maintenance" (External Competitions / IOI). Time limit 1.000 s; memory limit 64 MB.

## Problem

There are N fields (1 ≤ N ≤ 200). Over W weeks (1 ≤ W ≤ 6,000), one new trail between two fields, with a given length, is discovered each week. After each discovery, output the minimum total length of a set of trails, chosen from all trails discovered so far, that connects every field to every other — i.e. the weight of the minimum spanning tree of all trails seen so far — or -1 if the fields are not yet all connected.

## Sample

Input:

```
4 6
1 2 10
1 3 8
3 2 3
1 4 3
1 3 6
2 1 2
```

Output: `-1, -1, -1, 14, 12, 8` (one per line).

## Answer

See `solution.py`: the spanning forest is maintained incrementally — a new trail either joins two trees, or replaces the heaviest trail on the cycle it creates if it is lighter. Verified on the sample and against Kruskal's algorithm recomputed from scratch after every week on random inputs.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
