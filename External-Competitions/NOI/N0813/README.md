# N0813 - 志願者招募 (Volunteer Recruitment)

Source: HKOI Judge — NOI 2008 (External Competitions / NOI). Time limit 2.000 s; memory limit 128 MB.

## Problem

A project runs for N days; day i needs at least A_i volunteers. There are M volunteer types; type j works the consecutive days S_j…T_j and costs C_j per recruited volunteer, and any number may be recruited. Meet every day's demand at minimum total cost. N ≤ 1000, M ≤ 10000.

## Sample

Demands 2 3 4 with types (1,2,cost 2), (2,3,cost 5), (3,3,cost 2) → `14` (three of type 1 and four of type 3).

## Answer

See `solution.py`: a minimum-cost flow on the day-boundary chain. Boundary i carries supply A_{i+1} − A_i (with A_0 = A_{N+1} = 0); a backward chain edge i+1 → i (free) carries day i+1's excess coverage, and an edge S_j−1 → T_j with cost C_j carries the number of type-j volunteers. For any supply-satisfying flow, day i's coverage is A_i plus the backward edge's flow into it, so feasible flows are exactly the valid recruitment plans and the flow cost is the hiring cost. Solved with successive shortest paths. Verified on the sample and against exhaustive enumeration on random small feasible instances.

---
Statement summary based on the HKOI Judge task page. Statement © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0 as stated on the judge.
