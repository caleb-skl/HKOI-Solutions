# PL25I Interesting PuiLaTiu

Source: La-Salle-Pui-Ching-PC group, PL25I. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25I — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

PuiLaTiu was first held in 2016, skipped 2020, and is held yearly thereafter, so the edition held in year $y \ge 2021$ is number $y - 2016$ (the 5th was in 2021, the 9th in 2025). An edition is **interesting** when both its year and its edition number are perfect squares. Given $2021 \le L \le R \le 10^9$, count the interesting editions held in years $L$ to $R$.

Samples: `2021 2025` → 1 (2025 = 45², edition 9 = 3²); `2026 2030` → 0; `2100 2199` → 1 (2116 = 46², edition 100 = 10²).

## Answer

A year $y = t^2$ with edition $y - 2016 = s^2$ needs $t^2 - s^2 = 2016$, i.e. $(t - s)(t + s) = 2016$. There are only finitely many interesting years in all of history: the program enumerates the factor pairs of 2016 once (keeping pairs of equal parity so that $t, s$ are integers), collects the resulting years, and counts those in $[L, R]$. Over the whole input range there are exactly 12.

Verification: all three samples reproduce.
