# PC2522 Rock, Paper, Scissors, Minus One

Source: CityU-HKSC group, PC2522. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2522 — standard I/O. Limits: 2 s, 256 MB.

## Problem

Over $N$ rounds the opponent's two hands are known in advance ($L_i, R_i$). Each round both players show two symbols, then each withdraws one hand; only the remaining symbols play. In each of $Q$ scenarios you must use exactly $X$ Rocks, $Y$ Papers and $Z$ Scissors across all $2N$ hands. As the statement puts it, you can guarantee a win in a round if you can play at least one hand that beats both of the opponent's hands — your kept symbol must beat whichever hand the opponent keeps. Maximise the number of guaranteed rounds per scenario.

Samples: rounds $\{R,R\}, \{P,P\}, \{S,P\}$ with $(X,Y,Z) = (2,2,2)$ give 2; rounds $\{P,P\}, \{P,P\}, \{S,S\}, \{S,S\}$ with $(3,1,4)$ give 4.

## Answer

No symbol beats two distinct symbols, so a round can be guaranteed only when the opponent's hands agree: $\{R,R\}$ needs one Paper, $\{P,P\}$ needs one Scissors, $\{S,S\}$ needs one Rock. The other hand in such a round, and both hands in mixed rounds, are unconstrained filler, so the three symbol budgets never interact: the answer per scenario is $\min(\#RR, Y) + \min(\#PP, Z) + \min(\#SS, X)$, after one counting pass over the rounds.

Verification: both samples reproduce; 60 random small instances match a subset-enumeration brute force over guaranteeable rounds.
