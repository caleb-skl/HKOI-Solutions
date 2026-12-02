# PL25H Hurricane Signal

Source: La-Salle-Pui-Ching-PC group, PL25H. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25H — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

Heung Shing is at $H = (H_x, H_y)$; a hurricane at $C = (C_x, C_y)$ moves in a straight line whose direction is uniform on $[D - U, D + U]$ degrees. A Hurricane Signal is issued iff the hurricane ever comes within Euclidean distance 1 (inclusive) of $H$. Output the probability (relative/absolute tolerance $10^{-6}$). Coordinates lie in $[-1000, 1000]$; $0 \le D < 360$; $0 < U < 90$.

Samples: $H = (3,2)$, $C = (2,1)$, $D = 45$, $U = 75$ → $0.6$; $H = (-1,3)$, $C = (1,1)$, $D = 210$, $U = 15$ → $0$; $H = (-1,3)$, $C = (4,-2)$, $D = 120$, $U = 12$ → $0.213754265$.

## Answer

If $|HC| \le 1$ the signal is already issued: probability $1$. Otherwise the ray from $C$ meets the unit disc around $H$ iff its direction lies within $\arcsin(1/|HC|)$ of the direction from $C$ to $H$. The answer is the length of the intersection of that hit interval with $[D - U, D + U]$ (angles taken modulo $360°$ — the program tests the three shifts of the hit interval by $-360°, 0°, +360°$, of which at most one can overlap since both intervals are narrower than $180°$), divided by $2U$.

For sample 1: the hit interval is $45° \pm \arcsin(1/\sqrt 2) = [0°, 90°]$, intersecting $[-30°, 120°]$ in $90°$ out of $150°$, giving $0.6$. Sample 3: hit interval $135° \pm \arcsin(1/\sqrt{50}) \approx [126.87°, 143.13°]$, intersecting $[108°, 132°]$ in $\approx 5.130102°$ out of $24°$.

Verification: all three samples reproduce to the printed precision; 60 random instances matched a fine angular-sampling estimate (400,000 directions each) within sampling error.
