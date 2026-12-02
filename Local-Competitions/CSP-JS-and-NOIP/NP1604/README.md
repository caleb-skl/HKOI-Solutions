# NP1604 魔法陣 (Magic Array)

Source: CSP-JS-and-NOIP group, NP1604. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1604 — file I/O: `magic.in` / `magic.out`. Limits: 1 s, 512 MB.

## Problem

There are $m \le 40000$ items with values $x_i \in [1, n]$, $n \le 15000$ (the values are guaranteed to be generated uniformly at random). Items $a, b, c, d$ form a magic array iff $x_a < x_b < x_c < x_d$, $x_b - x_a = 2(x_d - x_c)$, and $x_b - x_a < (x_c - x_b)/3$. For every item, output how many magic arrays it appears in as the A, B, C and D item respectively.

Samples: one instance with 5 magic arrays (enumerated in the explanation), and the values $1..15$ giving 15 arrays; the statement notes every output column must sum to the total number of arrays.

## Answer

Count by value — all items sharing a value have identical counts. Fix the even gap $p = x_b - x_a = 2q$. Precompute, for this $p$,
$S(t) = \sum_{\gamma \ge t} \text{cnt}[\gamma]\,\text{cnt}[\gamma + q]$ (choices for the $(C, D)$ value pair with $C \ge t$) and
$T(t) = \sum_{\beta \le t} \text{cnt}[\beta - p]\,\text{cnt}[\beta]$ (choices for the $(A, B)$ value pair with $B \le t$).
The condition $x_c - x_b > 3p$ then gives, for each value $v$:
$A(v) \mathrel{+}= \text{cnt}[v{+}p]\, S(v + 4p + 1)$, $B(v) \mathrel{+}= \text{cnt}[v{-}p]\, S(v + 3p + 1)$, $C(v) \mathrel{+}= \text{cnt}[v{+}q]\, T(v - 6q - 1)$, $D(v) \mathrel{+}= \text{cnt}[v{-}q]\, T(v - 7q - 1)$.
Only $p < n/3$ can contribute, so the whole computation is $O(n^2)$ with 64-bit counts.

Verification: both samples reproduce; 60 random small instances matched a brute-force enumeration over all ordered item quadruples; at the maximal size the four output column sums are exactly equal, as the statement's invariant requires.
