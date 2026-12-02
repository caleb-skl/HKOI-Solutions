# NP1413 飛揚的小鳥 (Flappy Bird)

Source: CSP-JS-and-NOIP group, NP1413. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1413 — file I/O: `bird.in` / `bird.out`. Limits: 1 s, 128 MB.

## Problem

A bird crosses a plane of length $n \le 10^4$ and height $m \le 1000$, starting at any integer height at $x = 0$. Each step moves right by 1: at position $x$ the player may click $t \ge 1$ times to rise to $\min(m, h + t X_x)$, or not click and fall to $h - Y_x$. Reaching height 0, or touching a pipe, fails; a pipe at position $P$ with gap edges $L, H$ requires the height at $P$ to satisfy $L < h < H$ strictly. If the bird can reach $x = n$, output `1` and the minimum total clicks; otherwise output `0` and the maximum number of pipe gaps it can pass.

Samples: the first instance is completable with 6 clicks (`1 / 6`); in the second, every route dies at the pipe at $x = 9$ (the best arrival height there is exactly $H = 4$, which touches the pipe), so the answer is `0 / 3`.

## Answer

DP over positions: $dp[h]$ is the minimum clicks to arrive at the current position with height $h$ (all heights $1..m$ start at cost 0). For each step, the fall transition is direct; the rise transition first computes the *click closure* within the position — seed $C[\min(m, h + X)] = dp[h] + 1$ and relax in one ascending pass $C[\min(m, h + X)] = \min(C[\cdot], C[h] + 1)$, which is exact because rise edges go from lower to higher heights (the cap at $m$ aside) — then merges $C$ into the next layer. Pipe positions filter heights to the open interval $(L, H)$. If $x = n$ is reached, its minimum is the answer; otherwise the number of pipes at positions up to the furthest reachable position is reported. $O(n \cdot m)$ overall.

Verification: both samples reproduce; 80 random small instances matched a Dijkstra search over $(x, h)$ states with explicit click counts.
