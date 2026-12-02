# NP1704 跳房子 (Hopscotch)

Source: CSP-JS-and-NOIP group, NP1704. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1704 — file I/O: `jump.in` / `jump.out`. Limits: 2 s, 256 MB.

## Problem

$n$ cells lie on a line at increasing distances $x_i$ from the start, cell $i$ carrying score $s_i$ (which may be negative, despite the input section's wording). Starting from position 0, each jump must land on a cell to the right, and the player may stop at any time, banking the sum of the visited cells' scores. Spending $g$ coins makes every jump length lie in $[d - g, d + g]$, except that lengths are at least 1 (so for $g \ge d$ the range is $[1, d + g]$). Find the smallest $g$ for which a score of at least $k$ is attainable, or $-1$ if it is unattainable for every $g$. Constraints: $n \le 5 \times 10^5$, $d \le 2000$, $x_i, k \le 10^9$, $|s_i| \le 10^5$.

Samples: the 7-cell instance with $d = 4$ gives 2 for $k = 10$ (path $2, 5, 10, 13, 17, 20$ scoring 15) and $-1$ for $k = 20$ (the positive scores sum to 18).

## Answer

Feasibility is monotone in $g$ (the jump interval only widens), so binary search the smallest feasible $g$. For a fixed $g$ with jump range $[L, R]$, let $\mathrm{dp}[i]$ be the best total of a path ending at cell $i$: $\mathrm{dp}[i] = s_i + \max\{\mathrm{dp}[j] : L \le x_i - x_j \le R\}$, with the extra option $s_i$ when the start can jump directly to $i$ ($L \le x_i \le R$). The predecessor set is a sliding window over the distance-sorted cells, maintained with two pointers and a monotone deque, so each feasibility check is $O(n)$. A preliminary check at a huge $g$ (where every increasing subsequence is a legal path) decides the $-1$ case.

Verification: both samples reproduce; 300 random small instances matched an $O(n^2)$ brute force that scans $g$ upward from 0; a maximum-size instance ($n = 5 \times 10^5$) runs in about 0.5 s.
