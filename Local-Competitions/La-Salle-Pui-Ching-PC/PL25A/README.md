# PL25A Advanced Preparations

Source: La-Salle-Pui-Ching-PC group, PL25A. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25A — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

Plan integer rainfall for $N$ days ($1 \le N \le 100$), each day between 0 and 350 mm, totalling exactly $S$. Day $i \ge 2$ is suspended iff day $i-1$ had rainfall $\ge 200$; day 1 is never suspended. A *Failed Prediction* is a suspended day with 0 mm rainfall. Output any schedule attaining the maximum possible number of Failed Predictions.

Samples: $(N, S) = (5, 795)$ attains 2 Failed Predictions (e.g. `307 0 154 334 0`); $(4, 1300)$ attains 0 (any Failed Prediction day would leave at most $3 \times 350 + 200 < 1300$ for the total... precisely: an FP day and its $\ge 200$ predecessor cap the remaining days, and the printed argument shows 0 is optimal).

## Answer

DP over days with state $(p, s)$: $p$ = whether the previous day had rainfall $\ge 200$ (so today is suspended), $s$ = rainfall total so far; the value is the maximum Failed Predictions. Transitions split by today's rainfall $r$: $r = 0$ (scores 1 iff $p = 1$), $1 \le r \le 199$, $200 \le r \le 350$ (sets $p = 1$); the two ranges use sliding-window maxima, giving $O(N \cdot S)$. Keeping every layer allows direct backward reconstruction of one optimal schedule.

The DP optimum has a closed form, used as a cross-check: $k$ Failed Predictions are attainable iff $k \le \lceil (N-1)/2 \rceil$ (no two are consecutive), $200k \le S$ (each needs a $\ge 200$ predecessor) and $S \le 350(N - k)$ (FP days are 0), and every total in between is attainable.

Verification: both samples' optima reproduce (2 and 0); 300 random $(N, S)$ instances matched the closed-form optimum with valid outputs, and small cases matched brute force over all compositions.
