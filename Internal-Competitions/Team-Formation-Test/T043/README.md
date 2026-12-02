# T043 Need for Speed

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T043). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are N ≤ 50 locked rooms and a time budget T ≤ 50,000. Room i takes L_i time to unlock and contains M_i bombs with given disarming times. Moving between rooms is free. Maximise the number of bombs disarmed within the budget.

Sample: N = 3, T = 28 with rooms (15; 5 4 5), (20; 2), (1; 1) → 3.

## Answer

Inside one room, disarming k bombs optimally uses the k cheapest bombs, so each room offers options (cost = L_i + sum of the k cheapest times, value = k) for k = 0..M_i — a multiple-choice knapsack over the time budget.

Validation: the sample reproduces, and 120 random small instances match brute force over subsets of bombs. Nothing was submitted to the judge; solutions are written and tested locally only.
