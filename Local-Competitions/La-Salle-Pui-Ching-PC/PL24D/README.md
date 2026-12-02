# PL24D Damage Calculator

Source: La-Salle-Pui-Ching-PC group, PL24D. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24D — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

Each of $N$ attacking Pokermon has an Atk value $A_i$ and four attacks, each with a base power BP and one of five elemental types (Fire, Water, Grass, Electric, Ground). For each of $Q$ queries giving a defender's type $T$ and Def value $D$, print the maximum over all Pokermon and attacks of $\text{BP} \times \text{Atk} / \text{Def} \times \text{TypeEffectiveness}(\text{attack type}, T)$, with absolute/relative error under $10^{-6}$. ($N, Q \le 2\times10^4$.)

The TypeEffectiveness chart (rows = attack type, columns = defender type, in the order Fire, Water, Grass, Electric, Ground) is printed on the problem page as an image:

- Fire: 1/2, 1/2, 2, 1, 1
- Water: 2, 1/2, 1/2, 1, 2
- Grass: 1/2, 2, 1/2, 1, 2
- Electric: 1, 2, 1/2, 1/2, 0
- Ground: 2, 1, 1/2, 2, 1

## Answer

Damage factorises as $(A_i \times \text{BP}) \times \text{effectiveness} / D$, so for each of the five attack types only the single best value of $A_i \times \text{BP}$ over all attacks of that type can ever win. Precompute those five maxima once; each query then tries five candidates. Effectiveness values are handled doubled (0, 1, 2, 4) to stay in integers until the final division.

Verification: both samples reproduce exactly (24.0000000000, and 22.5185185185 / 17.5483870968 / 86.8571428571 — sample 2 exercises the Ground, Fire and Water defender columns, including Electric's 0 against Ground).
