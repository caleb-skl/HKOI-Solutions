# T123 Telepathy Card Game

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T123). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Two players each hold N cards: N − 1 increase cards (positive integers) and exactly one half card. The friend plays first, the players alternate, and the friend's play order is fixed and known in advance; I may order my own hand freely. An increase card adds its value to a shared pool; a half card halves the pool if it is even and leaves it unchanged if it is odd (it does NOT round down). Output the maximum achievable final pool value. N ≤ 1000 (with values ≤ 10,000 in the largest subtask). Time limit 1 s, memory 256 MB.

Samples: friend 36 6 −2 1, mine −2 2 14 18 → 48; friend 8 4 −2, mine −2 12 16 → 26.

## Answer

The friend makes no decisions, so the only choice is my card order. Fix the turn p on which I play my half card, and let h_f be the position of the friend's half card. The two halvings split the game into three phases; the friend's phase sums F0, F1, F2 and my per-phase card quotas c0, c1 are then determined by p. With my phase sums m0, m1 (and m2 = M − m0 − m1, M my total), the final pool is h(h(F0 + m0) + F1 + m1) + F2 + m2 where h(v) = v/2 for even v and v for odd v. Writing s01 = m0 + m1, K = F0 + F1 and loss = (F0 + m0) − h(F0 + m0) (0 when F0 + m0 is odd, else (F0 + m0)/2), the value equals F2 + M + φ with φ = K − loss when K + s01 − loss is odd, and φ = (K − loss − s01)/2 when it is even. So for each p only extremal achievable (m0, s01) pairs matter, and they come from three min-plus DPs over my cards, indexed by (c0, c1, m0 mod 4, s01 mod 2): the minimum m0 (gives the best first-case φ via loss), the minimum of 3m0 + 2m1 (gives loss + s01 = (F0 + W)/2 for the even second case), and the minimum s01 (for the odd second case). The answer is the maximum over all p.

Validation: both samples reproduce, and 300 randomised small games (N ≤ 7) match a brute force over all permutations of my hand. At the maximum size (N = 1000, values ≤ 10,000) the DP takes about 22 s locally — above the judge's 1 s limit, so the largest subtask is solved correctly but not within its time limit; subtasks 1–3 sizes run instantly. Nothing was submitted to the judge; solutions are written and tested locally only.
