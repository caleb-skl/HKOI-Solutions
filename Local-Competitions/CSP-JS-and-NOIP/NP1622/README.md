# NP1622 蚯蚓 (Earthworms)

Source: CSP-JS-and-NOIP group, NP1622. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1622 — file I/O: `earthworm.in` / `earthworm.out`. Limits: 1 s, 512 MB.

## Problem

$n \le 10^5$ worms have lengths $a_i \le 10^8$. For $m \le 7 \times 10^6$ seconds: the longest worm (length $x$) is cut into pieces $\lfloor px \rfloor$ and $x - \lfloor px \rfloor$ with $p = u/v$ (a zero piece is kept), and every *other* worm grows by $q \le 200$. Output the pre-cut lengths at seconds $t, 2t, \dots$, and then the final lengths of all $n + m$ worms in descending order at ranks $t, 2t, \dots$ (a line with nothing to output is still printed, empty).

Samples: with $n = 3$, $m = 7$, $q = 1$, $p = 1/3$ and lengths $3, 3, 2$, the cut lengths are $3, 4, 4, 4, 5, 5, 6$ and the final lengths $6, 6, 6, 5, 5, 4, 4, 3, 2, 2$; variants with $t = 2$ and $t = 9$ exercise the subsampling and the empty first line.

## Answer

Three queues with a global growth offset. A worm's actual length is $\text{stored} + q \cdot (\text{seconds elapsed})$; the initial worms sorted descending form the first queue, and the two pieces of each cut go into two further queues with $\text{stored} = \text{piece} - q \cdot (\text{current second})$. Each piece queue is non-increasing in stored value — consecutive cut lengths grow by at most $q$, which is exactly absorbed by the offset — so the longest worm is always at one of the three fronts, and after $m$ seconds the final ranking is a three-way merge. All arithmetic is 64-bit, with the cut $\lfloor u x / v \rfloor$ computed in `__int128`.

Verification: all three samples reproduce, including the empty line; 200 random small instances matched a direct heap simulation.
