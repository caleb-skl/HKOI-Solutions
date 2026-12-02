# NP1321 積木大賽 (Block Competition)

Source: CSP-JS-and-NOIP group, NP1321. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1321 — file I/O: `block.in` / `block.out`. Limits: 1 s, 128 MB.

## Problem

A building of width $n \le 10^5$ starts empty. One operation chooses a contiguous interval and raises every pile in it by 1 (choosing a single pile is the length-1 case). Find the minimum number of operations to reach target heights $h_i \le 10^4$.

Sample: heights $2\ 3\ 4\ 1\ 2$ need 5 operations (e.g. intervals $[1,5], [1,3], [2,3], [3,3], [5,5]$).

## Answer

The minimum is $h_1 + \sum_{i > 1} \max(0, h_i - h_{i-1})$: scanning left to right, every rise of $d$ forces $d$ new operations to begin at or before that pile, and every drop lets open intervals end for free; the greedy that starts operations exactly at rises achieves the bound.

Verification: the sample reproduces; 25 random tiny height profiles matched BFS over height vectors.
