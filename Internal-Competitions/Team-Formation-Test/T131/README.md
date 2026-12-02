# T131 Fun Enumeration

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T131). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The game starts with s units of resources and no villagers. Each second, every villager produces p units, gathered at the end of the second. At most one villager per second may be produced: it costs c units, requires at least c in stock at the beginning of the second, and arrives at the end of the second (so it does not produce during its birth second). Given 1 ≤ c ≤ s < e ≤ 2·10^9 and 1 ≤ p ≤ 2·10^9, find the minimum time to hold at least e units when playing optimally. Sample: s=3, e=20, c=2, p=2 → 7.

## Answer

For any fixed number k of villagers, the fastest way to build them is greedy: produce each villager as early as it becomes affordable — the wait for the next villager is a ceiling division by the current production rate, and during a production second the existing villagers still produce. Delaying a purchase can never help, and any optimal play is a build phase followed by pure accumulation, so the answer is the minimum over k of buildTime(k) + ⌈(e − stock_k)/(k·p)⌉ (the second term omitted when the stock already reaches e during the build). The loop builds one villager at a time with O(1) arithmetic per step (all in __int128) and stops once the build time alone reaches the best answer found; this is at most a few hundred thousand iterations at the constraint extremes.

Validation: the sample reproduces (7), the algorithm matches exhaustive breadth-first search over (stock, villagers) states on 300 randomised small instances, and extreme inputs (e = 2·10^9 with c = p = 1) answer instantly. Nothing was submitted to the judge; solutions are written and tested locally only.
