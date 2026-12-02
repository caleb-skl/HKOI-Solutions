# NP2014 貪吃蛇 (Greedy Snake)

Source: CSP-JS-and-NOIP group, NP2014. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP2014 — file I/O: `snakes.in` / `snakes.out`. Limits: 2 s, 256 MB. (The page prints no constraints or subtask table.)

## Problem

$n$ snakes have stamina values $a_i$; snake $x$ is stronger than $y$ iff $a_x > a_y$, or $a_x = a_y$ and $x > y$. Each round, the strongest snake may either eat the weakest snake — its stamina drops by the victim's and the victim leaves the game — or refuse, ending the duel at once. Every snake is perfectly rational and lexicographically prefers (1) not being eaten, then (2) eating as many other snakes as possible. There are $T$ test cases: the first gives the whole array; each later case gives point updates to the previous case's array. Output the number of survivors in each case.

Samples: $[11, 14, 14]$ leaves 3, and after updates to $[5, 6, 25]$ leaves 1; $[13, 31, 33, 39, 42]$ leaves 5, and after updates to $[7, 10, 24, 48, 50]$ leaves 3.

## Answer

Play can only ever follow the **always-eat chain** — the deterministic sequence in which the strongest eats the weakest every round — cut at the first refusal, because the victim is forced and the only choice is eat-or-stop. A snake eats iff it survives the optimal continuation (and then strictly prefers eating, gaining at least one meal). The continuation after any eat is again the chain cut at its own first refusal, which gives a backward criterion: scan the chain from the last eat to the first, maintaining the set of victims of the eats that *will* happen before the next refusal; an eater belonging to that set refuses (it would be eaten), and the set resets. The first refusal in forward order ends the game; if no eat is refused, one snake remains.

The chain is simulated with two lazy priority queues (strongest / weakest, with version stamps), $O(n \log n)$ per test case; the backward pass is $O(n)$.

Verification: both samples reproduce; the chain-plus-refusal rule and the implementation were checked against an independent recursive game solver (full backward induction over game states) on hundreds of random small instances, including multi-case update sequences, zero stamina values and ties.
