# M1964 Injection

Source: [HKOI Online Judge — M1964](https://judge.hkoi.org/task/M1964) · Standard I/O, 1.000 s, 256 MB.

## Problem

A rooted tree (root 1) has M medicine nodes; the input lists them as b_1, …, b_M (b_i is the node carrying medicine number i; the numbers follow DFS order). A permutation f is given. The medicine of type i starts at b_i, and its destination is the node b_{f(i)}. Every second, each medicine moves one edge along the shortest path to its destination. When two medicines attempt to move to the same node at the same time, one is injected with a serum and changes type: the medicine that changes is the one whose current node is closer to the root; on a tie of depths, the one moving up wins and the other changes; if both move in the same direction, either may win. A medicine of type i that is injected becomes type f(i) — the type current at the moment of change — and heads to the new type's destination. A stationary medicine can also be forced to change by one moving into its node. Find the minimum total time until every medicine is at its destination, over all free tie choices.

## Samples — two usable, five corrupted

Sample 1 (two nodes, f = swap) → 1: the medicines swap; if the up-moving medicine wins the head-on conflict, the down-moving one changes to type 2 while staying at node 1 — which is exactly type 2's destination — and the winner arrives at node 1, finishing in 1 second. Sample 2 (f = identity) → 0.

Samples 3–7 as printed on the page cannot be valid inputs at all: they state M = 6, 8, 8, 10, 10 with N = 5 (medicine nodes are distinct tree nodes, so M ≤ N), and their b lines repeat values although the constraints require b_i distinct. They are reproduced in the research notes verbatim; no solution can be checked against them.

## Answer — a documented interpretation

[solution.py](solution.py) — The statement's conflict mechanics are not fully pinned down by the text (for example, exactly where an injected medicine stands, and how long move chains interact). This program implements the following concrete reading, which reproduces Samples 1 and 2:

- Tokens are grouped each second by their target node (a staying token targets its own node); a head-on swap (two tokens targeting each other's current node) is also a conflict, as Sample 1 requires.
- In each conflict, one token wins and proceeds; the others stay in place and change type t → f(t). The winner is the token whose current node is farthest from the root; ties go to a token moving up; remaining ties are the free choices.
- The minimum total time over free choices is found by BFS over (position, type) states for M ≤ 9; larger inputs use the first winner choice greedily.

Simplifications to be aware of: a swap loser stays in place while the winner moves into its node, so the process end is judged per token (Sample 1's fast branch relies on exactly this), and conflicts are resolved per target group / swap pair rather than as one global chain resolution. Random small cases all terminate under this reading, but with the middle samples corrupted there is no way to validate the interpretation further — it is archived as the best literal reading, not as a verified solution.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
