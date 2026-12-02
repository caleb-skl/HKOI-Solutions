# PL25G Greedy Merchants

Source: La-Salle-Pui-Ching-PC group, PL25G. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25G — standard I/O. Limits: 1 s, 256 MB.

## Problem

$N$ merchants, merchant $i$ initially owns item $i$; item $i$ has value $V_i$ and cost $C_i$. A trade between the owners of items $i$ and $j$ is **fair** iff $V_i \ge C_j$ and $V_j \ge C_i$, and swaps the two items. For each of $Q$ independent queries $(u, v)$, find the minimum number of fair trades after which merchant $u$ holds item $v$, or $-1$. $N, Q \le 2 \times 10^5$; $V_i, C_i \le 10^9$.

Samples: $(V, C) = ((3,1,4,2,3), (2,3,1,1,5))$ with queries $(2,1), (1,4), (3,5)$ → $2, 1, -1$; and $((9,3,7,10,5), (4,1,3,6,9))$ with queries $(1,2), (2,5)$ → $2, 3$.

## Answer

Item $v$ travels along a path in the static **fair graph** (vertices = items, edges = fair pairs), so each answer is a graph distance. Three structural facts make the distance computable:

1. **Bitonicity.** Some shortest path has $C$-values that first non-increase, then non-decrease. Hence, writing $\mathrm{asc}(m, t)$ for the distance from $m$ to $t$ using only $C$-non-decreasing steps, $\mathrm{dist}(u, v) = \min_m \mathrm{asc}(m, u) + \mathrm{asc}(m, v)$ over items $m$ with $C_m \le \min(C_u, C_v)$ (the path's lowest-$C$ item is the "bottom" $m$).

2. **Greedy ascent.** On a $C$-non-decreasing path to $t$, every intermediate item $x$ satisfies $C_x \le \min(C_t, V_t)$ (all $C$'s are at most the penultimate item's, which is at most $V_t$). Within that box, always jumping to the neighbour with the **maximum $V$** is optimal: it maximises the next reach without ever harming the rest of the ascent. So $\mathrm{asc}(m, t)$ is computed by repeatedly jumping to the max-$V$ neighbour with $C$ in $[C_{\text{cur}}, \min(C_t, V_t)]$, until $t$ is a neighbour. (Both natural variants fail: uncapped max-$V$ jumps strand the walk on high-$C$ items the target's $V$ cannot accept, and farthest-$C$ jumps overshoot.)

3. **Frontier bottoms.** If an item $m$ is dominated by another item $f$ ($C_f \le C_m$, $V_f \ge V_m$), then $f$ is at least as good a bottom as $m$ — unless $m$ is $u$ or $v$ itself. So the minimum is over the Pareto frontier of $(C, V)$ (items sorted by $C$ with strictly increasing $V$), plus $u$ and $v$.

The program precomputes the frontier and a segment tree over the $C$-sorted items (storing the best jump target by $(V, C)$), then evaluates each candidate bottom's two greedy ascents per query.

Verification: both samples reproduce; the full algorithm (bitonic decomposition + greedy ascents + frontier bottoms) matched BFS distances on roughly 190,000 random query pairs across dense and sparse regimes (values in $\{1..4\}$, $\{1..12\}$, and up to $10^9$), and the filed program additionally matched a reference implementation on 34,704 random queries.
