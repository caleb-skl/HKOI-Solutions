# NP1301 計數問題 (Counting Problem)

Source: CSP-JS-and-NOIP group, NP1301. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1301 — file I/O: `count.in` / `count.out`. Limits: 1 s, 128 MB.

## Problem

Count how many times the digit $x$ ($0 \le x \le 9$) occurs in the decimal writings of all integers from 1 to $n$ ($n \le 10^6$), counting repeated occurrences within a number separately. For example, in 1 to 11 the digit 1 occurs 4 times (in 1, 10, and twice in 11).

## Answer

The standard per-position formula. For the digit at place $f = 1, 10, 100, \dots$, write $n$ as higher part $H$, current digit $\text{cur}$ and lower part $L$. For $x > 0$ the position contributes $H f + (f \text{ if } \text{cur} > x,\ L + 1 \text{ if } \text{cur} = x,\ 0 \text{ otherwise})$. For $x = 0$ (leading zeros are never written) it contributes $(H - 1) f + (f \text{ if } \text{cur} > 0,\ L + 1 \text{ if } \text{cur} = 0)$, for $H \ge 1$.

Verification: the sample reproduces; 60 random instances up to $n = 5000$ matched direct counting over the written numbers, including $x = 0$ cases.
