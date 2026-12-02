# NP1322 花匠 (Gardener)

Source: CSP-JS-and-NOIP group, NP1322. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1322 — file I/O: `flower.in` / `flower.out`. Limits: 1 s, 128 MB.

## Problem

$n \le 10^5$ plants stand in a row with heights $h_i$. Delete some plants so the kept sequence $g_1 \dots g_m$ satisfies condition A (every even position is a strict peak: $g_{2i} > g_{2i-1}$ and $g_{2i} > g_{2i+1}$) or condition B (every even position is a strict valley). Maximise the number kept.

Sample: $5\ 3\ 2\ 1\ 2$ keeps 3 (e.g. $5, 1, 2$, satisfying B).

## Answer

Conditions A and B say exactly that the kept sequence strictly alternates up/down — starting with an up-step for A, a down-step for B — so the task is the longest strict wiggle subsequence. The two-state scan computes it in $O(n)$: `up` is the best length of a valid sequence whose last step rises to the current plant, `down` the same for a fall; a rise sets `up = down + 1`, a fall sets `down = up + 1`, and equal heights change nothing (they can never be adjacent in a kept sequence).

Verification: the sample reproduces; 60 random small instances (with repeated heights) matched enumeration of all subsequences checked literally against conditions A and B.
