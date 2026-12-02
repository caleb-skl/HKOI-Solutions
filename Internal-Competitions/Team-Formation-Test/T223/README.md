# T223 Skills

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T223). C++17 function task; template/grader zip `skill.zip`. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are N skills (N ≤ 10^5); skill i has level L_i and normally costs A_i points to learn, but only B_i points (B_i ≤ A_i) if a previously learned skill has a strictly higher level. Starting with S points (S ≤ 10^18, the running total may never exceed S), maximise the number of skills learned. Implement `int skill(int N, int64 S, int L[], int A[], int B[])` (the template passes the arrays as `std::vector<int>`).

Samples: (N=6, S=18, L=1 1 1 2 2 3, A=8 7 6 9 10 11, B=2 3 5 2 8 1) → 4; (7, 38, L=1 1 1 2 2 3 4, A=4 6 8 9 20 22 33, B=2 3 4 8 18 1 5) → 5; (6, 11, L=A=2 4 6 8 10 12, B=1 2 3 4 5 6) → 3.

## Answer

For any fixed set of skills, ordering it by decreasing level is optimal: the skills at the set's maximum level can never be discounted (nothing higher is ever learned before them), and every lower skill can be discounted by learning a maximum-level skill first. So a set with maximum level v costs (sum of A over its level-v skills) + (sum of B over its lower skills).

For fixed v the two parts are independent: take the j cheapest A-values inside group v (j ≥ 1) and the c cheapest B-values among all levels below v. Iterate v over the distinct levels in increasing order, maintaining the lower levels' B-values in a Fenwick tree over compressed B (counts and sums), which gives the largest c whose c cheapest B sum fits the remaining budget in O(log N). Total O(N log N).

Validation: all 3 official samples pass; 3,000 randomised small cases (N ≤ 8) match a brute force over all subsets and all learning orders; a random N = 10^5 case runs in ~0.2 s. Nothing was submitted to the judge; solutions are written and tested locally only.
