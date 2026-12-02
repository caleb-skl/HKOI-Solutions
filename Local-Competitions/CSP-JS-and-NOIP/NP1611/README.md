# NP1611 玩具謎題 (Toy Riddle)

Source: CSP-JS-and-NOIP group, NP1611. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1611 — file I/O: `toy.in` / `toy.out`. Limits: 1 s, 512 MB.

## Problem

$n \le 10^5$ toy figures stand in a circle, listed anticlockwise, each facing the centre (0) or outwards (1), with a distinct occupation. Starting from toy 1, follow $m \le 10^5$ instructions $(a_i, s_i)$: $a_i = 0$ means count $s_i$ toys to the **left** of the current toy, $a_i = 1$ to the **right**. Left and right depend on facing: an inward-facing toy's left is clockwise and its right anticlockwise; an outward-facing toy's are the opposite. Output the occupation of the toy reached after all instructions.

Samples: the story example ends at `writer`; a second sample ends at `y`.

## Answer

Direct simulation: with positions numbered anticlockwise, an instruction moves the current position by $+s_i$ or $-s_i$ modulo $n$, where the sign is $-$ for (facing in, left) and (facing out, right), and $+$ otherwise.

Verification: both samples reproduce, following the printed step-by-step traces.
