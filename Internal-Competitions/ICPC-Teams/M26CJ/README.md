# M26CJ Jury's Ambitious Proposal

Source: [HKOI Online Judge — M26CJ](https://judge.hkoi.org/task/M26CJ) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

T test cases (ΣN ≤ 400, ΣM ≤ 100 over cases; per case 1 ≤ N ≤ 200, 1 ≤ M ≤ 50). Each of N problems may be assigned to at most one of M contests, or left unassigned. Contest j must receive A_j problems with **|A_j − F_j| ≤ R_j** (hard constraint; 0 ≤ R_j < F_j ≤ 20, so every contest needs at least F_j − R_j ≥ 1 problems). The cost is Σ_j C·|A_j − F_j| (charged on *every* deviation, even inside the tolerance) plus Σ P_{i,assign_i} over assigned problems (1 ≤ C ≤ 10⁴, −10⁴ ≤ P_{i,j} ≤ 10⁴). If no assignment satisfies the count constraints, output `CALL FOR TASKS`; otherwise output `my job is done :)`, the minimum total cost, and an assignment (0 = unassigned).

Sample (T=4): case 1 → cost −11 (counts (2,4,1) against F=(3,4,2): penalty 4·(1+0+1)=8, P-sum −19); cases 2 and 3 → `CALL FOR TASKS` (lower bounds 1+1 > N=1, and 9 > N=1); case 4 → cost 68 (counts (2,1), two problems unassigned).

> Research note: a first research pass garbled both the penalty rule ("only when the deviation exceeds R") and the constraints (it reported C up to 10⁹ and ΣN, ΣM up to 5×10⁵). A focused second pass transcribed the statement directly: R is a hard range, the penalty C·|A_j − F_j| always applies, and the true limits are the small ones above. The sample arithmetic confirms this reading exactly.

## Answer

[solution.cpp](solution.cpp). Min-cost flow: source → each problem (cap 1, cost 0); problem i → contest j (cap 1, cost P_{i,j}); problem i → sink (cap 1, cost 0, the unassigned option); contest j → sink as three segments for units k = 1..F_j−R_j, F_j−R_j+1..F_j, F_j+1..F_j+R_j with costs −C−BIG, −C, +C respectively. The segments telescope to C·|A_j − F_j| − C·F_j − BIG·min(A_j, L_j), so with BIG = 4×10¹² (far above any genuine cost, ≤ ~1.2×10⁷) an optimal flow saturates every mandatory unit iff the case is feasible; the answer is the flow cost plus Σ_j (C·F_j + BIG·L_j). Feasibility is read off the final counts. Verified on the sample (both feasible cases reproduce the printed costs with valid optimal assignments) and against brute-force enumeration on 250 random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
