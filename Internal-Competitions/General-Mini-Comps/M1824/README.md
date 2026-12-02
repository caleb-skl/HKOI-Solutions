# M1824 Internal Network

Source: [HKOI Online Judge — M1824](https://judge.hkoi.org/task/M1824) · Standard I/O, 1.000 s, 256 MB.

## Problem

N offices; office i can be upgraded to premium for c_i. Cables (u_i, v_i) can be built for w_i. Any two premium offices communicate for free (the premium set is a clique); communication also travels along built cables. Find the minimum total cost that makes all offices mutually reachable, or −1 if impossible. (N, M ≤ 10^5; costs up to 10^9.)

In fact it is never impossible: upgrading every office always works, so −1 is unreachable.

## Samples

```
3 3 / 10 10 1 / cables (1 2 1)(1 3 20)(2 3 20) -> 12
3 3 / 1 1 1 / all cables 20 -> 3
8 7 / 999999 999998 832 715 625 526 428 999997 / path cables -> 222222
```

## Answer

[solution.cpp](solution.cpp) — Take the minimum of two candidates:

- **Cables only:** the cable MST, if the cables connect all offices.
- **Premium:** an MST over the cables plus a hub node 0 whose edge (0, i) of weight c_i means "upgrade i" — valid only when the hub degree is at least 2 (a single premium office gains nothing). If the hub MST has degree exactly 1, no premium solution can win: removing its hub edge leaves a cable spanning tree of cost T* − c_x, and every degree ≥ 2 solution is itself a hub spanning tree, hence costs ≥ T*. So in that case the cable MST (which must exist) is the answer.

Note the subtlety: a cable-only solution is *not* a spanning tree of the hub graph (node 0 is left isolated), so the hub MST alone can be worse than the cable MST — both candidates are needed. Verified against all three samples and an exhaustive premium-subset brute force on 500 random small graphs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
