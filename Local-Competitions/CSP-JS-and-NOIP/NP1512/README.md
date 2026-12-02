# NP1512 信息傳遞 (Message Passing)

Source: CSP-JS-and-NOIP group, NP1512. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1512 — file I/O: `message.in` / `message.out`. Limits: 1 s, 128 MB.

## Problem

$n$ pupils play a message game: pupil $i$ always passes to pupil $T_i$ ($T_i \ne i$). Initially everyone knows only their own birthday; in each round everyone simultaneously tells their target everything they currently know. The game ends as soon as someone hears their own birthday from another pupil. Output the number of rounds played ($n \le 200000$).

Sample: $T = [2, 4, 2, 3, 1]$ gives 3 (the cycle $2 \to 4 \to 3 \to 2$).

## Answer

A pupil's birthday can only return to them by travelling around a directed cycle of the functional graph $i \to T_i$, and it first returns after exactly one traversal of that cycle; pupils not on a cycle never hear their own birthday. So the answer is the length of the shortest directed cycle. Remove nodes in topological order (indegree elimination); the surviving nodes are exactly the cycle nodes, and each cycle's length is measured by walking it.

Verification: the sample reproduces; 200 random small functional graphs matched a direct round-by-round simulation with explicit knowledge sets.
