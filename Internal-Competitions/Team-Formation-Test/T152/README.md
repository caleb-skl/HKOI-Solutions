# T152 Elevator

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T152). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An elevator starts at floor 1 of a building with H floors and only goes up, stopping at floors where people queue. At queue floor f_i there are c_i people (in queue order, foremost first) with destinations d_{i,j} > f_i. A door sensor counts every pass through the door. Boarding is one pass per person. The catch is the exit rule: when the elevator reaches someone's destination, everyone standing in front of them blocks them, so those people must step out of the elevator (one pass each), let them leave, and then re-enter (one pass each). Compute the final sensor reading after everyone has arrived. N queue floors, M people total, M ≤ 10^5.

## Answer

The sample's explanation table pins down the interior order: the front-to-back order inside the elevator is exactly the reverse of the global boarding order — each new boarder stands in front of everyone already inside (within one floor's group, later boarders are more front). This was verified against every row of the sample-1 table.

At a destination floor d, consider the rearmost person who exits at d. Everyone in front of them who is not also exiting at d must step out and re-enter: if that number is B_d, floor d contributes |E_d| exits + 2·B_d extra passes. Summing over all floors, the answer is 2M + 2·Σ_d B_d (everyone boards once and exits once).

Compute Σ B_d by sweeping floors in increasing order (exits before boardings at the same floor) with a Fenwick tree over boarding positions marking who is currently inside. For an exit group at floor d, a member P has (people inside with a larger boarding index) − (group members with a larger boarding index) non-exiting people in front; B_d is the maximum of this over the group. Then remove the group and continue. O(M log M).

Validation: both samples reproduce (16 and 24; sample 1 also matches the printed step-by-step table row by row), and the formula matches a direct physical simulation of the elevator on 600 randomised small cases. Nothing was submitted to the judge; solutions are written and tested locally only.
