# NP1603 海港 (Harbour)

Source: CSP-JS-and-NOIP group, NP1603. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1603 — file I/O: `port.in` / `port.out`. Limits: 1 s, 512 MB.

## Problem

$n \le 10^5$ ships arrive at strictly increasing times $t_i \le 10^9$; ship $i$ carries $k_i$ passengers with given nationalities ($\sum k_i \le 3 \times 10^5$). For each ship $i$, output the number of distinct nationalities among all passengers on ships $p$ with $t_i - 86400 < t_p \le t_i$ — the 24 hours ending at ship $i$'s arrival, with the lower bound **strict**.

Samples: three ships at $t = 1, 2, 10$ give 3, 4, 4; a second sample with ships at $t = 1, 3, 86401, 86402$ gives 3, 3, 3, 4 (the ship at $t = 1$ has left the window by $t = 86401$).

## Answer

Sliding window: keep a queue of the ships inside the current window and a frequency count per nationality. For each new ship, first drop queued ships with $t_p \le t_i - 86400$ (decrementing counts), then add the new ship's passengers; the answer is the number of nationalities with a positive count. $O(\sum k_i)$ total.

Verification: both samples reproduce; 200 random instances matched a brute-force recount per ship.
