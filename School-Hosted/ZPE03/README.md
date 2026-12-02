# ZPE03 Compound Interest Table

Source: School Hosted, ZPE03 (https://judge.hkoi.org/task/ZPE03). Time limit 1.000 s, memory 256 MB. (The problem statement is © SKH Tsang Shiu Tim Secondary School.) Note: this task's Submit button is disabled on the judge; the statement remains readable.

## Problem

Print a fixed table (no input) of compound-interest amounts for a principal of $100 over 1 to 20 years at annual rates of 3% to 9%: $\text{amount} = 100(1 + r)^y$, two decimal places. The INPUT section's ranges (0.03 ≤ rate ≤ 0.09, 1 ≤ year ≤ 20) describe the table's axes, as the empty sample input cell confirms.

## Answer

Python program printing the header (which begins `\rate(%)` as rendered on the page), a `year` separator line of dashes, and one row per year with the seven amounts.

The exact column spacing and dash count are defined only by the rendered sample and are reconstructed here; all 140 amounts are exact.

Verification: every value was checked against the formula; spot rows (years 1, 2, 5, 10, 20 — including the near-half cases 121.67, 153.95 and 466.10) match the rendered sample table.
