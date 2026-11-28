# 10016 — Power Network

Source: https://judge.hkoi.org/task/10016 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

We are given a power network consisting of N nodes and M edges. Nodes are labelled 0, 1, …, N − 1. Each node u is either a power station, a dispatcher or a consumer. Each edge {u, v} (u ≠ v) is a power line between u and v, with capacity l_{u,v} = l_{v,u} ≥ 0. Let c_max be a given non-negative integer.

For each node u, let s(u) be the power supplied at u, p(u) be the power produced at u, and c(u) be the power consumed at u. Here s(u) ≥ 0 and p(u) ≥ 0 are given integers, and we can decide c(u) (for a consumer u) in the range [0, min{s(u), c_max}]. Note that c(u) = 0 if u is not a consumer.

Then the total power delivered at u is defined as d(u) = s(u) + p(u) − c(u). For a power station u, p(u) > 0 and d(u) = s(u) + p(u). For a dispatcher u, p(u) = c(u) = 0 and d(u) = s(u). For a consumer u, p(u) = 0 and d(u) = s(u) − c(u). Note that it is possible that d(u) < 0.

We can decide s(u) ≥ 0 for each node u and c(u) for each consumer u, as long as they satisfy the following requirements:

- Σ_u s(u) = Σ_u p(u)
- For each node u, 0 ≤ s(u) ≤ d_max (d_max is a given positive integer).
- For each edge {u, v}, the flow on the edge is bounded by its capacity.
- For each node u, d(u) = s(u) + p(u) − c(u).

Our goal is to make the total power consumption of all consumers, con = Σ_{u consumer} c(u), as much as possible.

## Input

The first line contains three integers N, M and c_max. The next N lines each contain five integers: u s(u) p(u) c(u) d(u) — the value of d(u) in the input is the value of d(u) as defined above for the given s(u), p(u), c(u). The next M lines each contain three integers u, v and l_{u,v}.

## Output

Output a single integer, the maximum total power consumption of all consumers, con.

## Samples

Sample 1 input:
```
6 7 10
0 0 4 0 4
1 2 2 0 4
2 6 0 0 6
3 4 0 2 2
4 5 0 1 4
5 3 0 3 0
0 2 10
1 2 10
1 3 10
2 3 10
2 4 10
3 5 10
4 5 10
```
Sample 1 output:
```
6
```

Sample 2 input: as Sample 1 except that node 2's line is `2 5 0 2 2` (node 2 a consumer). Sample 2 output on the page:
```
22
```

## Constraints

1 ≤ N ≤ 100000, 0 ≤ M ≤ 100000, 0 ≤ c_max ≤ 10^9, 0 ≤ s(u), p(u), c(u) ≤ 10^9, 0 ≤ l_{u,v} ≤ 10^9, 0 ≤ d_max ≤ 10^9.

## Notes

The statement as printed on the judge is not fully self-consistent, and this archive flags the problems rather than hiding them. (1) The bound d_max is used ("0 ≤ s(u) ≤ d_max") but no d_max value appears anywhere in the input format or the samples. (2) The edge requirement is stated only in outline; no explicit flow variable or flow-conservation equation is given. (3) Sample 2's output 22 is impossible under the stated rules: total consumption is at most Σ s(u) = Σ p(u) = 6. (4) In Sample 2, node 2's input line violates the page's own definition d(u) = s(u) + p(u) − c(u) (5 + 0 − 2 = 3, not 2). The archived program implements the natural max-flow reading of the problem: power stations supply p(u) into the network, edges carry flow up to their capacities (in either direction), each consumer (a node with p(u) = 0 and c(u) > 0 in the input) can absorb at most c_max, and the answer is the maximum flow — which reproduces Sample 1 (6, the total production, since all capacities are loose). Footer on the page: "Copyright HKOI. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
