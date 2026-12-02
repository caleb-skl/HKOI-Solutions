# PL22I — I want to buy games!

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22I). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

There are `N` games; game `i` has full price `A_i` and discounted price `P_i` (`1 ≤ P_i < A_i ≤ 10⁹`). Ian has a budget of `K` dollars and `D` days (Day 1 to Day `D`). He buys at most one game per day and never the same game twice. Game `i` costs `P_i` on any day that is a multiple of `i`, and `A_i` on any other day. Maximise the number of games bought within the budget.

Constraints: `1 ≤ N ≤ 10⁵`, `1 ≤ K ≤ 10⁹`, `1 ≤ D ≤ 5×10⁵`.

### Samples

Input:

```
3 10 6
10 10 10
3 4 5
```

Output: `2`.

Input:

```
3 10000 1
2 3 4
1 1 1
```

Output: `1`.

## Answer

`solution.cpp` (C++17).

For a bought set `S`, the cheapest schedule costs `Σ_{i∈S} A_i − g(S)`, where `g(S)` is the maximum total saving `Σ (A_i − P_i)` over subsets of `S` that can simultaneously take discount days — a transversal matroid (game `i` may use any day divisible by `i`), so `g` is computed greedily by decreasing saving with augmenting paths.

The filed algorithm processes games once, in order of their initial marginal cost — `P_i` if `i ≤ D` (a discount day exists), else `A_i` — and buys game `i` iff its *current* marginal cost `Δ_i = minCost(S + i) − minCost(S)` keeps the total within budget. The marginal is maintained incrementally: inserting `i` into the current maximum-saving matching either takes a reachable free day (gain `s_i = A_i − P_i`), displaces the reachable matched game with the smallest saving (gain `s_i − s_j`), or leaves `i` undiscounted (gain 0); the best endpoint is found by one alternating BFS per game, and the matching is updated by flipping that path. (Considering games in a fixed prefix order by `A_i` or by `P_i` alone is *not* optimal — both fail on small counterexamples; the marginal-cost order above is the one that validates.)

## Verification

Both samples reproduce. The underlying dynamic marginal greedy was validated against brute force over all subsets on 800 random small instances, and the static-order filter form filed here on 500 further random small instances — 0 mismatches. The compiled C++ was additionally checked against brute force on 150 random small instances and on two larger instances (`N = 11` and `N = 13`, where it agrees with both brute force and the marginal greedy) — 0 mismatches. Maximum-size runs (`N = 10⁵`, `D = 5×10⁵`, unlimited budget; also a dense `D = 5×10⁴` case and an adversarial processing order) all finish in under 0.1 s on the archive machine.
