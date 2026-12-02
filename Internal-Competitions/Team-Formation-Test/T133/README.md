# T133 Polary's Busiest Day

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T133). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are n parties (n ≤ 10^5); party i starts at S_i and ends at E_i (0 ≤ S_i < E_i ≤ 10^9). Polary attends a party by being present for one continuous sub-interval of at least half the party's length inside it. He cannot attend two parties at the same time, but he can move to the next party immediately after leaving (touching intervals are fine). Output YES if he can attend all the parties, otherwise NO. Sample: [1, 5], [3, 6], [5, 6] → YES (attend [1, 3], [3, 4.5], [5, 5.5]).

Note: an earlier research pass mis-described this task entirely (a two-show scheduling story); the statement above is the verified one.

## Answer

Attend each party for exactly half its length L_i = (E_i − S_i)/2 — attending longer never helps. Every such attendance interval must contain the party's midpoint M_i = (S_i + E_i)/2, and two disjoint intervals are therefore ordered by their midpoints: in any feasible schedule the intervals appear in midpoint order, parties sharing a midpoint are adjacent, and at most two parties can share a midpoint (three intervals through one point would overlap). For a fixed order, placing each interval as early as possible is optimal, so the algorithm sorts by M_i and places greedily; for a pair sharing a midpoint it tries both orders (the first of the pair must start exactly at its start time S in order to end by the common midpoint; if both orders fit, the longer party goes first, minimising the pair's finishing time). A midpoint shared by three or more parties makes the answer NO immediately. All arithmetic is done in doubled coordinates, so everything stays integral.

Validation: the sample and two hand-found counterexamples to simpler greedy variants (equal-midpoint pairs in both orders of difficulty) give YES, and the algorithm matches a permutation brute force (all orders, earliest placement, exact rational arithmetic) on 2,100 randomised small instances with integer times and many midpoint ties. Nothing was submitted to the judge; solutions are written and tested locally only.
