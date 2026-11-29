# N0621 - 最大獲利 (Maximum Profit)

Source: HKOI Judge — NOI 2006 (External Competitions / NOI). Time limit 2.000 s; memory limit 256 MB.

## Problem

Building a base station at location i costs P_i. Each of M user groups uses stations A_i and B_i and yields C_i if both are built. Choose a subset of stations to maximise (total yield of satisfied groups) − (total building cost). N ≤ 5000, M ≤ 50000.

## Sample

Costs 1 2 3 4 5 and groups (1,2,3), (2,3,4), (1,3,3), (1,4,2), (4,5,3) → `4` (build stations 1, 2, 3: yield 10 − cost 6).

## Answer

See `solution.py`: a maximum weight closure of a directed graph — one node per group with weight +C_i and edges to its two stations, one node per station with weight −P_i — reduced to a min cut (total positive weights minus the cut). Verified on the sample and against subset enumeration on random small instances.

---
Statement summary based on the HKOI Judge task page. Statement © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0 as stated on the judge.
