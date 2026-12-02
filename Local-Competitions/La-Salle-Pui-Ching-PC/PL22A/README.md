# PL22A — Advertere Augmento

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22A). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Starting from power level 0, pass through N ≤ 10⁵ stages in order. Each stage offers two magic gates, each applying +, − or * with an integer operand to the current power level (which may go negative). Maximise the final power level. The power level stays within the 32-bit integer range along every choice sequence.

## Answer

`solution.cpp` (C++17). Every gate operation is monotone in the current value (increasing, or decreasing for multiplication by a negative operand), so the extremes of the reachable set after each stage are attained from the previous stage's extremes. Tracking only the reachable minimum and maximum is therefore exact: at each stage, apply both gates to both extremes and keep the new min/max. The answer is the final maximum. The parser accepts both the joined token form used in the samples (e.g. `+2`, `*-1`) and the 4-token form described in the statement.

## Verification

All three samples reproduce (12, 36, 4). Checked against brute-force enumeration of all 2^N choice sequences on 200 random small cases — 0 mismatches.
