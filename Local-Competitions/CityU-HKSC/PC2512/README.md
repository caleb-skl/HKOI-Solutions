# PC2512 Weather Report

Source: CityU-HKSC group, PC2512. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2512 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Temperatures $T_1 \le T_2 \le \dots \le T_N$ ($N \le 10^5$) over consecutive days. A day is cold if $T_i \le T_{cold}$ and hot if $T_i \ge T_{hot}$ (with $T_{cold} < T_{hot}$; at least one cold and one hot day are guaranteed). Find the smallest number of days between a hot day and a cold day — the index difference, as the statement's worked example fixes it (day 1 to day 4 counts as 3).

Samples: answer 8 for thresholds $9/33$ and temperatures $6\ 8\ 12\ 15\ 17\ 25\ 29\ 32\ 32\ 33\ 33\ 34$; answer 3 for the worked example $9\ 20\ 31\ 32\ 35$ with thresholds $10/32$.

## Answer

Since the sequence is non-decreasing, cold days form a prefix and hot days a suffix, so the closest pair is the last cold day and the first hot day; the answer is the difference of their indices, found in one scan.

Verification: both samples reproduce; random small instances match the $O(N^2)$ all-pairs minimum.
