# M1913 Electricity

Source: [HKOI Online Judge — M1913](https://judge.hkoi.org/task/M1913) · Standard I/O task (no language restriction). Time limit 1.500 s, memory 256 MB.

## Problem

There are N power strips (numbered 1..N) and M electrical appliances (numbered N+1..N+M). Device i is plugged into device f_i, where f_i = 0 means it is plugged directly into the mains; every device reaches the mains directly or indirectly, so the devices form a forest rooted at the mains. Strip i has a fuse with maximum current rating c_i. Appliance i has current value r_i. The total current of a strip is the sum of the current values of the switched-on appliances plugged into it directly or indirectly; if it exceeds the strip's rating the strip burns out. You cannot rearrange the connections, but you may switch off some appliances. Switch on the maximum possible number of appliances, and output how many and which ones.

Input: the first line contains N, M and T (T is never defined in the statement and is ignored). The second line contains f_1..f_{N+M}. The third line contains c_1..c_N. The fourth line contains r_{N+1}..r_{N+M}. Output K, the number of appliances switched on, followed by their indices (any maximum set is accepted).

Constraints: 1 ≤ N, M ≤ 5×10^5; 1 ≤ c_i ≤ 10^18; 1 ≤ r_i ≤ 10^9; 0 ≤ f_i ≤ N.

Subtasks (variant B, the version live last when researched): 1: 17 points, N, M ≤ 20; 2: 11, N, M ≤ 500; 3: 18, N, M ≤ 5000; 4: 16, the structure is random (T = 1); 5: 38, no additional constraints. The page also served a variant A whose statement and samples were identical but whose subtask table differed (six subtasks graded by N + M with c_i ≤ 10^9, including one with all strips plugged into the mains); the solution below solves the shared problem in full.

## Sample

Input:
```
2 7 0
0 0 1 1 1 1 2 2 2
13 13
3 4 6 6 2 7 9
```
Output:
```
5
3 4 5 7 9
```
(Strip 1 carries appliances 3, 4, 5 with total 3 + 4 + 6 = 13, exactly its rating; appliance 6 is off. Strip 2 carries 7 and 9 with total 2 + 9 = 11 ≤ 13; appliance 8 is off. No sixth appliance can be added without overloading a strip.)

Further samples: `5 6 1 / 0 1 1 2 3 4 4 2 5 5 3 / 20 15 15 7 7 / 2 3 4 5 6 7` gives K = 4, and `1 1 1 / 0 1 / 2 / 3` gives K = 0 (the only appliance draws 3 > 2).

## Answer

[solution.cpp](solution.cpp) — Greedy, bottom-up. Each strip maintains the multiset of switched-on currents in its subtree as a max-heap: merge the children's heaps (small-to-large), insert the strip's own appliance children, then drop the largest currents while the subtree sum exceeds c_i. Appliances plugged straight into the mains are unconstrained and always on.

Optimality follows by induction on the tree using a prefix property: call a kept set prefix-optimal in a subtree if, for every k, its k smallest elements form a minimum-sum feasible k-subset of that subtree. A leaf strip's kept set (the smallest currents fitting its capacity) is prefix-optimal. If every child's kept set is prefix-optimal, then any feasible set in a strip's subtree can be replaced child by child by equal-size prefixes of the children's kept sets without increasing any sum, so some optimum is a union of prefixes plus the strip's own appliances; under the strip's capacity the best such choice is exactly the globally smallest currents, which is what merging and dropping the largest produces — and the result is again prefix-optimal. Roots are independent, so maximising each subtree maximises the total.

Implementation: strips are processed in an iterative post-order (explicit stack), so a depth-5×10^5 chain is fine. The heaps are leftist heaps over a static node pool, giving O((N + M) log M) time and O(N + M) memory.

Testing: all three samples reproduce the optimal K with feasible sets. The greedy was verified against brute-force subset enumeration on 1,400 randomised small forests (N + M ≤ 16, including tight capacities that force trimming at several levels): the greedy cardinality matched the optimum in every trial and every returned set was feasible. A depth-5×10^5 chain and a random forest with N = M = 5×10^5 each solve in about 0.2 s, with outputs validated against all strip capacities.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
