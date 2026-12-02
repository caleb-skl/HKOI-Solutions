# J133 Dryads

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J133). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A row of N trees is Green, Yellow or Withered. Spells apply to a segment: Grow (Withered→Yellow, Yellow→Green; illegal if the segment contains a Green), Blow (Yellow→Withered; illegal if it contains a Green or a Withered), SuperGrow (Withered→Green; illegal if it contains a Yellow or a Green). Turn every tree Green; the score rewards using the minimum possible number of spells (full marks only at the optimum, partial credit up to N spells).

## Answer

No spell may include a Green tree, so the initial Green trees split the row into independent blocks. For one block with w Withered-runs and y Yellow-runs, the optimum is min(w, y) + 1: either Blow each Yellow-run (the block becomes all Withered) and finish with a single SuperGrow over the block, or Grow each Withered-run (all Yellow) and finish with a single Grow. The solution emits exactly that sequence.

Validation: the spell count formula was checked against breadth-first search over the full state space for every string up to length 6 (1,092 strings) and hundreds of longer ones, with no mismatch; the emitted sequences were also simulated on 200 random rows to confirm every spell is legal and the row ends all Green. Nothing was submitted to the judge; solutions are written and tested locally only.
