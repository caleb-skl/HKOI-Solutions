# 30253 — Series-Parallel Networks

Source: https://judge.hkoi.org/task/30253 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Count two-terminal series-parallel networks. A two-terminal network is series-parallel if it can be obtained iteratively as follows: a single edge is two-terminal series-parallel; if G1 and G2 are two-terminal series-parallel, so is the network obtained by identifying their sources and their sinks (parallel composition); and so is the network obtained by identifying the sink of G1 with the source of G2 (series composition). Two nodes can be connected by multiple edges. Networks are regarded as equivalent not only topologically but also under interchange of elements in series, and under interchange of elements in parallel. Given N, count the number of two-terminal series-parallel networks containing exactly N edges. For example, for N = 4 there are exactly 10.

## Input

The one line of input contains an integer N (1 ≤ N ≤ 30) specifying the number of edges in the network.

## Output

Print a line containing the number of two-terminal series-parallel networks that can be obtained using exactly N edges.

## Samples

Sample 1 input:
```
15
```
Sample 1 output:
```
1399068
```

## Notes

Let a(n) be the count, s(n) the count of networks whose outermost composition is a series composition, and b(m) = a(m) − s(m) the count of networks that are not series compositions (a single edge or a parallel composition). A series composition is a multiset of at least two b-networks (series interchange makes the order of the factors irrelevant), and by the series/parallel symmetry the parallel compositions are counted by the same s(n), so a(n) = [n = 1] + 2·s(n). The archived program computes s(n) iteratively for n = 1…30 with a multiset (stars-and-bars) dynamic program over the block sizes; s(n) only involves b(m) for m < n, so the iteration is well-founded. It reproduces a(4) = 10 and the sample a(15) = 1399068. The equivalence diagrams on the page are images only. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
