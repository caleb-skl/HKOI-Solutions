# M0433 HKOI Judge

Source: [HKOI Online Judge — M0433](https://judge.hkoi.org/task/M0433) · Standard I/O · Time limit 3.000 s · Memory limit 256 MB.

## Problem

N trainees and M tasks (2 ≤ N, M ≤ 15). A task solved by P trainees scores 1000/√P for each of its solvers; a trainee's score is the sum over the tasks they solved. Kao (the last trainee listed) wants to be the sole top scorer. Print the minimum number of additional tasks he must solve and their IDs (one space between IDs), or `Impossible` if no set works. Note P is counted after Kao's extra solves, so solving a task also dilutes its value for the trainees who already had it.

Sample: trainees solved {1,2}, {1,3}, and Kao {1} → `2` / `2 3`.

## Answer

[solution.cpp](solution.cpp). Enumerate the subsets of tasks Kao has not solved in increasing size (combinations in lexicographic order); for each, recompute the P values and every total in long double and test whether Kao is strictly top. At most 2¹⁵ subsets — trivial. Impossibility happens exactly when another trainee has also solved everything (Kao's full total can then only tie). Verified against a brute-force search on 40 random instances; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
