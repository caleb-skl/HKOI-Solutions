# S251 — Path of Fortune

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S251 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Alice holds R red and B blue cards and faces Q decisions in order. Each decision offers two options: discard a red card (R), discard a blue card (B), or pay x tokens (T-x). A colour option is invalid once that colour's cards run out; if both options of a decision are invalid she loses. Minimise the total tokens paid to survive all Q decisions, or output −1.

## Answer

Forced decisions first: (R, R) consumes a red, (B, B) a blue, (T-x, T-y) costs min(x, y). If the forced reds exceed R or the forced blues exceed B, the answer is −1.

The key observation is that **order does not matter beyond the totals**: cards are only consumed, so in any prefix the number of reds used is at most the final total; a static assignment of the flexible decisions is feasible iff total reds used ≤ R and total blues used ≤ B. (For an (R, B) decision, the total used before it is at most the final total minus 1 ≤ R + B − 1, so at least one colour is still in hand.) The flexible decisions are: (R, B) — must spend one card of either colour; (R, T-x) — spend a red or pay x; (B, T-x) — spend a blue or pay x.

For the (R, T) options, paying for a chosen number px of them is cheapest when paying the px smallest x (spend cards on the expensive ones); likewise for (B, T). Feasibility needs px ≥ |X| − R′, py ≥ |Y| − B′ (R′, B′ = cards left after forced decisions) and px + py ≥ |X| + |Y| + nRB − R′ − B′ (enough spare cards for the (R, B) decisions); if that total exceeds |X| + |Y| the answer is −1. The prefix-sum costs are convex (marginals are the sorted x's, nondecreasing), so after the forced payments the extra payments are filled greedily with the cheapest remaining marginal from either side.

Verified against the three samples and against a brute-force DP over (reds left, blues left) on 300 random small instances.
