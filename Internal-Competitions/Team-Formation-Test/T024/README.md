# T024 Amida de Go II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T024). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An Amida (ghost leg) map: n ≤ 100 vertical lines and m ≤ 10,000 horizontal rungs, each joining lines p and p + 1 at height q (rungs at the same height are never adjacent, so they commute). The map defines a mapping M from top positions to bottom positions. Find the minimum number of rungs that must be added (keeping the map valid) so that M(a) = b.

Sample: the 5-line, 7-rung map of the statement with a = 1, b = 5 → 1.

## Answer

Only the token starting at a matters: existing rungs swap fixed positions, so the token's trajectory depends only on its own position, never on the other tokens' identities, and rungs added away from the token cannot help it. In each gap (before, between, or after existing rungs) the token can be walked one line left or right per added rung; crossing an existing rung at position p swaps the token if it stands at p or p + 1. A DP over the rungs in height order, with a |·| distance transform applied for each gap, gives the minimum additions to finish at b.

Validation: the sample reproduces, and 200 random valid ladders match a Dijkstra search over (rung index, token position) with insert-step edges. Nothing was submitted to the judge; solutions are written and tested locally only.
