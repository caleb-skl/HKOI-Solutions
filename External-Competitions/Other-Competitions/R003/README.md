# R003 Road Construction

Source: [HKOI Online Judge — R003](https://judge.hkoi.org/task/R003) · CCC 2007 Stage 2 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A connected network of roads joins n tourist attractions. Roads pass over or under each other, never meeting between attractions, so the network is a plain graph. When any single road is closed for construction, travel between every pair of attractions must still be possible. Find the minimum number of new roads to build so that the final network has this property — in graph terms, so that it has no bridges.

## Input

The first line contains n and r (3 ≤ n ≤ 1000, 2 ≤ r ≤ 1000). Each of the next r lines contains v and w, the attractions joined by a road. There is at most one road per pair, and the given network is connected.

## Output

One integer: the minimum number of new roads.

## Samples

Input:
```
10 12
1 2
1 3
1 4
2 5
2 6
5 6
3 7
3 8
7 8
4 9
4 10
9 10
```
Output:
```
2
```

Input:
```
3 3
1 2
2 3
1 3
```
Output:
```
0
```

## Answer

[solution.py](solution.py) — find all bridges (DFS lowlink), contract each 2-edge-connected component; the bridges form a tree, and pairing up its leaves shows the minimum number of added edges is ⌈leaves/2⌉ (0 when the graph is already bridgeless). Verified on both samples and against brute-force search over added-edge sets on 60 random small graphs.

---
*Statement summarised from the task page. Copyright CCC 2007 Stage 2 organizer. Task used under fair use as a license was not specified.*
