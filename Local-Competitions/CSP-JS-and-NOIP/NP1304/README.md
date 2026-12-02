# NP1304 車站分級 (Station Levels)

Source: CSP-JS-and-NOIP group, NP1304. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, under the Creative Commons Attribution-ShareAlike 4.0 International licence.)
Problem page: https://judge.hkoi.org/task/NP1304 — file I/O: `level.in` / `level.out`. Limits: 1 s, 128 MB.

## Problem

$n \le 1000$ stations on a line each have a level (minimum 1). Each of $m \le 1000$ trains stops at a given increasing list of stations; the rule is that if a train stops at station $x$, it must stop at every station between its first and last stops whose level is at least $\text{level}(x)$. All given trains satisfy the rule for the true (unknown) levels. Find the smallest possible number of distinct levels.

Samples: trains with stops $\{1, 3, 5, 6\}$ and $\{3, 5, 6\}$ need 2 levels; adding a train with stops $\{1, 5, 9\}$ raises the answer to 3.

## Answer

The rule says exactly: every non-stop station inside a train's interval has level strictly below *every* stop of that train — below the train's minimum stop level. Model each train by one auxiliary node $\tau$ with a strict edge ($+1$) from each of its non-stop stations to $\tau$ and a non-strict edge ($+0$) from $\tau$ to each of its stops. The minimum feasible level of each station is the longest path ending at it in this bipartite graph (acyclic because the input is guaranteed consistent), computed by a topological pass; the maximum station level equals the longest strict chain, which is the minimum possible number of distinct levels. This uses $O(\text{total interval length})$ edges instead of the quadratic non-stop × stop product.

Verification: both samples reproduce; 50 random consistent instances (random levels, then trains generated to satisfy the rule for them) matched the longest chain of the full pairwise constraint DAG (an edge from every non-stop to every stop).
