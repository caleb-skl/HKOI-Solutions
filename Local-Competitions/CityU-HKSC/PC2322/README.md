# PC2322 Leftovers

Source: CityU-HKSC group, PC2322. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2322 — standard I/O. Limits: 1 s, 256 MB.

## Problem

$N$ dishes of sizes $p_i \in \{1, \dots, 6\}$ and takeaway boxes of capacities 1, 2, 4, 6 (counts $b_1, b_2, b_4, b_6$) are given. Each dish is packed whole into one box or not at all; a dish needs a box of at least its size; and if more than one dish shares a box, at least half the box's capacity must remain empty. Maximise the total units packed.

Samples: dishes $\{1, 1, 2, 3\}$ with two 4-boxes → 5; dishes $\{1, 2, 1\}$ with one 6-box → 3 (the printed explanation for the second sample names the two 1-unit dishes, which total only 2 — the optimum uses the 2-unit dish plus a 1-unit dish; the printed output is nevertheless correct).

**Ambiguity.** Rule 3 says "more than one *kind* of dishes", which could mean more than one dish (the reading implemented here — the rule's rationale speaks of distance between different *dishes*) or more than one distinct size (under which same-size dishes could fill a box completely). The samples do not distinguish the readings.

## Answer

Under the implemented reading, a multi-dish box totals at most half its capacity, so the only multi-dish patterns are $\{1,1\}$ in a 4-box and $\{1,1,1\}$, $\{1,2\}$, $\{1,1\}$ in a 6-box; everything else is single-dish packing, which the staged greedy (largest dish first into the smallest box that fits) solves optimally. For a fixed number $s$ of multi-dish 6-boxes beyond the $\{1,2\}$ packs, splitting them into as many triples $\{1,1,1\}$ as possible is optimal (pack value and ones consumption grow together, and the singles term is flat or increasing in the number of triples). The remaining pattern counts ($\{1,1\}$ in 4-boxes, $\{1,2\}$ in 6-boxes, $s$) are chosen by candidate search around the greedy's stage-demand breakpoints, plus a local search.

Verification: both samples reproduce; 60 tiny instances match exhaustive assignment search, and 320 random instances with counts up to 40 match an exact integer-programming model (pattern variables for every box type) solved with HiGHS.
