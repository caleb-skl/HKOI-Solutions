# N0921 - 植物大戰殭屍 (Plants vs. Zombies)

Source: HKOI Judge — NOI 2009 (External Competitions / NOI). Time limit 2.000 s; memory limit 256 MB.

## Problem

An N × M lawn (N ≤ 20, M ≤ 30) has one plant per cell, each with a score (possibly negative) and a set of cells it attacks. Zombies enter each row from the right: a plant can be attacked only after every plant to its right in its row has been defeated, and only while no surviving plant attacks its cell (so all its attackers must be defeated first). Defeat plants in any valid order, stop at any time, and maximise the total score of defeated plants.

## Sample

The 3×2 sample → `25`: defeat the −5 plant at (1,1), then (0,1) for 20, which unprotects (0,0) for 10. The two 100-point plants in row 2 can never be attacked: (2,1) is protected by (2,0), and (2,0) lies behind (2,1) — a prerequisite cycle.

## Answer

See `solution.py`: build the prerequisite graph (right neighbour plus all attackers). A feasible defeated set is closed under prerequisites and contains no prerequisite cycle, so strongly connected components of size > 1 — and everything transitively requiring them — are impossible and removed. On the remaining DAG the best closed set is a maximum weight closure, computed with one min cut. Verified on the sample and against a state-space search on random small lawns.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
