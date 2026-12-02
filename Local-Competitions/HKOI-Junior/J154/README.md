# J154 Father's Will

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J154). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

House i costs H_i at the trough of a 4-year cycle; prices rise and fall in equal steps, so the price in year y is H_i · c(y mod 4) with c = (1, 2, 3, 2). Dad starts at year 0 owning house 1 with M cash. Each year he may swap his house for another (selling and buying at that year's prices, if he can afford it) or keep it. Output the earliest year he can buy house N, or "Impossible". N ≤ 10⁵, values to 10¹⁴.

## Answer

Total wealth W = cash + current house price does not change when a swap is made; holding house i for a year changes W by H_i times the change in the multiplier. So the state is just (W, phase), and the greedy is optimal: on a rising year hold the most expensive house affordable (largest H_i with H_i · c ≤ W), on a falling year hold the cheapest house overall — a coupling argument (the wealthier state can mimic the poorer one's choices) shows more wealth is never worse. House N is bought at the first year starting with W ≥ H_N · c. If a whole cycle changes W by Δ ≤ 0, monotonicity means W never grows again and the answer is Impossible; if Δ > 0, whole cycles are skipped while no affordability threshold is crossed (any house's price at a rise phase, or house N's price at any phase, expressed in cycle-start terms), so only O(N) individual years are ever simulated.

Validation: both samples reproduce, and 200 random small cases agree with a BFS over (house, cash, phase) states. Nothing was submitted to the judge; solutions are written and tested locally only.
