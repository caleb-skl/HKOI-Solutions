# M1521 HKOI BBQ

Source: [HKOI Online Judge — M1521](https://judge.hkoi.org/task/M1521) · Standard I/O.

## Problem

N foods need T_i seconds of cooking each. There are M forks; each fork can cook at most two foods simultaneously, and a fork that is cooking must be cooking exactly two foods ("or else it will rust"). A food's required time is split among the forks cooking it: if a fork cooks a food for x seconds, that food needs x seconds less. Foods cannot be overcooked. Find the minimum total time to finish all foods, printed rounded to the nearest 0.5. (N, M ≤ 10^5, T_i ≤ 10^9.)

## Answer

[solution.cpp](solution.cpp). Interpreting the statement's accounting literally — cooking is measured per fork-food pair, so a food cooked by k forks at once gains k seconds per second, and a fork devoting itself to a single food still gives that food one second per second — the optimum is

max( ΣT_i / (2M), max T_i / M ).

The first term is the total-work bound (all forks deliver 2 units per second); the second is the largest food cooked by all M forks at once. Both are achievable: if max T_i ≤ ΣT_i / 2, a pairing schedule of distinct foods (a non-negative matrix with zero diagonal and row sums T_i, sliced across the forks) realises the work bound; otherwise every other food pairs with the largest food, whose remainder is then cooked by all forks simultaneously, realising the second bound. The value is rounded to the nearest 0.5 (half up) with exact integer arithmetic.

Sample: `3 1 / 1 1 1` → 1.5 (pair the three foods cyclically for 0.5 s each).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
